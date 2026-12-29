#include <nitro.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <auth/dwc_auth.h>
#include <auth/dwc_cal.h>
#include <auth/dwc_nastime.h>
#include <bm/util_wifiidtool.h>

#define AUTH_STACK_SIZE 4096
#define AUTH_THREAD_PRIO 16
#define AUTH_MAX_RETRY 2
#define AUTH_RETRY_WAIT 5000

#define AUTH_RETURNCODE_BASE 20000
#define AUTH_RETURNCODE_ERROR 20100
#define AUTH_RETURNCODE_MAX 30000

typedef struct {
    u8 stack[AUTH_STACK_SIZE];
    u8 initflag;
    DWCAuthError error;
    DWCAuthResult result;
    DWCAuthParam param;
    char unused[256];
    DWCHttp *http;
    OSThread thread;
    OSMutex mutex;
    BOOL abort;
} DWCAuth;

DWCHttpParam gAuthHttpParam = {"https://nas.test.nintendowifi.net/ac", DWCHTTP_POST, 4096, NULL, NULL, FALSE, 20000};

static BOOL sAuthIsWfc;
DWCAuthIngamesnCheckResult DWCauthingamesncheckresult;
static DWCAuth *sAuthWork;
static DWCWiFiInfo sAuthWiFiInfo;

extern BOOL gNetcheckRedirected;

static void DWCi_Auth_StartThread(void);
static DWCAuthError DWCi_Auth_StartRequest(BOOL init);
static void DWCi_Auth_ThreadMain(void *arg);
static DWCAuthError DWCi_Auth_HandleResponse(void);
static DWCAuthError DWCi_Auth_ParseResponse(void);
static DWCAuthError DWCi_Auth_AddPostItems(DWCHttp *http, const char *gsbrcd, const u16 *ingamesn);
static void DWCi_Auth_SetError(DWCAuthError error);

void DWC_Auth_SetCustomNas(const char *nasaddr) {
    gAuthHttpParam.url = nasaddr;
}

const char *DWCi_Auth_GetNasUrl(void) {
    return gAuthHttpParam.url;
}

DWCAuthError DWC_Auth_Create(DWCAuthParam *param, void *http) {
    DWCAuthAlloc authAlloc = param->alloc;

    if (sAuthWork != NULL) {
        return DWCAUTH_E_MEMERR;
    }

    sAuthWork = authAlloc((unsigned long)"ALLOC DWCauth", sizeof(DWCAuth));

    if (sAuthWork == NULL) {
        return DWCAUTH_E_MEMERR;
    }

    MI_CpuClear8(sAuthWork, sizeof(DWCAuth));
    sAuthWork->http = http;
    DWCauthingamesncheckresult = DWC_AUTH_INGAMESN_NOT_CHECKED;
    MI_CpuClear8(&sAuthWork->result, sizeof(DWCAuthResult));
    sAuthWork->result.returncode = AUTH_RETURNCODE_ERROR;
    sAuthWork->param = *param;
    sAuthWork->param.ingamesn[DWCAUTH_INGAMESN_LEN - 1] = 0;
    sAuthWork->param.gsbrcd[DWCAUTH_GSBRCDBYTES - 1] = '\0';
    sAuthWork->error = DWCi_Auth_StartRequest(TRUE);

    if (sAuthWork->error != DWCAUTH_E_NOERR) {
        return sAuthWork->error;
    }

    sAuthIsWfc = FALSE;
    DWCi_Auth_StartThread();

    return DWCAUTH_E_NOERR;
}

static void DWCi_Auth_StartThread(void) {
    OS_InitMutex(&sAuthWork->mutex);
    sAuthWork->abort = FALSE;

    if ((OS_GetThreadId(&sAuthWork->thread) != 0) && !OS_IsThreadTerminated(&sAuthWork->thread)) {
        return;
    }

    OS_CreateThread(&sAuthWork->thread, DWCi_Auth_ThreadMain, &sAuthWork, sAuthWork->stack + AUTH_STACK_SIZE,
                    AUTH_STACK_SIZE, AUTH_THREAD_PRIO);
    OS_WakeupThreadDirect(&sAuthWork->thread);
}

void DWC_Auth_Abort(void) {
    if (sAuthWork == NULL) {
        return;
    }

    OS_LockMutex(&sAuthWork->mutex);
    sAuthWork->abort = TRUE;
    OS_UnlockMutex(&sAuthWork->mutex);

    if (sAuthWork->http != NULL) {
        DWC_Http_Abort(sAuthWork->http);
    }

    if (OS_GetThreadId(&sAuthWork->thread) != 0) {
        OS_JoinThread(&sAuthWork->thread);
    }
}

