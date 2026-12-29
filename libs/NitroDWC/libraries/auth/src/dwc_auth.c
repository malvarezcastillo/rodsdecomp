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


DWCHttpParam data_ov062_021c9e94 = {
    "https://nas.test.nintendowifi.net/ac", DWCHTTP_POST, 4096, NULL, NULL, FALSE, 20000
};

static BOOL data_ov062_021cf5c8;
DWCAuthIngamesnCheckResult DWCauthingamesncheckresult;
static DWCAuth *data_ov062_021cf5cc;
static DWCWiFiInfo data_ov062_021cf5d0;

extern BOOL data_ov062_021cf5ec;


static void func_ov062_02165b80(void);
static DWCAuthError func_ov062_02165e24(BOOL init);
static void func_ov062_02165f34(void *arg);
static DWCAuthError func_ov062_021661e8(void);
static DWCAuthError func_ov062_021663c0(void);
static DWCAuthError func_ov062_02166688(DWCHttp *http, const char *gsbrcd, const u16 *ingamesn);
static void func_ov062_0216682c(DWCAuthError error);


void DWC_Auth_SetCustomNas(const char *nasaddr) {
    data_ov062_021c9e94.url = nasaddr;
}

const char *func_ov062_02165a4c(void) {
    return data_ov062_021c9e94.url;
}

DWCAuthError DWC_Auth_Create(DWCAuthParam *param, void *http) {
    DWCAuthAlloc authAlloc = param->alloc;

    if (data_ov062_021cf5cc != NULL) {
        return DWCAUTH_E_MEMERR;
    }

    data_ov062_021cf5cc = authAlloc((unsigned long)"ALLOC DWCauth", sizeof(DWCAuth));

    if (data_ov062_021cf5cc == NULL) {
        return DWCAUTH_E_MEMERR;
    }

    MI_CpuClear8(data_ov062_021cf5cc, sizeof(DWCAuth));
    data_ov062_021cf5cc->http = http;
    DWCauthingamesncheckresult = DWC_AUTH_INGAMESN_NOT_CHECKED;
    MI_CpuClear8(&data_ov062_021cf5cc->result, sizeof(DWCAuthResult));
    data_ov062_021cf5cc->result.returncode = AUTH_RETURNCODE_ERROR;
    data_ov062_021cf5cc->param = *param;
    data_ov062_021cf5cc->param.ingamesn[DWCAUTH_INGAMESN_LEN - 1] = 0;
    data_ov062_021cf5cc->param.gsbrcd[DWCAUTH_GSBRCDBYTES - 1] = '\0';
    data_ov062_021cf5cc->error = func_ov062_02165e24(TRUE);

    if (data_ov062_021cf5cc->error != DWCAUTH_E_NOERR) {
        return data_ov062_021cf5cc->error;
    }

    data_ov062_021cf5c8 = FALSE;
    func_ov062_02165b80();

    return DWCAUTH_E_NOERR;
}

static void func_ov062_02165b80(void) {
    OS_InitMutex(&data_ov062_021cf5cc->mutex);
    data_ov062_021cf5cc->abort = FALSE;

    if ((OS_GetThreadId(&data_ov062_021cf5cc->thread) != 0) && !OS_IsThreadTerminated(&data_ov062_021cf5cc->thread)) {
        return;
    }

    OS_CreateThread(&data_ov062_021cf5cc->thread, func_ov062_02165f34, &data_ov062_021cf5cc, data_ov062_021cf5cc->stack + AUTH_STACK_SIZE, AUTH_STACK_SIZE, AUTH_THREAD_PRIO);
    OS_WakeupThreadDirect(&data_ov062_021cf5cc->thread);
}

void DWC_Auth_Abort(void) {
    if (data_ov062_021cf5cc == NULL) {
        return;
    }

    OS_LockMutex(&data_ov062_021cf5cc->mutex);
    data_ov062_021cf5cc->abort = TRUE;
    OS_UnlockMutex(&data_ov062_021cf5cc->mutex);

    if (data_ov062_021cf5cc->http != NULL) {
        DWC_Http_Abort(data_ov062_021cf5cc->http);
    }

    if (OS_GetThreadId(&data_ov062_021cf5cc->thread) != 0) {
        OS_JoinThread(&data_ov062_021cf5cc->thread);
    }
}

void DWC_Auth_Destroy(void) {
    DWCAuthFree authFree;

    if (data_ov062_021cf5cc == NULL) {
        return;
    }

    authFree = data_ov062_021cf5cc->param.free;

    if (data_ov062_021cf5cc->http != NULL) {
        DWC_Http_Destroy(data_ov062_021cf5cc->http);
    }

    authFree((unsigned long)"FREE DWCauth", data_ov062_021cf5cc, 0);
    data_ov062_021cf5cc = NULL;
}

