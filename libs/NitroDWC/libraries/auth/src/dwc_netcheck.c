#include <nitro.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <auth/dwc_auth.h>
#include <auth/dwc_cal.h>
#include <auth/dwc_netcheck.h>

#define NETCHECK_STACK_SIZE 4096
#define NETCHECK_THREAD_PRIO 16

#define ALLOC(func, name, size) func((unsigned long)("ALLOC " name), size)
#define FREE(func, name, ptr) func((unsigned long)("FREE " name), ptr, 0)

typedef struct {
    u8 stack[NETCHECK_STACK_SIZE];
    DWCNetcheckError error;
    int returncode;
    char unused[256];
    DWCNetcheckParam param;
    char *body_302;
    char *body_wayport;
    OSThread thread;
    OSMutex mutex;
} DWCNetcheck;

extern DWCHttpParam gAuthHttpParam;

static void DWCi_Netcheck_StartThread(void);
static void DWCi_Netcheck_ThreadMain(void *arg);
static void DWCi_Netcheck_SetError(DWCNetcheckError error);

static const char *sNetcheckUrl = "http://conntest.nintendowifi.net/";

static DWCHttp *sNetcheckHttp = NULL;
static int data_ov062_021cf5f8 = 0;
static BOOL sNetcheckAllow302 = FALSE;
static DWCNetcheck *sNetcheckWork = NULL;
BOOL gNetcheckRedirected = FALSE;
static u32 sNetcheckHostIp = 0;
static DWCHttpParam sNetcheckHttpParam = {0};
extern DWCAuthParam gNetcheckAuthParam;

DWCNetcheckError DWC_Netcheck_Create(DWCNetcheckParam *param) {
    DWCAuthAlloc alloc = param->alloc;

    if (sNetcheckWork != NULL) {
        return DWCNETCHECK_E_MEMERR;
    }

    sNetcheckWork = ALLOC(alloc, "DWCnetcheck", sizeof(DWCNetcheck));
    if (sNetcheckWork == NULL) {
        return DWCNETCHECK_E_MEMERR;
    }

    MI_CpuClear8(sNetcheckWork, sizeof(DWCNetcheck));
    sNetcheckWork->returncode = -99999;
    sNetcheckWork->param = *param;

    if (sNetcheckHttp != NULL) {
        return DWCNETCHECK_E_MEMERR;
    }

    sNetcheckHttp = ALLOC(alloc, "DWChttp", sizeof(DWCHttp));
    if (sNetcheckHttp == NULL) {
        return DWCNETCHECK_E_MEMERR;
    }

    gNetcheckRedirected = FALSE;
    OS_InitMutex(&sNetcheckWork->mutex);
    DWCi_Netcheck_StartThread();

    return DWCNETCHECK_E_NOERR;
}

void DWC_Netcheck_Destroy(void) {
    DWCAuthFree free = sNetcheckWork->param.free;

    if (sNetcheckHttp != NULL) {
        DWC_Http_Destroy(sNetcheckHttp);
        FREE(free, "DWChttp", sNetcheckHttp);
        sNetcheckHttp = NULL;
    }

    DWC_Auth_Destroy();

    if (sNetcheckWork == NULL) {
        return;
    }

    if (sNetcheckWork->body_302 != NULL) {
        FREE(free, "DWCnetcheck->body_302", sNetcheckWork->body_302);
        sNetcheckWork->body_302 = NULL;
    }

    if (sNetcheckWork->body_wayport != NULL) {
        FREE(free, "DWCnetcheck->body_wayport", sNetcheckWork->body_wayport);
        sNetcheckWork->body_wayport = NULL;
    }

    FREE(free, "DWCnetcheck", sNetcheckWork);
    sNetcheckWork = NULL;
}

void DWC_Netcheck_Abort(void) {
    if (sNetcheckWork == NULL) {
        return;
    }

    if (sNetcheckHttp != NULL) {
        DWC_Http_Abort(sNetcheckHttp);
    }

    DWC_Auth_Abort();

    if (sNetcheckWork->thread.id != 0) {
        OS_JoinThread(&sNetcheckWork->thread);
    }

    sNetcheckWork->returncode = -7;
}

DWCNetcheckError DWC_Netcheck_GetError(void) {
    DWCNetcheckError error;

    OS_LockMutex(&sNetcheckWork->mutex);
    error = sNetcheckWork->error;
    OS_UnlockMutex(&sNetcheckWork->mutex);

    return error;
}

int DWC_Netcheck_GetReturnCode(void) {
    return sNetcheckWork->returncode;
}