void DWC_Auth_Destroy(void) {
    DWCAuthFree authFree;

    if (sAuthWork == NULL) {
        return;
    }

    authFree = sAuthWork->param.free;

    if (sAuthWork->http != NULL) {
        DWC_Http_Destroy(sAuthWork->http);
    }

    authFree((unsigned long)"FREE DWCauth", sAuthWork, 0);
    sAuthWork = NULL;
}

void DWC_Auth_Join(void) {
    if (OS_GetThreadId(&sAuthWork->thread) != 0) {
        OS_JoinThread(&sAuthWork->thread);
    }
}

DWCAuthError DWC_Auth_GetError(void) {
    DWCAuthError error;

    if (sAuthWork == NULL) {
        return DWCAUTH_E_NOTINITIALIZED;
    }

    OS_LockMutex(&sAuthWork->mutex);
    error = sAuthWork->error;
    OS_UnlockMutex(&sAuthWork->mutex);

    return error;
}

void DWC_Auth_GetResult(DWCAuthResult *result) {
    if (sAuthWork == NULL) {
        MI_CpuClear8(result, sizeof(DWCAuthResult));
    }

    MI_CpuCopy8(&sAuthWork->result, result, sizeof(DWCAuthResult));

    if ((result->returncode < AUTH_RETURNCODE_BASE) || (result->returncode >= AUTH_RETURNCODE_MAX)) {
        result->returncode = 20998;
    }

    if (result->returncode >= AUTH_RETURNCODE_ERROR) {
        result->returncode = -result->returncode;
    }
}

static DWCAuthError DWCi_Auth_StartRequest(BOOL init) {
    if (strcmp(gAuthHttpParam.url, "https://nas.nintendowifi.net/ac") != 0) {
        gAuthHttpParam.ignoreca = TRUE;
    }

    gAuthHttpParam.alloc = sAuthWork->param.alloc;
    gAuthHttpParam.free = sAuthWork->param.free;

    if (DWC_Http_Create(sAuthWork->http, &gAuthHttpParam) != DWCHTTP_E_NOERR) {
        return DWCAUTH_E_HTTPINITERR;
    }

    if (init == TRUE) {
        DWCi_BM_GetWiFiInfo(&sAuthWiFiInfo);
    }

    sAuthWork->error = DWCi_Auth_AddPostItems(sAuthWork->http, sAuthWork->param.gsbrcd, sAuthWork->param.ingamesn);

    if (sAuthWork->error != DWCAUTH_E_NOERR) {
        return DWCAUTH_E_HTTPINITERR;
    }

    if (DWC_Http_FinishHeader(sAuthWork->http) != DWCHTTP_E_NOERR) {
        return DWCAUTH_E_HTTPINITERR;
    }

    DWC_Http_StartThread(sAuthWork->http, OS_GetThreadPriority(OS_GetCurrentThread()) - 1);

    return DWCAUTH_E_NOERR;
}