void DWC_Auth_Join(void) {
    if (OS_GetThreadId(&data_ov062_021cf5cc->thread) != 0) {
        OS_JoinThread(&data_ov062_021cf5cc->thread);
    }
}

DWCAuthError DWC_Auth_GetError(void) {
    DWCAuthError error;

    if (data_ov062_021cf5cc == NULL) {
        return DWCAUTH_E_NOTINITIALIZED;
    }

    OS_LockMutex(&data_ov062_021cf5cc->mutex);
    error = data_ov062_021cf5cc->error;
    OS_UnlockMutex(&data_ov062_021cf5cc->mutex);

    return error;
}

void DWC_Auth_GetResult(DWCAuthResult *result) {
    if (data_ov062_021cf5cc == NULL) {
        MI_CpuClear8(result, sizeof(DWCAuthResult));
    }

    MI_CpuCopy8(&data_ov062_021cf5cc->result, result, sizeof(DWCAuthResult));

    if ((result->returncode < AUTH_RETURNCODE_BASE) || (result->returncode >= AUTH_RETURNCODE_MAX)) {
        result->returncode = 20998;
    }

    if (result->returncode >= AUTH_RETURNCODE_ERROR) {
        result->returncode = -result->returncode;
    }
}

static DWCAuthError func_ov062_02165e24(BOOL init) {
    if (strcmp(data_ov062_021c9e94.url, "https://nas.nintendowifi.net/ac") != 0) {
        data_ov062_021c9e94.ignoreca = TRUE;
    }

    data_ov062_021c9e94.alloc = data_ov062_021cf5cc->param.alloc;
    data_ov062_021c9e94.free = data_ov062_021cf5cc->param.free;

    if (DWC_Http_Create(data_ov062_021cf5cc->http, &data_ov062_021c9e94) != DWCHTTP_E_NOERR) {
        return DWCAUTH_E_HTTPINITERR;
    }

    if (init == TRUE) {
        DWCi_BM_GetWiFiInfo(&data_ov062_021cf5d0);
    }

    data_ov062_021cf5cc->error = func_ov062_02166688(data_ov062_021cf5cc->http, data_ov062_021cf5cc->param.gsbrcd, data_ov062_021cf5cc->param.ingamesn);

    if (data_ov062_021cf5cc->error != DWCAUTH_E_NOERR) {
        return DWCAUTH_E_HTTPINITERR;
    }

    if (DWC_Http_FinishHeader(data_ov062_021cf5cc->http) != DWCHTTP_E_NOERR) {
        return DWCAUTH_E_HTTPINITERR;
    }

    DWC_Http_StartThread(data_ov062_021cf5cc->http, OS_GetThreadPriority(OS_GetCurrentThread()) - 1);

    return DWCAUTH_E_NOERR;
}

