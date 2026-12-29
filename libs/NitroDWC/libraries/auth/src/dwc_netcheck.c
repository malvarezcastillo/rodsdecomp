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

extern DWCHttpParam data_ov062_021c9e94;

static void func_ov062_021684cc(void);
static void func_ov062_02168554(void *arg);
static void func_ov062_02169468(DWCNetcheckError error);

static const char *data_ov062_021ca350 = "http://conntest.nintendowifi.net/";

static DWCHttp *data_ov062_021cf5fc = NULL;
static int data_ov062_021cf5f8 = 0;
static BOOL data_ov062_021cf5f4 = FALSE;
static DWCNetcheck *data_ov062_021cf5e8 = NULL;
BOOL data_ov062_021cf5ec = FALSE;
static u32 data_ov062_021cf5f0 = 0;
static DWCHttpParam data_ov062_021cf600 = {0};
extern DWCAuthParam data_ov062_021cf61c;

DWCNetcheckError DWC_Netcheck_Create(DWCNetcheckParam *param) {
    DWCAuthAlloc alloc = param->alloc;

    if (data_ov062_021cf5e8 != NULL) {
        return DWCNETCHECK_E_MEMERR;
    }

    data_ov062_021cf5e8 = ALLOC(alloc, "DWCnetcheck", sizeof(DWCNetcheck));
    if (data_ov062_021cf5e8 == NULL) {
        return DWCNETCHECK_E_MEMERR;
    }

    MI_CpuClear8(data_ov062_021cf5e8, sizeof(DWCNetcheck));
    data_ov062_021cf5e8->returncode = -99999;
    data_ov062_021cf5e8->param = *param;

    if (data_ov062_021cf5fc != NULL) {
        return DWCNETCHECK_E_MEMERR;
    }

    data_ov062_021cf5fc = ALLOC(alloc, "DWChttp", sizeof(DWCHttp));
    if (data_ov062_021cf5fc == NULL) {
        return DWCNETCHECK_E_MEMERR;
    }

    data_ov062_021cf5ec = FALSE;
    OS_InitMutex(&data_ov062_021cf5e8->mutex);
    func_ov062_021684cc();

    return DWCNETCHECK_E_NOERR;
}

void DWC_Netcheck_Destroy(void) {
    DWCAuthFree free = data_ov062_021cf5e8->param.free;

    if (data_ov062_021cf5fc != NULL) {
        DWC_Http_Destroy(data_ov062_021cf5fc);
        FREE(free, "DWChttp", data_ov062_021cf5fc);
        data_ov062_021cf5fc = NULL;
    }

    DWC_Auth_Destroy();

    if (data_ov062_021cf5e8 == NULL) {
        return;
    }

    if (data_ov062_021cf5e8->body_302 != NULL) {
        FREE(free, "DWCnetcheck->body_302", data_ov062_021cf5e8->body_302);
        data_ov062_021cf5e8->body_302 = NULL;
    }

    if (data_ov062_021cf5e8->body_wayport != NULL) {
        FREE(free, "DWCnetcheck->body_wayport", data_ov062_021cf5e8->body_wayport);
        data_ov062_021cf5e8->body_wayport = NULL;
    }

    FREE(free, "DWCnetcheck", data_ov062_021cf5e8);
    data_ov062_021cf5e8 = NULL;
}

void DWC_Netcheck_Abort(void) {
    if (data_ov062_021cf5e8 == NULL) {
        return;
    }

    if (data_ov062_021cf5fc != NULL) {
        DWC_Http_Abort(data_ov062_021cf5fc);
    }

    DWC_Auth_Abort();

    if (data_ov062_021cf5e8->thread.id != 0) {
        OS_JoinThread(&data_ov062_021cf5e8->thread);
    }

    data_ov062_021cf5e8->returncode = -7;
}

DWCNetcheckError DWC_Netcheck_GetError(void) {
    DWCNetcheckError error;

    OS_LockMutex(&data_ov062_021cf5e8->mutex);
    error = data_ov062_021cf5e8->error;
    OS_UnlockMutex(&data_ov062_021cf5e8->mutex);

    return error;
}

int DWC_Netcheck_GetReturnCode(void) {
    return data_ov062_021cf5e8->returncode;
}

void DWC_Netcheck_SetAllow302(BOOL allow302) {
    data_ov062_021cf5f4 = allow302;
}

// Reconstruction. No function in the ROM uses data_ov062_021cf5f8, but the compiler only keeps it in this place if a
// function addresses it together with the other variables.
BOOL DWC_SimpleNetcheckAsync(int timeout) {
    data_ov062_021cf5f4 = FALSE;
    data_ov062_021cf5f8 = timeout;
    return TRUE;
}