static void DWCi_Auth_ThreadMain(void *arg) {
#pragma unused(arg)
    int retry = 0;
    BOOL init;
    OSTick start;
    DWCAuthError error;

    while (TRUE) {
        if (OS_GetThreadId(&sAuthWork->http->thread) != 0) {
            OS_JoinThread(&sAuthWork->http->thread);
        }

        if (sAuthWork->http->error != DWCHTTP_E_FINISH) {
            sAuthWork->result.returncode = AUTH_RETURNCODE_ERROR;

            if (sAuthWork->http->error == DWCHTTP_E_ABORT) {
                DWCi_Auth_SetError(DWCAUTH_E_ABORT);
                return;
            }

            if (retry > AUTH_MAX_RETRY) {
                if (sAuthWork->http->error == DWCHTTP_E_DNSERR) {
                    DWCi_Auth_SetError(DWCAUTH_E_DNSERR);
                    return;
                }

                if (sAuthWork->http->error == DWCHTTP_E_CONERR) {
                    DWCi_Auth_SetError(DWCAUTH_E_HTTPCONERR);
                    return;
                }

                DWCi_Auth_SetError(DWCAUTH_E_HTTPERR);
                return;
            }

            retry++;
            init = TRUE;
        } else {
            error = DWCi_Auth_HandleResponse();

            switch (error) {
            case DWCAUTH_E_FINISH:
                DWCi_Auth_SetError(DWCAUTH_E_FINISH);
                return;
            case DWCAUTH_E_NASALREADYEXIST:
                if (retry > AUTH_MAX_RETRY) {
                    DWCi_Auth_SetError(DWCAUTH_E_NASALREADYEXIST);
                    return;
                }

                retry++;
                init = FALSE;
                break;
            case DWCAUTH_E_NASACCTEXPIRE:
                DWCi_Auth_SetError(error);
                return;
            default:
                if (retry >= AUTH_MAX_RETRY) {
                    DWCi_Auth_SetError(error);
                    return;
                }

                retry++;
                init = TRUE;
                break;
            }
        }

        start = OS_GetTick();

        while (OS_TicksToMilliSeconds(OS_GetTick() - start) < AUTH_RETRY_WAIT) {
            OS_LockMutex(&sAuthWork->mutex);

            if (sAuthWork->abort == TRUE) {
                sAuthWork->result.returncode = AUTH_RETURNCODE_ERROR;
                OS_UnlockMutex(&sAuthWork->mutex);
                DWCi_Auth_SetError(DWCAUTH_E_ABORT);
                return;
            }

            OS_UnlockMutex(&sAuthWork->mutex);
            OS_Sleep(AUTH_RETRY_WAIT);
        }

        DWC_Http_Destroy(sAuthWork->http);
        OS_LockMutex(&sAuthWork->mutex);
        sAuthWork->error = DWCi_Auth_StartRequest(init);

        if (sAuthWork->error != DWCAUTH_E_NOERR) {
            sAuthWork->result.returncode = AUTH_RETURNCODE_ERROR;
            OS_UnlockMutex(&sAuthWork->mutex);
            return;
        }

        OS_UnlockMutex(&sAuthWork->mutex);
    }
}

static DWCAuthError DWCi_Auth_HandleResponse(void) {
    DWCAuthAlloc authAlloc = sAuthWork->param.alloc;
    DWCAuthFree authFree = sAuthWork->param.free;
    void *work;

    if (DWC_Http_ParseResult(sAuthWork->http, FALSE) != TRUE) {
        sAuthWork->result.returncode = AUTH_RETURNCODE_ERROR;
        return DWCAUTH_E_NASPARSEERR;
    }

    if (DWCi_Auth_ParseResponse() != DWCAUTH_E_NOERR) {
        return DWCAUTH_E_NASPARSEERR;
    }

    if (sAuthWork->result.returncode < AUTH_RETURNCODE_ERROR) {
        if (sAuthWork->result.returncode == 20002) {
            work = authAlloc((unsigned long)"ALLOC bmwork", 0x700 + 31);

            if (work == NULL) {
                sAuthWork->result.returncode = AUTH_RETURNCODE_ERROR;
                return DWCAUTH_E_MEMERR;
            }

            if (DWCi_AUTH_UpDateWiFiID(&sAuthWiFiInfo, (void *)MATH_ROUNDUP((u32)work, 32)) != TRUE) {
                authFree((unsigned long)"FREE bmwork", work, 0);
                sAuthWork->result.returncode = AUTH_RETURNCODE_ERROR;
                return DWCAUTH_E_BMERR;
            }

            authFree((unsigned long)"FREE bmwork", work, 0);
        }

        return DWCAUTH_E_FINISH;
    }

    switch (sAuthWork->result.returncode) {
        case 20104:
            DWCi_AUTH_RemakeWiFiID(&sAuthWiFiInfo);
            sAuthWork->result.returncode = 20104;
            return DWCAUTH_E_NASALREADYEXIST;
        case 20108:
            work = authAlloc((unsigned long)"ALLOC bmwork", 0x700);

            if (work == NULL) {
                sAuthWork->result.returncode = 20108;
                return DWCAUTH_E_NASACCTEXPIRE;
            }

            DWCi_AUTH_MakeWiFiID((void *)MATH_ROUNDUP((u32)work, 32));
            authFree((unsigned long)"FREE bmwork", work, 0);
            sAuthWork->result.returncode = 20108;
            return DWCAUTH_E_NASACCTEXPIRE;
    }

    return DWCAUTH_E_NASERR;
}