static void func_ov062_02165f34(void *arg) {
#pragma unused(arg)
    int retry = 0;
    BOOL init;
    OSTick start;
    DWCAuthError error;

    while (TRUE) {
        if (OS_GetThreadId(&data_ov062_021cf5cc->http->thread) != 0) {
            OS_JoinThread(&data_ov062_021cf5cc->http->thread);
        }

        if (data_ov062_021cf5cc->http->error != DWCHTTP_E_FINISH) {
            data_ov062_021cf5cc->result.returncode = AUTH_RETURNCODE_ERROR;

            if (data_ov062_021cf5cc->http->error == DWCHTTP_E_ABORT) {
                func_ov062_0216682c(DWCAUTH_E_ABORT);
                return;
            }

            if (retry > AUTH_MAX_RETRY) {
                if (data_ov062_021cf5cc->http->error == DWCHTTP_E_DNSERR) {
                    func_ov062_0216682c(DWCAUTH_E_DNSERR);
                    return;
                }

                if (data_ov062_021cf5cc->http->error == DWCHTTP_E_CONERR) {
                    func_ov062_0216682c(DWCAUTH_E_HTTPCONERR);
                    return;
                }

                func_ov062_0216682c(DWCAUTH_E_HTTPERR);
                return;
            }

            retry++;
            init = TRUE;
        }
        else {
            error = func_ov062_021661e8();

            switch (error) {
            case DWCAUTH_E_FINISH:
                func_ov062_0216682c(DWCAUTH_E_FINISH);
                return;
            case DWCAUTH_E_NASALREADYEXIST:
                if (retry > AUTH_MAX_RETRY) {
                    func_ov062_0216682c(DWCAUTH_E_NASALREADYEXIST);
                    return;
                }

                retry++;
                init = FALSE;
                break;
            case DWCAUTH_E_NASACCTEXPIRE:
                func_ov062_0216682c(error);
                return;
            default:
                if (retry >= AUTH_MAX_RETRY) {
                    func_ov062_0216682c(error);
                    return;
                }

                retry++;
                init = TRUE;
                break;
            }
        }

        start = OS_GetTick();

        while (OS_TicksToMilliSeconds(OS_GetTick() - start) < AUTH_RETRY_WAIT) {
            OS_LockMutex(&data_ov062_021cf5cc->mutex);

            if (data_ov062_021cf5cc->abort == TRUE) {
                data_ov062_021cf5cc->result.returncode = AUTH_RETURNCODE_ERROR;
                OS_UnlockMutex(&data_ov062_021cf5cc->mutex);
                func_ov062_0216682c(DWCAUTH_E_ABORT);
                return;
            }

            OS_UnlockMutex(&data_ov062_021cf5cc->mutex);
            OS_Sleep(AUTH_RETRY_WAIT);
        }

        DWC_Http_Destroy(data_ov062_021cf5cc->http);
        OS_LockMutex(&data_ov062_021cf5cc->mutex);
        data_ov062_021cf5cc->error = func_ov062_02165e24(init);

        if (data_ov062_021cf5cc->error != DWCAUTH_E_NOERR) {
            data_ov062_021cf5cc->result.returncode = AUTH_RETURNCODE_ERROR;
            OS_UnlockMutex(&data_ov062_021cf5cc->mutex);
            return;
        }

        OS_UnlockMutex(&data_ov062_021cf5cc->mutex);
    }
}

static DWCAuthError func_ov062_021661e8(void) {
    DWCAuthAlloc authAlloc = data_ov062_021cf5cc->param.alloc;
    DWCAuthFree authFree = data_ov062_021cf5cc->param.free;
    void *work;

    if (DWC_Http_ParseResult(data_ov062_021cf5cc->http, FALSE) != TRUE) {
        data_ov062_021cf5cc->result.returncode = AUTH_RETURNCODE_ERROR;
        return DWCAUTH_E_NASPARSEERR;
    }

    if (func_ov062_021663c0() != DWCAUTH_E_NOERR) {
        return DWCAUTH_E_NASPARSEERR;
    }

    if (data_ov062_021cf5cc->result.returncode < AUTH_RETURNCODE_ERROR) {
        if (data_ov062_021cf5cc->result.returncode == 20002) {
            work = authAlloc((unsigned long)"ALLOC bmwork", 0x700 + 31);

            if (work == NULL) {
                data_ov062_021cf5cc->result.returncode = AUTH_RETURNCODE_ERROR;
                return DWCAUTH_E_MEMERR;
            }

            if (DWCi_AUTH_UpDateWiFiID(&data_ov062_021cf5d0, (void *)MATH_ROUNDUP((u32)work, 32)) != TRUE) {
                authFree((unsigned long)"FREE bmwork", work, 0);
                data_ov062_021cf5cc->result.returncode = AUTH_RETURNCODE_ERROR;
                return DWCAUTH_E_BMERR;
            }

            authFree((unsigned long)"FREE bmwork", work, 0);
        }

        return DWCAUTH_E_FINISH;
    }

    switch (data_ov062_021cf5cc->result.returncode) {
    case 20104:
        DWCi_AUTH_RemakeWiFiID(&data_ov062_021cf5d0);
        data_ov062_021cf5cc->result.returncode = 20104;
        return DWCAUTH_E_NASALREADYEXIST;
    case 20108:
        work = authAlloc((unsigned long)"ALLOC bmwork", 0x700);

        if (work == NULL) {
            data_ov062_021cf5cc->result.returncode = 20108;
            return DWCAUTH_E_NASACCTEXPIRE;
        }

        DWCi_AUTH_MakeWiFiID((void *)MATH_ROUNDUP((u32)work, 32));
        authFree((unsigned long)"FREE bmwork", work, 0);
        data_ov062_021cf5cc->result.returncode = 20108;
        return DWCAUTH_E_NASACCTEXPIRE;
    }

    return DWCAUTH_E_NASERR;
}