static void func_ov062_021684cc(void) {
    if (data_ov062_021cf5e8->thread.id == 0 || OS_IsThreadTerminated(&data_ov062_021cf5e8->thread)) {
        OS_CreateThread(&data_ov062_021cf5e8->thread, func_ov062_02168554, data_ov062_021cf5e8, data_ov062_021cf5e8->stack + NETCHECK_STACK_SIZE, NETCHECK_STACK_SIZE, NETCHECK_THREAD_PRIO);
        OS_WakeupThreadDirect(&data_ov062_021cf5e8->thread);
    }
}

static void func_ov062_02168554(void *arg) {
#pragma unused(arg)
    DWCAuthResult result;
    DWCAuthCalInfo calinfo;
    DWCWiFiInfo wifiinfo;
    char returncd[4];
    int httpresult;
    DWCAuthAlloc alloc = data_ov062_021cf5e8->param.alloc;
    DWCAuthFree free = data_ov062_021cf5e8->param.free;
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
        data_ov062_021cf600.url = data_ov062_021ca350;
        data_ov062_021cf600.action = DWCHTTP_GET;
        data_ov062_021cf600.len_recvbuf = 4096;
        data_ov062_021cf600.alloc = alloc;
        data_ov062_021cf600.free = free;
        data_ov062_021cf600.timeout = 20000;

        data_ov062_021cf5e8->returncode = -2;

        if (DWC_Http_Create(data_ov062_021cf5fc, &data_ov062_021cf600) != DWCHTTP_E_NOERR) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_HTTPINITERR);
            goto exit;
        }

        if (DWC_Http_FinishHeader(data_ov062_021cf5fc) != DWCHTTP_E_NOERR) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_HTTPINITERR);
            goto exit;
        }

        DWC_Http_StartThread(data_ov062_021cf5fc, OS_GetThreadPriority(OS_GetCurrentThread()) - 1);
        if (data_ov062_021cf5fc->thread.id != 0) {
            OS_JoinThread(&data_ov062_021cf5fc->thread);
        }

        switch (data_ov062_021cf5fc->error) {
        case DWCHTTP_E_DNSERR:
            data_ov062_021cf5e8->returncode = -1;
        default:
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_HTTPERR);
            goto exit;
        case DWCHTTP_E_FINISH:
            break;
        }

        if (DWC_Http_ParseResult(data_ov062_021cf5fc, FALSE) != TRUE) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_HTTPPARSEERR);
            goto exit;
        }

        httpresult = atoi(DWC_Http_GetResult(data_ov062_021cf5fc, "httpresult"));
        if (errno == ERANGE) {
            func_ov062_02169468(DWCNETCHECK_E_HTTPPARSEERR);
            goto exit;
        }

        switch (httpresult) {
        case 200:
            data_ov062_021cf5f0 = data_ov062_021cf5fc->hostip;
            break;
        case 302:
            data_ov062_021cf5ec = TRUE;

            if (data_ov062_021cf5e8->body_wayport != NULL) {
                data_ov062_021cf5e8->returncode = -6;
                DWC_Http_Destroy(data_ov062_021cf5fc);

                data_ov062_021cf600.url = data_ov062_021c9e94.url;
                data_ov062_021cf600.action = DWCHTTP_POST;
                data_ov062_021cf600.len_recvbuf = 512;
                data_ov062_021cf600.alloc = alloc;
                data_ov062_021cf600.free = free;
                data_ov062_021cf600.timeout = 20000;

                if (strcmp(data_ov062_021c9e94.url, "https://nas.nintendowifi.net/ac") != 0) {
                    data_ov062_021cf600.ignoreca = TRUE;
                }

                if (DWC_Http_Create(data_ov062_021cf5fc, &data_ov062_021cf600) != DWCHTTP_E_NOERR) {
                    DWC_Http_Destroy(data_ov062_021cf5fc);
                    func_ov062_02169468(DWCNETCHECK_E_HTTPINITERR);
                    goto exit;
                }

                if (!DWC_Auth_GetCalInfoFromNVRAM(&calinfo) || !DWC_Auth_SetCalInfoToHttp(data_ov062_021cf5fc, &calinfo, TRUE)) {
                    DWC_Http_Destroy(data_ov062_021cf5fc);
                    func_ov062_02169468(DWCNETCHECK_E_CANTADDPOSTITEM);
                    goto exit;
                }

                if (DWC_Http_Add_PostBase64Item(data_ov062_021cf5fc, "action", "message", sizeof("message") - 1) != DWCHTTP_E_NOERR || DWC_Http_Add_PostBase64Item(data_ov062_021cf5fc, "HotSpotResponse", data_ov062_021cf5e8->body_wayport, strlen(data_ov062_021cf5e8->body_wayport)) != DWCHTTP_E_NOERR) {
                    DWC_Http_Destroy(data_ov062_021cf5fc);
                    func_ov062_02169468(DWCNETCHECK_E_CANTADDPOSTITEM);
                    goto exit;
                }

                FREE(free, "DWCnetcheck->body_wayport", data_ov062_021cf5e8->body_wayport);
                data_ov062_021cf5e8->body_wayport = NULL;

                if (DWC_Http_FinishHeader(data_ov062_021cf5fc) != DWCHTTP_E_NOERR) {
                    DWC_Http_Destroy(data_ov062_021cf5fc);
                    func_ov062_02169468(DWCNETCHECK_E_HTTPINITERR);
                    goto exit;
                }

                DWC_Http_StartThread(data_ov062_021cf5fc, OS_GetThreadPriority(OS_GetCurrentThread()) - 1);
                if (data_ov062_021cf5fc->thread.id != 0) {
                    OS_JoinThread(&data_ov062_021cf5fc->thread);
                }

                switch (data_ov062_021cf5fc->error) {
                case DWCHTTP_E_DNSERR:
                    data_ov062_021cf5e8->returncode = -1;
                default:
                    DWC_Http_Destroy(data_ov062_021cf5fc);
                    func_ov062_02169468(DWCNETCHECK_E_HTTPERR);
                    goto exit;
                case DWCHTTP_E_FINISH:
                    break;
                }

                DWC_Http_Destroy(data_ov062_021cf5fc);
                func_ov062_02169468(DWCNETCHECK_E_302TWICE);
                goto exit;
            }

            body = data_ov062_021cf5fc->rep.buffer;
            if (body == NULL) {
                DWC_Http_Destroy(data_ov062_021cf5fc);
                func_ov062_02169468(DWCNETCHECK_E_HTTPPARSEERR);
                goto exit;
            }

            data_ov062_021cf5e8->body_302 = ALLOC(alloc, "DWCnetcheck->body_302", strlen(body) + 1);
            if (data_ov062_021cf5e8->body_302 == NULL) {
                DWC_Http_Destroy(data_ov062_021cf5fc);
                func_ov062_02169468(DWCNETCHECK_E_MEMERR);
                goto exit;
            }
            strncpy(data_ov062_021cf5e8->body_302, body, strlen(body) + 1);
            break;
        default:
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_NETUNAVAIL);
            goto exit;
        }

        DWC_Http_Destroy(data_ov062_021cf5fc);

        DWCi_BM_GetWiFiInfo(&wifiinfo);
        if (wifiinfo.attestedUserId == 0) {
            data_ov062_021cf5e8->returncode = -3;
            data_ov062_021cf61c.ingamesn[0] = 0;
            data_ov062_021cf61c.gsbrcd[0] = '\0';
            data_ov062_021cf61c.alloc = data_ov062_021cf5e8->param.alloc;
            data_ov062_021cf61c.free = data_ov062_021cf5e8->param.free;

            if (DWC_Auth_Create(&data_ov062_021cf61c, data_ov062_021cf5fc) != DWCAUTH_E_NOERR) {
                func_ov062_02169468(DWCNETCHECK_E_AUTHINITERR);
                goto exit;
            }

            DWC_Auth_Join();

            if (DWC_Auth_GetError() != DWCAUTH_E_FINISH) {
                if (DWC_Auth_GetError() == DWCAUTH_E_DNSERR) {
                    data_ov062_021cf5e8->returncode = -1;
                } else {
                    DWC_Auth_GetResult(&result);
                    if (data_ov062_021cf5f4 == TRUE && (result.returncode == -23302 || DWC_Auth_GetError() == DWCAUTH_E_HTTPCONERR)) {
                        data_ov062_021cf5e8->returncode = 0;
                        DWC_Auth_Destroy();
                        func_ov062_02169468(DWCNETCHECK_E_NETAVAIL);
                        goto exit;
                    }
                    data_ov062_021cf5e8->returncode = result.returncode;
                }

                DWC_Auth_Destroy();
                func_ov062_02169468(DWCNETCHECK_E_AUTHERR);
                goto exit;
            }

            DWC_Auth_Destroy();
        }

        if (httpresult == 200) {
            data_ov062_021cf5e8->returncode = 0;
            func_ov062_02169468(DWCNETCHECK_E_NETAVAIL);
            goto exit;
        }

        data_ov062_021cf5e8->returncode = -4;
        data_ov062_021cf600.url = data_ov062_021c9e94.url;
        data_ov062_021cf600.action = DWCHTTP_POST;
        data_ov062_021cf600.len_recvbuf = 4096;
        data_ov062_021cf600.alloc = alloc;
        data_ov062_021cf600.free = free;
        data_ov062_021cf600.timeout = 40000;

        if (strcmp(data_ov062_021c9e94.url, "https://nas.nintendowifi.net/ac") != 0) {
            data_ov062_021cf600.ignoreca = TRUE;
        }

        if (DWC_Http_Create(data_ov062_021cf5fc, &data_ov062_021cf600) != DWCHTTP_E_NOERR) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_HTTPINITERR);
            goto exit;
        }

        if (!DWC_Auth_GetCalInfoFromNVRAM(&calinfo) || !DWC_Auth_SetCalInfoToHttp(data_ov062_021cf5fc, &calinfo, TRUE)) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_CANTADDPOSTITEM);
            goto exit;
        }

        if (DWC_Http_Add_PostBase64Item(data_ov062_021cf5fc, "action", "parse", sizeof("parse") - 1) != DWCHTTP_E_NOERR || DWC_Http_Add_PostBase64Item(data_ov062_021cf5fc, "HTML", data_ov062_021cf5e8->body_302, strlen(data_ov062_021cf5e8->body_302)) != DWCHTTP_E_NOERR) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_CANTADDPOSTITEM);
            goto exit;
        }

        FREE(free, "DWCnetcheck->body_302", data_ov062_021cf5e8->body_302);
        data_ov062_021cf5e8->body_302 = NULL;

        if (DWC_Http_FinishHeader(data_ov062_021cf5fc) != DWCHTTP_E_NOERR) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_HTTPINITERR);
            goto exit;
        }

        DWC_Http_StartThread(data_ov062_021cf5fc, OS_GetThreadPriority(OS_GetCurrentThread()) - 1);
        if (data_ov062_021cf5fc->thread.id != 0) {
            OS_JoinThread(&data_ov062_021cf5fc->thread);
        }

        switch (data_ov062_021cf5fc->error) {
        case DWCHTTP_E_CONERR:
            DWC_Http_Destroy(data_ov062_021cf5fc);
            if (data_ov062_021cf5f4 == TRUE) {
                data_ov062_021cf5e8->returncode = 0;
                func_ov062_02169468(DWCNETCHECK_E_NETAVAIL);
                goto exit;
            }
            func_ov062_02169468(DWCNETCHECK_E_HTTPERR);
            goto exit;
        case DWCHTTP_E_DNSERR:
            data_ov062_021cf5e8->returncode = -1;
        default:
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_HTTPERR);
            goto exit;
        case DWCHTTP_E_FINISH:
            break;
        }

        if (DWC_Http_ParseResult(data_ov062_021cf5fc, FALSE) != TRUE) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_HTTPPARSEERR);
            goto exit;
        }

        httpresult = atoi(DWC_Http_GetResult(data_ov062_021cf5fc, "httpresult"));
        if (errno == ERANGE) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_HTTPPARSEERR);
            goto exit;
        }

        if (httpresult != 200) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            if (data_ov062_021cf5f4 == TRUE && httpresult == 302) {
                data_ov062_021cf5e8->returncode = 0;
                func_ov062_02169468(DWCNETCHECK_E_NETAVAIL);
                goto exit;
            }
            func_ov062_02169468(DWCNETCHECK_E_HTTPPARSEERR);
            goto exit;
        }

        if (DWC_Http_GetBase64DecodedResult(data_ov062_021cf5fc, "returncd", returncd, sizeof(returncd)) <= 0) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_NASPARSEERR);
            goto exit;
        }

        code = atoi(returncd);
        if (errno == ERANGE) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_NASPARSEERR);
            goto exit;
        }

        if (data_ov062_021cf5f4 == TRUE && code == 114) {
            data_ov062_021cf5e8->returncode = 0;
            func_ov062_02169468(DWCNETCHECK_E_NETAVAIL);
            goto exit;
        }

        if (code >= 100) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_AUTHERR);
            goto exit;
        }

        url_len = DWC_Http_GetBase64DecodedResult(data_ov062_021cf5fc, "url", NULL, 0);
        if (url_len <= 0) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_NASPARSEERR);
            goto exit;
        }

        data_len = DWC_Http_GetBase64DecodedResult(data_ov062_021cf5fc, "data", NULL, 0);
        if (data_len <= 0) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_NASPARSEERR);
            goto exit;
        }

        wait_len = DWC_Http_GetBase64DecodedResult(data_ov062_021cf5fc, "wait", NULL, 0);

        url = ALLOC(alloc, "url", url_len + 1);
        if (url == NULL) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_MEMERR);
            goto exit;
        }

        data = ALLOC(alloc, "data_len", data_len + 1);
        if (data == NULL) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_MEMERR);
            goto exit;
        }

        if (wait_len > 0) {
            wait = ALLOC(alloc, "wait_len", wait_len + 1);
            if (wait == NULL) {
                DWC_Http_Destroy(data_ov062_021cf5fc);
                func_ov062_02169468(DWCNETCHECK_E_MEMERR);
                goto exit;
            }
        }

        len = DWC_Http_GetBase64DecodedResult(data_ov062_021cf5fc, "url", url, url_len + 1);
        if (len < 0) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_NASPARSEERR);
            goto exit;
        }
        url[len] = '\0';

        len = DWC_Http_GetBase64DecodedResult(data_ov062_021cf5fc, "data", data, data_len + 1);
        if (len < 0) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_NASPARSEERR);
            goto exit;
        }
        data[len] = '\0';

        wait_time = 0;
        if (wait_len > 0) {
            len = DWC_Http_GetBase64DecodedResult(data_ov062_021cf5fc, "wait", wait, wait_len + 1);
            if (len < 0) {
                DWC_Http_Destroy(data_ov062_021cf5fc);
                func_ov062_02169468(DWCNETCHECK_E_NASPARSEERR);
                goto exit;
            }
            wait[len] = '\0';

            wait_time = atoi(wait);
            if (errno == ERANGE) {
                DWC_Http_Destroy(data_ov062_021cf5fc);
                func_ov062_02169468(DWCNETCHECK_E_NASPARSEERR);
                goto exit;
            }

            wait_time *= 1000;
            if (wait_time > 180000) {
                wait_time = 180000;
            }
        }

        DWC_Http_Destroy(data_ov062_021cf5fc);

        data_ov062_021cf5e8->returncode = -5;
        data_ov062_021cf600.url = url;
        data_ov062_021cf600.action = DWCHTTP_POST;
        data_ov062_021cf600.len_recvbuf = 4096;
        data_ov062_021cf600.alloc = alloc;
        data_ov062_021cf600.free = free;
        data_ov062_021cf600.timeout = 120000;

        if (DWC_Http_Create(data_ov062_021cf5fc, &data_ov062_021cf600) != DWCHTTP_E_NOERR) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_HTTPINITERR);
            goto exit;
        }

        if (DWC_Http_Add_Body(data_ov062_021cf5fc, data) != DWCHTTP_E_NOERR) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_CANTADDPOSTITEM);
            goto exit;
        }

        if (DWC_Http_FinishHeader(data_ov062_021cf5fc) != DWCHTTP_E_NOERR) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_HTTPINITERR);
            goto exit;
        }

        DWC_Http_StartThread(data_ov062_021cf5fc, OS_GetThreadPriority(OS_GetCurrentThread()) - 1);
        if (data_ov062_021cf5fc->thread.id != 0) {
            OS_JoinThread(&data_ov062_021cf5fc->thread);
        }

        switch (data_ov062_021cf5fc->error) {
        case DWCHTTP_E_DNSERR:
            data_ov062_021cf5e8->returncode = -1;
        default:
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_HTTPERR);
            goto exit;
        case DWCHTTP_E_FINISH:
            break;
        }

        if (DWC_Http_ParseResult(data_ov062_021cf5fc, TRUE) != TRUE) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_HTTPPARSEERR);
            goto exit;
        }

        body = data_ov062_021cf5fc->rep.buffer;
        if (body == NULL) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_HTTPPARSEERR);
            goto exit;
        }

        data_ov062_021cf5e8->body_wayport = ALLOC(alloc, "DWCnetcheck->body_wayport", strlen(body) + 1);
        if (data_ov062_021cf5e8->body_wayport == NULL) {
            DWC_Http_Destroy(data_ov062_021cf5fc);
            func_ov062_02169468(DWCNETCHECK_E_MEMERR);
            goto exit;
        }
        strncpy(data_ov062_021cf5e8->body_wayport, body, strlen(body) + 1);

        DWC_Http_Destroy(data_ov062_021cf5fc);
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

static void func_ov062_02169468(DWCNetcheckError error) {
    OS_LockMutex(&data_ov062_021cf5e8->mutex);
    data_ov062_021cf5e8->error = error;
    OS_UnlockMutex(&data_ov062_021cf5e8->mutex);
}