static DWCAuthError DWCi_Auth_ParseResponse(void) {
    char *end = NULL;
    int code;

    end = DWC_Http_GetResult(sAuthWork->http, "Date");

    if (end != NULL) {
        DWC_Auth_SetNasTimeDiff(end);
    }

    end = NULL;
    errno = 0;
    code = atoi(DWC_Http_GetResult(sAuthWork->http, "httpresult"));

    if (errno == ERANGE) {
        sAuthWork->result.returncode = 20101;
        return DWCAUTH_E_HTTPPARSEERR;
    }

    if (code != 200) {
        sAuthWork->result.returncode = code + 23000;
        return DWCAUTH_E_NASERR;
    }

    if (DWC_Http_GetBase64DecodedResult(sAuthWork->http, "returncd", sAuthWork->result.retcode,
                                        sizeof(sAuthWork->result.retcode)) <= 0) {
        sAuthWork->result.returncode = 20101;
        return DWCAUTH_E_NASPARSEERR;
    }

    code = strtol(sAuthWork->result.retcode, &end, 10);

    if (end != sAuthWork->result.retcode + strlen(sAuthWork->result.retcode)) {
        sAuthWork->result.returncode = 20101;
        return DWCAUTH_E_HTTPPARSEERR;
    }

    sAuthWork->result.returncode = code + AUTH_RETURNCODE_BASE;

    if (code < 100) {
        sAuthWork->result.token[0] = '\0';
        sAuthWork->result.locator[0] = '\0';
        sAuthWork->result.challenge[0] = '\0';
        sAuthWork->result.datetime[0] = '\0';
        sAuthWork->result.cookie[0] = '\0';

        DWC_Http_GetBase64DecodedResult(sAuthWork->http, "token", sAuthWork->result.token,
                                        sizeof(sAuthWork->result.token));
        DWC_Http_GetBase64DecodedResult(sAuthWork->http, "locator", sAuthWork->result.locator,
                                        sizeof(sAuthWork->result.locator));
        DWC_Http_GetBase64DecodedResult(sAuthWork->http, "challenge", sAuthWork->result.challenge,
                                        sizeof(sAuthWork->result.challenge));
        DWC_Http_GetBase64DecodedResult(sAuthWork->http, "datetime", sAuthWork->result.datetime,
                                        sizeof(sAuthWork->result.datetime));
        DWC_Http_GetRawResult(sAuthWork->http, "Set-Cookie", sAuthWork->result.cookie,
                              sizeof(sAuthWork->result.cookie));
        sAuthWork->result.cookie[43] = '\0';

        if (code != 40) {
            DWCauthingamesncheckresult = DWC_AUTH_INGAMESN_VALID;
        }
        else {
            DWCauthingamesncheckresult = DWC_AUTH_INGAMESN_INVALID;
        }
    }

    return DWCAUTH_E_NOERR;
}

static DWCAuthError DWCi_Auth_AddPostItems(DWCHttp *http, const char *gsbrcd, const u16 *ingamesn) {
    DWCAuthCalInfo info;

    if (sAuthWiFiInfo.attestedUserId == 0) {
        if (DWC_Http_Add_PostBase64Item(http, "action", "acctcreate", strlen("acctcreate")) != DWCHTTP_E_NOERR) {
            return DWCAUTH_E_CANTADDPOSTITEM;
        }
    } else {
        if (DWC_Http_Add_PostBase64Item(http, "action", "login", strlen("login")) != DWCHTTP_E_NOERR) {
            return DWCAUTH_E_CANTADDPOSTITEM;
        }

        if (DWC_Http_Add_PostBase64Item(http, "gsbrcd", gsbrcd, strlen(gsbrcd)) != DWCHTTP_E_NOERR) {
            return DWCAUTH_E_CANTADDPOSTITEM;
        }
    }

    if (!DWC_Auth_GetCalInfoFromWiFiInfo(&info, &sAuthWiFiInfo)) {
        return DWCAUTH_E_CALERR;
    }

    if (!DWC_Auth_SetCalInfoToHttp(http, &info, gNetcheckRedirected)) {
        return DWCAUTH_E_CANTADDPOSTITEM;
    }

    if (sAuthIsWfc == TRUE) {
        if (DWC_Http_Add_PostBase64Item(http, "iswfc", "Y", strlen("Y")) != DWCHTTP_E_NOERR) {
            return DWCAUTH_E_CANTADDPOSTITEM;
        }
    }

    if (wcslen(ingamesn) != 0) {
        if (DWC_Http_Add_PostBase64Item(http, "ingamesn", (const char *)ingamesn, wcslen(ingamesn) * sizeof(u16)) != DWCHTTP_E_NOERR) {
            return DWCAUTH_E_CANTADDPOSTITEM;
        }
    }

    return DWCAUTH_E_NOERR;
}

static void DWCi_Auth_SetError(DWCAuthError error) {
    OS_LockMutex(&sAuthWork->mutex);
    sAuthWork->error = error;
    OS_UnlockMutex(&sAuthWork->mutex);
}