static DWCAuthError func_ov062_021663c0(void) {
    char *end = NULL;
    int code;

    end = DWC_Http_GetResult(data_ov062_021cf5cc->http, "Date");

    if (end != NULL) {
        DWC_Auth_SetNasTimeDiff(end);
    }

    end = NULL;
    errno = 0;
    code = atoi(DWC_Http_GetResult(data_ov062_021cf5cc->http, "httpresult"));

    if (errno == ERANGE) {
        data_ov062_021cf5cc->result.returncode = 20101;
        return DWCAUTH_E_HTTPPARSEERR;
    }

    if (code != 200) {
        data_ov062_021cf5cc->result.returncode = code + 23000;
        return DWCAUTH_E_NASERR;
    }

    if (DWC_Http_GetBase64DecodedResult(data_ov062_021cf5cc->http, "returncd", data_ov062_021cf5cc->result.retcode, sizeof(data_ov062_021cf5cc->result.retcode)) <= 0) {
        data_ov062_021cf5cc->result.returncode = 20101;
        return DWCAUTH_E_NASPARSEERR;
    }

    code = strtol(data_ov062_021cf5cc->result.retcode, &end, 10);

    if (end != data_ov062_021cf5cc->result.retcode + strlen(data_ov062_021cf5cc->result.retcode)) {
        data_ov062_021cf5cc->result.returncode = 20101;
        return DWCAUTH_E_HTTPPARSEERR;
    }

    data_ov062_021cf5cc->result.returncode = code + AUTH_RETURNCODE_BASE;

    if (code < 100) {
        data_ov062_021cf5cc->result.token[0] = '\0';
        data_ov062_021cf5cc->result.locator[0] = '\0';
        data_ov062_021cf5cc->result.challenge[0] = '\0';
        data_ov062_021cf5cc->result.datetime[0] = '\0';
        data_ov062_021cf5cc->result.cookie[0] = '\0';

        DWC_Http_GetBase64DecodedResult(data_ov062_021cf5cc->http, "token", data_ov062_021cf5cc->result.token, sizeof(data_ov062_021cf5cc->result.token));
        DWC_Http_GetBase64DecodedResult(data_ov062_021cf5cc->http, "locator", data_ov062_021cf5cc->result.locator, sizeof(data_ov062_021cf5cc->result.locator));
        DWC_Http_GetBase64DecodedResult(data_ov062_021cf5cc->http, "challenge", data_ov062_021cf5cc->result.challenge, sizeof(data_ov062_021cf5cc->result.challenge));
        DWC_Http_GetBase64DecodedResult(data_ov062_021cf5cc->http, "datetime", data_ov062_021cf5cc->result.datetime, sizeof(data_ov062_021cf5cc->result.datetime));
        DWC_Http_GetRawResult(data_ov062_021cf5cc->http, "Set-Cookie", data_ov062_021cf5cc->result.cookie, sizeof(data_ov062_021cf5cc->result.cookie));
        data_ov062_021cf5cc->result.cookie[43] = '\0';

        if (code != 40) {
            DWCauthingamesncheckresult = DWC_AUTH_INGAMESN_VALID;
        }
        else {
            DWCauthingamesncheckresult = DWC_AUTH_INGAMESN_INVALID;
        }
    }

    return DWCAUTH_E_NOERR;
}

static DWCAuthError func_ov062_02166688(DWCHttp *http, const char *gsbrcd, const u16 *ingamesn) {
    DWCAuthCalInfo info;

    if (data_ov062_021cf5d0.attestedUserId == 0) {
        if (DWC_Http_Add_PostBase64Item(http, "action", "acctcreate", strlen("acctcreate")) != DWCHTTP_E_NOERR) {
            return DWCAUTH_E_CANTADDPOSTITEM;
        }
    }
    else {
        if (DWC_Http_Add_PostBase64Item(http, "action", "login", strlen("login")) != DWCHTTP_E_NOERR) {
            return DWCAUTH_E_CANTADDPOSTITEM;
        }

        if (DWC_Http_Add_PostBase64Item(http, "gsbrcd", gsbrcd, strlen(gsbrcd)) != DWCHTTP_E_NOERR) {
            return DWCAUTH_E_CANTADDPOSTITEM;
        }
    }

    if (!DWC_Auth_GetCalInfoFromWiFiInfo(&info, &data_ov062_021cf5d0)) {
        return DWCAUTH_E_CALERR;
    }

    if (!DWC_Auth_SetCalInfoToHttp(http, &info, data_ov062_021cf5ec)) {
        return DWCAUTH_E_CANTADDPOSTITEM;
    }

    if (data_ov062_021cf5c8 == TRUE) {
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

static void func_ov062_0216682c(DWCAuthError error) {
    OS_LockMutex(&data_ov062_021cf5cc->mutex);
    data_ov062_021cf5cc->error = error;
    OS_UnlockMutex(&data_ov062_021cf5cc->mutex);
}