void DWC_Netcheck_SetAllow302(BOOL allow302) {
    sNetcheckAllow302 = allow302;
}

// Fake match: a placeholder that checks nothing. The linker drops it. No function in the ROM uses data_ov062_021cf5f8, but the
// compiler only keeps it in this place if a function addresses it together with the other variables.
BOOL DWC_SimpleNetcheckAsync(int timeout) {
    sNetcheckAllow302 = FALSE;
    data_ov062_021cf5f8 = timeout;
    return TRUE;
}

static void DWCi_Netcheck_StartThread(void) {
    if (sNetcheckWork->thread.id == 0 || OS_IsThreadTerminated(&sNetcheckWork->thread)) {
        OS_CreateThread(&sNetcheckWork->thread, DWCi_Netcheck_ThreadMain, sNetcheckWork,
                        sNetcheckWork->stack + NETCHECK_STACK_SIZE, NETCHECK_STACK_SIZE, NETCHECK_THREAD_PRIO);
        OS_WakeupThreadDirect(&sNetcheckWork->thread);
    }
}

static void DWCi_Netcheck_ThreadMain(void *arg) {
#pragma unused(arg)
    DWCAuthResult result;
    DWCAuthCalInfo calinfo;
    DWCWiFiInfo wifiinfo;
    char returncd[4];
    int httpresult;
    DWCAuthAlloc alloc = sNetcheckWork->param.alloc;
    DWCAuthFree free = sNetcheckWork->param.free;
    char *url = NULL;
    char *data = NULL;
    char *wait = NULL;
    char *body;
    int wait_len;
    int code;
    int url_len;
    int data_len;
    int len;
    int wait_time;

    while (TRUE) {
        sNetcheckHttpParam.url = sNetcheckUrl;
        sNetcheckHttpParam.action = DWCHTTP_GET;
        sNetcheckHttpParam.len_recvbuf = 4096;
        sNetcheckHttpParam.alloc = alloc;
        sNetcheckHttpParam.free = free;
        sNetcheckHttpParam.timeout = 20000;

        sNetcheckWork->returncode = -2;

        if (DWC_Http_Create(sNetcheckHttp, &sNetcheckHttpParam) != DWCHTTP_E_NOERR) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPINITERR);
            goto exit;
        }

        if (DWC_Http_FinishHeader(sNetcheckHttp) != DWCHTTP_E_NOERR) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPINITERR);
            goto exit;
        }

        DWC_Http_StartThread(sNetcheckHttp, OS_GetThreadPriority(OS_GetCurrentThread()) - 1);
        if (sNetcheckHttp->thread.id != 0) {
            OS_JoinThread(&sNetcheckHttp->thread);
        }

        switch (sNetcheckHttp->error) {
            case DWCHTTP_E_DNSERR:
                sNetcheckWork->returncode = -1;
            default:
                DWC_Http_Destroy(sNetcheckHttp);
                DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPERR);
                goto exit;
            case DWCHTTP_E_FINISH:
                break;
        }

        if (DWC_Http_ParseResult(sNetcheckHttp, FALSE) != TRUE) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPPARSEERR);
            goto exit;
        }

        httpresult = atoi(DWC_Http_GetResult(sNetcheckHttp, "httpresult"));
        if (errno == ERANGE) {
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPPARSEERR);
            goto exit;
        }

        switch (httpresult) {
        case 200:
            sNetcheckHostIp = sNetcheckHttp->hostip;
            break;
        case 302:
            gNetcheckRedirected = TRUE;

            if (sNetcheckWork->body_wayport != NULL) {
                sNetcheckWork->returncode = -6;
                DWC_Http_Destroy(sNetcheckHttp);

                sNetcheckHttpParam.url = gAuthHttpParam.url;
                sNetcheckHttpParam.action = DWCHTTP_POST;
                sNetcheckHttpParam.len_recvbuf = 512;
                sNetcheckHttpParam.alloc = alloc;
                sNetcheckHttpParam.free = free;
                sNetcheckHttpParam.timeout = 20000;

                if (strcmp(gAuthHttpParam.url, "https://nas.nintendowifi.net/ac") != 0) {
                    sNetcheckHttpParam.ignoreca = TRUE;
                }

                if (DWC_Http_Create(sNetcheckHttp, &sNetcheckHttpParam) != DWCHTTP_E_NOERR) {
                    DWC_Http_Destroy(sNetcheckHttp);
                    DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPINITERR);
                    goto exit;
                }

                if (!DWC_Auth_GetCalInfoFromNVRAM(&calinfo) ||
                    !DWC_Auth_SetCalInfoToHttp(sNetcheckHttp, &calinfo, TRUE)) {
                    DWC_Http_Destroy(sNetcheckHttp);
                    DWCi_Netcheck_SetError(DWCNETCHECK_E_CANTADDPOSTITEM);
                    goto exit;
                }

                if (DWC_Http_Add_PostBase64Item(sNetcheckHttp, "action", "message", sizeof("message") - 1) !=
                        DWCHTTP_E_NOERR ||
                    DWC_Http_Add_PostBase64Item(sNetcheckHttp, "HotSpotResponse", sNetcheckWork->body_wayport,
                                                strlen(sNetcheckWork->body_wayport)) != DWCHTTP_E_NOERR) {
                    DWC_Http_Destroy(sNetcheckHttp);
                    DWCi_Netcheck_SetError(DWCNETCHECK_E_CANTADDPOSTITEM);
                    goto exit;
                }

                FREE(free, "DWCnetcheck->body_wayport", sNetcheckWork->body_wayport);
                sNetcheckWork->body_wayport = NULL;

                if (DWC_Http_FinishHeader(sNetcheckHttp) != DWCHTTP_E_NOERR) {
                    DWC_Http_Destroy(sNetcheckHttp);
                    DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPINITERR);
                    goto exit;
                }

                DWC_Http_StartThread(sNetcheckHttp, OS_GetThreadPriority(OS_GetCurrentThread()) - 1);
                if (sNetcheckHttp->thread.id != 0) {
                    OS_JoinThread(&sNetcheckHttp->thread);
                }

                switch (sNetcheckHttp->error) {
                    case DWCHTTP_E_DNSERR:
                        sNetcheckWork->returncode = -1;
                    default:
                        DWC_Http_Destroy(sNetcheckHttp);
                        DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPERR);
                        goto exit;
                    case DWCHTTP_E_FINISH:
                        break;
                }

                DWC_Http_Destroy(sNetcheckHttp);
                DWCi_Netcheck_SetError(DWCNETCHECK_E_302TWICE);
                goto exit;
            }

            body = sNetcheckHttp->rep.buffer;
            if (body == NULL) {
                DWC_Http_Destroy(sNetcheckHttp);
                DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPPARSEERR);
                goto exit;
            }

            sNetcheckWork->body_302 = ALLOC(alloc, "DWCnetcheck->body_302", strlen(body) + 1);
            if (sNetcheckWork->body_302 == NULL) {
                DWC_Http_Destroy(sNetcheckHttp);
                DWCi_Netcheck_SetError(DWCNETCHECK_E_MEMERR);
                goto exit;
            }
            strncpy(sNetcheckWork->body_302, body, strlen(body) + 1);
            break;
        default:
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NETUNAVAIL);
            goto exit;
        }

        DWC_Http_Destroy(sNetcheckHttp);

        DWCi_BM_GetWiFiInfo(&wifiinfo);
        if (wifiinfo.attestedUserId == 0) {
            sNetcheckWork->returncode = -3;
            gNetcheckAuthParam.ingamesn[0] = 0;
            gNetcheckAuthParam.gsbrcd[0] = '\0';
            gNetcheckAuthParam.alloc = sNetcheckWork->param.alloc;
            gNetcheckAuthParam.free = sNetcheckWork->param.free;

            if (DWC_Auth_Create(&gNetcheckAuthParam, sNetcheckHttp) != DWCAUTH_E_NOERR) {
                DWCi_Netcheck_SetError(DWCNETCHECK_E_AUTHINITERR);
                goto exit;
            }

            DWC_Auth_Join();

            if (DWC_Auth_GetError() != DWCAUTH_E_FINISH) {
                if (DWC_Auth_GetError() == DWCAUTH_E_DNSERR) {
                    sNetcheckWork->returncode = -1;
                } else {
                    DWC_Auth_GetResult(&result);
                    if (sNetcheckAllow302 == TRUE &&
                        (result.returncode == -23302 || DWC_Auth_GetError() == DWCAUTH_E_HTTPCONERR)) {
                        sNetcheckWork->returncode = 0;
                        DWC_Auth_Destroy();
                        DWCi_Netcheck_SetError(DWCNETCHECK_E_NETAVAIL);
                        goto exit;
                    }
                    sNetcheckWork->returncode = result.returncode;
                }

                DWC_Auth_Destroy();
                DWCi_Netcheck_SetError(DWCNETCHECK_E_AUTHERR);
                goto exit;
            }

            DWC_Auth_Destroy();
        }

        if (httpresult == 200) {
            sNetcheckWork->returncode = 0;
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NETAVAIL);
            goto exit;
        }

        sNetcheckWork->returncode = -4;
        sNetcheckHttpParam.url = gAuthHttpParam.url;
        sNetcheckHttpParam.action = DWCHTTP_POST;
        sNetcheckHttpParam.len_recvbuf = 4096;
        sNetcheckHttpParam.alloc = alloc;
        sNetcheckHttpParam.free = free;
        sNetcheckHttpParam.timeout = 40000;

        if (strcmp(gAuthHttpParam.url, "https://nas.nintendowifi.net/ac") != 0) {
            sNetcheckHttpParam.ignoreca = TRUE;
        }

        if (DWC_Http_Create(sNetcheckHttp, &sNetcheckHttpParam) != DWCHTTP_E_NOERR) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPINITERR);
            goto exit;
        }

        if (!DWC_Auth_GetCalInfoFromNVRAM(&calinfo) || !DWC_Auth_SetCalInfoToHttp(sNetcheckHttp, &calinfo, TRUE)) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_CANTADDPOSTITEM);
            goto exit;
        }

        if (DWC_Http_Add_PostBase64Item(sNetcheckHttp, "action", "parse", sizeof("parse") - 1) != DWCHTTP_E_NOERR ||
            DWC_Http_Add_PostBase64Item(sNetcheckHttp, "HTML", sNetcheckWork->body_302,
                                        strlen(sNetcheckWork->body_302)) != DWCHTTP_E_NOERR) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_CANTADDPOSTITEM);
            goto exit;
        }

        FREE(free, "DWCnetcheck->body_302", sNetcheckWork->body_302);
        sNetcheckWork->body_302 = NULL;

        if (DWC_Http_FinishHeader(sNetcheckHttp) != DWCHTTP_E_NOERR) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPINITERR);
            goto exit;
        }

        DWC_Http_StartThread(sNetcheckHttp, OS_GetThreadPriority(OS_GetCurrentThread()) - 1);
        if (sNetcheckHttp->thread.id != 0) {
            OS_JoinThread(&sNetcheckHttp->thread);
        }

        switch (sNetcheckHttp->error) {
            case DWCHTTP_E_CONERR:
                DWC_Http_Destroy(sNetcheckHttp);
                if (sNetcheckAllow302 == TRUE) {
                    sNetcheckWork->returncode = 0;
                    DWCi_Netcheck_SetError(DWCNETCHECK_E_NETAVAIL);
                    goto exit;
                }
                DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPERR);
                goto exit;
            case DWCHTTP_E_DNSERR:
                sNetcheckWork->returncode = -1;
            default:
                DWC_Http_Destroy(sNetcheckHttp);
                DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPERR);
                goto exit;
            case DWCHTTP_E_FINISH:
                break;
        }

        if (DWC_Http_ParseResult(sNetcheckHttp, FALSE) != TRUE) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPPARSEERR);
            goto exit;
        }

        httpresult = atoi(DWC_Http_GetResult(sNetcheckHttp, "httpresult"));
        if (errno == ERANGE) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPPARSEERR);
            goto exit;
        }

        if (httpresult != 200) {
            DWC_Http_Destroy(sNetcheckHttp);
            if (sNetcheckAllow302 == TRUE && httpresult == 302) {
                sNetcheckWork->returncode = 0;
                DWCi_Netcheck_SetError(DWCNETCHECK_E_NETAVAIL);
                goto exit;
            }
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPPARSEERR);
            goto exit;
        }

        if (DWC_Http_GetBase64DecodedResult(sNetcheckHttp, "returncd", returncd, sizeof(returncd)) <= 0) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NASPARSEERR);
            goto exit;
        }

        code = atoi(returncd);
        if (errno == ERANGE) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NASPARSEERR);
            goto exit;
        }

        if (sNetcheckAllow302 == TRUE && code == 114) {
            sNetcheckWork->returncode = 0;
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NETAVAIL);
            goto exit;
        }

        if (code >= 100) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_AUTHERR);
            goto exit;
        }

        url_len = DWC_Http_GetBase64DecodedResult(sNetcheckHttp, "url", NULL, 0);
        if (url_len <= 0) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NASPARSEERR);
            goto exit;
        }

        data_len = DWC_Http_GetBase64DecodedResult(sNetcheckHttp, "data", NULL, 0);
        if (data_len <= 0) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NASPARSEERR);
            goto exit;
        }

        wait_len = DWC_Http_GetBase64DecodedResult(sNetcheckHttp, "wait", NULL, 0);

        url = ALLOC(alloc, "url", url_len + 1);
        if (url == NULL) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_MEMERR);
            goto exit;
        }

        data = ALLOC(alloc, "data_len", data_len + 1);
        if (data == NULL) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_MEMERR);
            goto exit;
        }

        if (wait_len > 0) {
            wait = ALLOC(alloc, "wait_len", wait_len + 1);
            if (wait == NULL) {
                DWC_Http_Destroy(sNetcheckHttp);
                DWCi_Netcheck_SetError(DWCNETCHECK_E_MEMERR);
                goto exit;
            }
        }

        len = DWC_Http_GetBase64DecodedResult(sNetcheckHttp, "url", url, url_len + 1);
        if (len < 0) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NASPARSEERR);
            goto exit;
        }
        url[len] = '\0';

        len = DWC_Http_GetBase64DecodedResult(sNetcheckHttp, "data", data, data_len + 1);
        if (len < 0) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NASPARSEERR);
            goto exit;
        }
        data[len] = '\0';

        wait_time = 0;
        if (wait_len > 0) {
            len = DWC_Http_GetBase64DecodedResult(sNetcheckHttp, "wait", wait, wait_len + 1);
            if (len < 0) {
                DWC_Http_Destroy(sNetcheckHttp);
                DWCi_Netcheck_SetError(DWCNETCHECK_E_NASPARSEERR);
                goto exit;
            }
            wait[len] = '\0';

            wait_time = atoi(wait);
            if (errno == ERANGE) {
                DWC_Http_Destroy(sNetcheckHttp);
                DWCi_Netcheck_SetError(DWCNETCHECK_E_NASPARSEERR);
                goto exit;
            }

            wait_time *= 1000;
            if (wait_time > 180000) {
                wait_time = 180000;
            }
        }

        DWC_Http_Destroy(sNetcheckHttp);

        sNetcheckWork->returncode = -5;
        sNetcheckHttpParam.url = url;
        sNetcheckHttpParam.action = DWCHTTP_POST;
        sNetcheckHttpParam.len_recvbuf = 4096;
        sNetcheckHttpParam.alloc = alloc;
        sNetcheckHttpParam.free = free;
        sNetcheckHttpParam.timeout = 120000;

        if (DWC_Http_Create(sNetcheckHttp, &sNetcheckHttpParam) != DWCHTTP_E_NOERR) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPINITERR);
            goto exit;
        }

        if (DWC_Http_Add_Body(sNetcheckHttp, data) != DWCHTTP_E_NOERR) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_CANTADDPOSTITEM);
            goto exit;
        }

        if (DWC_Http_FinishHeader(sNetcheckHttp) != DWCHTTP_E_NOERR) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPINITERR);
            goto exit;
        }

        DWC_Http_StartThread(sNetcheckHttp, OS_GetThreadPriority(OS_GetCurrentThread()) - 1);
        if (sNetcheckHttp->thread.id != 0) {
            OS_JoinThread(&sNetcheckHttp->thread);
        }

        switch (sNetcheckHttp->error) {
            case DWCHTTP_E_DNSERR:
                sNetcheckWork->returncode = -1;
            default:
                DWC_Http_Destroy(sNetcheckHttp);
                DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPERR);
                goto exit;
            case DWCHTTP_E_FINISH:
                break;
        }

        if (DWC_Http_ParseResult(sNetcheckHttp, TRUE) != TRUE) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPPARSEERR);
            goto exit;
        }

        body = sNetcheckHttp->rep.buffer;
        if (body == NULL) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPPARSEERR);
            goto exit;
        }

        sNetcheckWork->body_wayport = ALLOC(alloc, "DWCnetcheck->body_wayport", strlen(body) + 1);
        if (sNetcheckWork->body_wayport == NULL) {
            DWC_Http_Destroy(sNetcheckHttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_MEMERR);
            goto exit;
        }
        strncpy(sNetcheckWork->body_wayport, body, strlen(body) + 1);

        DWC_Http_Destroy(sNetcheckHttp);
        OS_Sleep(wait_time);
    }

exit:
    if (url != NULL) {
        FREE(free, "url", url);
    }
    if (data != NULL) {
        FREE(free, "data", data);
    }
    if (wait != NULL) {
        FREE(free, "wait", wait);
    }
}

static void DWCi_Netcheck_SetError(DWCNetcheckError error) {
    OS_LockMutex(&sNetcheckWork->mutex);
    sNetcheckWork->error = error;
    OS_UnlockMutex(&sNetcheckWork->mutex);
}
