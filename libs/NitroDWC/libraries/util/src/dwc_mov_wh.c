#include <util_private.h>

#define WH_FATAL 10
#define MEASURE_DONE 24
#define PARENT_BYTES 208
#define CHILD_BYTES 68
#define MAX_CHILDREN 2
#define SHARING_PORT 13
#define LOG_CATEGORY 0x08000000

void (*gUtilMoveReport)(u32 category, const char *format, ...);
static UtilMoveWireless *sWh;

static char sIdle[] = "DWCi_MOV_WH_SYSSTATE_IDLE";
static char sBusy[] = "DWCi_MOV_WH_SYSSTATE_BUSY";
static char sStop[] = "DWCi_MOV_WH_SYSSTATE_STOP";
static const char *sStateNames[] = {sStop,
                                    sIdle,
                                    "DWCi_MOV_WH_SYSSTATE_SCANNING",
                                    sBusy,
                                    "DWCi_MOV_WH_SYSSTATE_CONNECTED",
                                    "DWCi_MOV_WH_SYSSTATE_DATASHARING",
                                    "DWCi_MOV_WH_SYSSTATE_KEYSHARING",
                                    "DWCi_MOV_WH_SYSSTATE_MEASURECHANNEL",
                                    "DWCi_MOV_WH_SYSSTATE_CONNECT_FAIL",
                                    "DWCi_MOV_WH_SYSSTATE_ERROR"};

// The diagnostic strings are word aligned. Buffer-size messages precede the channel messages in this version.
static struct {
    char from[8];
    char to[4];
    char connected[44];
    char disconnected[44];
    char unknown[32];
    char keyError[48];
    char parentError[40];
    char receiveSize[24];
    char sendSize[24];
    char busy[24];
    char channel[24];
    char invalidMode[28];
    char noChild[48];
    char noData[52];
    char idle[36];
    char finalize[36];
} sMessages = {"%s -> ",
               "%s\n",
               "StartParent - new child (aid %x) connected\n",
               "StartParent - child (aid %x) disconnected\n",
               "unknown indicate, state = %d\n",
               "DWCi_MOV_WH_StateInStartParentKeyShare failed\n",
               "DWCi_MOV_WH_StateInEndParent failed\n",
               "recv buffer size = %d\n",
               "send buffer size = %d\n",
               "channel %d bratio = %x\n",
               "decided channel = %d\n",
               "unknown connect mode %d\n",
               "DWCi_MOV_WH_StepDataSharing - Warning No Child\n",
               "DWCi_MOV_WH_StepDataSharing - Warning No DataSet\n",
               "already DWCi_MOV_WH_SYSSTATE_IDLE\n",
               "DWCi_MOV_WH_Finalize, state = %d\n"};

static void DWCi_MOV_WH_ChangeSysState(int state);
static void DWCi_MOV_WH_SetError(int error);
static BOOL DWCi_MOV_WH_StateInSetParentParam(void);
static void DWCi_MOV_WH_StateOutSetParentParam(void *arg);
static BOOL DWCi_MOV_WH_StateInSetParentWepKey(void);
static void DWCi_MOV_WH_StateOutSetParentWepKey(void *arg);
static BOOL DWCi_MOV_WH_StateInStartParent(void);
static void DWCi_MOV_WH_StateOutStartParent(void *arg);
static BOOL DWCi_MOV_WH_StateInStartParentMP(void);
static void DWCi_MOV_WH_StateOutStartParentMP(void *arg);
static BOOL DWCi_MOV_WH_StateInStartParentKeyShare(void);
static BOOL DWCi_MOV_WH_StateInEndParentKeyShare(void);
static BOOL DWCi_MOV_WH_StateInEndParentMP(void);
static void DWCi_MOV_WH_StateOutEndParentMP(void *arg);
static BOOL DWCi_MOV_WH_StateInEndParent(void);
static void DWCi_MOV_WH_StateOutEndParent(void *arg);
static BOOL DWCi_MOV_WH_StateInEndChildKeyShare(void);
static BOOL DWCi_MOV_WH_StateInEndChildMP(void);
static void DWCi_MOV_WH_StateOutEndChildMP(void *arg);
static BOOL DWCi_MOV_WH_StateInEndChild(void);
static void DWCi_MOV_WH_StateOutEndChild(void *arg);
static BOOL DWCi_MOV_WH_StateInReset(void);
static void DWCi_MOV_WH_StateOutReset(void *arg);
static void DWCi_MOV_WH_StateOutEnd(void *arg);
static u16 DWCi_MOV_WH_StateInMeasureChannel(u16 channel);
static void DWCi_MOV_WH_StateOutMeasureChannel(void *arg);
static WMErrCode DWCi_MOV_WH_MeasureChannel(WMCallbackFunc callback, u16 channel);
static s16 DWCi_MOV_WH_SelectChannel(u16 mask);
static void DWCi_MOV_WH_IndicateCallback(void *arg);
static BOOL DWCi_MOV_WH_StateInInitialize(void);
static void DWCi_MOV_WH_StateOutInitialize(void *arg);

void DWCi_MOV_WH_SetWork(UtilMoveWireless *work) {
    sWh = work;
    sWh->state = DWCi_MOV_WH_SYSSTATE_STOP;
    sWh->unk_13a8 = NULL;
    sWh->keyHandler = NULL;
    sWh->unk_13b0 = NULL;
}

static void DWCi_MOV_WH_ChangeSysState(int state) {
    if (gUtilMoveReport) {
        gUtilMoveReport(LOG_CATEGORY, sMessages.from, sStateNames[sWh->state]);
    }
    sWh->state = state;
    if (gUtilMoveReport) {
        gUtilMoveReport(LOG_CATEGORY, sMessages.to, sStateNames[sWh->state]);
    }
}

static void DWCi_MOV_WH_SetError(int error) {
    if (sWh->state == DWCi_MOV_WH_SYSSTATE_ERROR || sWh->state == WH_FATAL) {
        return;
    }
    sWh->error = error;
}

static BOOL DWCi_MOV_WH_StateInSetParentParam(void) {
    WMErrCode result;
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = WM_SetParentParameter(DWCi_MOV_WH_StateOutSetParentParam, &sWh->parent);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    DWCi_MOV_WH_SetError(result);
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
    return FALSE;
}

static void DWCi_MOV_WH_StateOutSetParentParam(void *arg) {
    WMCallback *result = arg;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError(result->errcode);
        DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
        return;
    }
    if (sWh->keyHandler) {
        if (!DWCi_MOV_WH_StateInSetParentWepKey()) {
            DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
        }
    } else if (!DWCi_MOV_WH_StateInStartParent()) {
        DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
    }
}

static BOOL DWCi_MOV_WH_StateInSetParentWepKey(void) {
    u16 mode;
    WMErrCode result;
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_BUSY);
    mode = sWh->keyHandler(sWh->key, &sWh->parent);
    result = WM_SetWEPKey(DWCi_MOV_WH_StateOutSetParentWepKey, mode, sWh->key);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    DWCi_MOV_WH_SetError(result);
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
    return FALSE;
}

static void DWCi_MOV_WH_StateOutSetParentWepKey(void *arg) {
    WMCallback *result = arg;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError(result->errcode);
        DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
        return;
    }
    if (!DWCi_MOV_WH_StateInStartParent()) {
        DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
    }
}

static BOOL DWCi_MOV_WH_StateInStartParent(void) {
    WMErrCode result;
    if (sWh->state == DWCi_MOV_WH_SYSSTATE_CONNECTED || sWh->state == DWCi_MOV_WH_SYSSTATE_DATASHARING ||
        sWh->state == DWCi_MOV_WH_SYSSTATE_KEYSHARING) {
        return TRUE;
    }
    result = WM_StartParent(DWCi_MOV_WH_StateOutStartParent);
    if (result != WM_ERRCODE_OPERATING) {
        DWCi_MOV_WH_SetError(result);
        return FALSE;
    }
    sWh->aid = 0;
    sWh->connected = 1;
    return TRUE;
}

static void DWCi_MOV_WH_StateOutStartParent(void *arg) {
    WMStartParentCallback *result = arg;
    u16 mask = 1 << result->aid;
    WMErrCode error;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError(result->errcode);
        DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
        return;
    }
    switch (result->state) {
        case WM_STATECODE_CONNECTED:
            if (gUtilMoveReport) {
                gUtilMoveReport(LOG_CATEGORY, sMessages.connected, result->aid);
            }
            if (sWh->accept && !sWh->accept(result)) {
                error = WM_Disconnect(NULL, result->aid);
                if (error != WM_ERRCODE_OPERATING) {
                    DWCi_MOV_WH_SetError(error);
                    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
                }
                return;
            }
            sWh->connected |= mask;
            break;
        case WM_STATECODE_DISCONNECTED:
            if (gUtilMoveReport) {
                gUtilMoveReport(LOG_CATEGORY, sMessages.disconnected, result->aid);
            }
            sWh->connected &= ~mask;
            break;
        case WM_STATECODE_PARENT_START:
            if (!DWCi_MOV_WH_StateInStartParentMP()) {
                DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
            }
            break;
        case WM_STATECODE_BEACON_SENT:
            break;
        default:
            if (gUtilMoveReport) {
                gUtilMoveReport(LOG_CATEGORY, sMessages.unknown, result->state);
            }
            break;
    }
}

static BOOL DWCi_MOV_WH_StateInStartParentMP(void) {
    WMErrCode result;
    if (sWh->state == DWCi_MOV_WH_SYSSTATE_CONNECTED || sWh->state == DWCi_MOV_WH_SYSSTATE_DATASHARING ||
        sWh->state == DWCi_MOV_WH_SYSSTATE_KEYSHARING) {
        return TRUE;
    }
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_CONNECTED);
    result = WM_StartMP(DWCi_MOV_WH_StateOutStartParentMP, sWh->receive, sWh->receiveSize, sWh->send, sWh->sendSize, 1);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    DWCi_MOV_WH_SetError(result);
    return FALSE;
}

static void DWCi_MOV_WH_StateOutStartParentMP(void *arg) {
    WMStartMPCallback *result = arg;
    WMErrCode error;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError(result->errcode);
        DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
        return;
    }
    switch (result->state) {
        case WM_STATECODE_MP_START:
            if (sWh->mode == 2) {
                if (sWh->state == DWCi_MOV_WH_SYSSTATE_CONNECTED) {
                    if (!DWCi_MOV_WH_StateInStartParentKeyShare()) {
                        if (gUtilMoveReport) {
                            gUtilMoveReport(LOG_CATEGORY, sMessages.keyError);
                        }
                        DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
                    }
                    return;
                }
                if (sWh->state == DWCi_MOV_WH_SYSSTATE_KEYSHARING) {
                    return;
                }
            } else if (sWh->mode == 4) {
                error = WM_StartDataSharing(&sWh->sharing, SHARING_PORT, 7, CHILD_BYTES, TRUE);
                if (error != WM_ERRCODE_SUCCESS) {
                    DWCi_MOV_WH_SetError(error);
                    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
                    return;
                }
                DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_DATASHARING);
                return;
            }
            DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_CONNECTED);
            break;
        case WM_STATECODE_MPEND_IND:
            break;
        case WM_STATECODE_MP_IND:
        case WM_STATECODE_MPACK_IND:
        default:
            if (gUtilMoveReport) {
                gUtilMoveReport(LOG_CATEGORY, sMessages.unknown, result->state);
            }
            break;
    }
}

static BOOL DWCi_MOV_WH_StateInStartParentKeyShare(void) {
    WMErrCode result;
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_KEYSHARING);
    result = WM_StartKeySharing(&sWh->keys, SHARING_PORT);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    DWCi_MOV_WH_SetError(result);
    return FALSE;
}

static BOOL DWCi_MOV_WH_StateInEndParentKeyShare(void) {
    WMErrCode result;
    result = WM_EndKeySharing(&sWh->keys);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    DWCi_MOV_WH_SetError(result);
    return FALSE;
}

static BOOL DWCi_MOV_WH_StateInEndParentMP(void) {
    WMErrCode result;
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = WM_EndMP(DWCi_MOV_WH_StateOutEndParentMP);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    DWCi_MOV_WH_SetError(result);
    return FALSE;
}

static void DWCi_MOV_WH_StateOutEndParentMP(void *arg) {
    WMCallback *result = arg;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError(result->errcode);
        DWCi_MOV_WH_Reset();
        return;
    }
    if (!DWCi_MOV_WH_StateInEndParent()) {
        if (gUtilMoveReport) {
            gUtilMoveReport(LOG_CATEGORY, sMessages.parentError);
        }
        DWCi_MOV_WH_Reset();
    }
}

static BOOL DWCi_MOV_WH_StateInEndParent(void) {
    WMErrCode result;
    result = WM_EndParent(DWCi_MOV_WH_StateOutEndParent);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    DWCi_MOV_WH_SetError(result);
    return FALSE;
}

static void DWCi_MOV_WH_StateOutEndParent(void *arg) {
    WMCallback *result = arg;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError(result->errcode);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_IDLE);
}

static BOOL DWCi_MOV_WH_StateInEndChildKeyShare(void) {
    WMErrCode result;
    if (sWh->state != DWCi_MOV_WH_SYSSTATE_KEYSHARING) {
        return FALSE;
    }
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = WM_EndKeySharing(&sWh->keys);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    DWCi_MOV_WH_SetError(result);
    return FALSE;
}

static BOOL DWCi_MOV_WH_StateInEndChildMP(void) {
    WMErrCode result;
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = WM_EndMP(DWCi_MOV_WH_StateOutEndChildMP);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    DWCi_MOV_WH_SetError(result);
    return FALSE;
}

static void DWCi_MOV_WH_StateOutEndChildMP(void *arg) {
    WMCallback *result = arg;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError(result->errcode);
        DWCi_MOV_WH_Finalize();
        return;
    }
    if (!DWCi_MOV_WH_StateInEndChild()) {
        DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
    }
}

static BOOL DWCi_MOV_WH_StateInEndChild(void) {
    WMErrCode result;
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = WM_Disconnect(DWCi_MOV_WH_StateOutEndChild, 0);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    DWCi_MOV_WH_SetError(result);
    DWCi_MOV_WH_Reset();
    return FALSE;
}

static void DWCi_MOV_WH_StateOutEndChild(void *arg) {
    WMCallback *result = arg;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError(result->errcode);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_IDLE);
}

static BOOL DWCi_MOV_WH_StateInReset(void) {
    WMErrCode result;
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = WM_Reset(DWCi_MOV_WH_StateOutReset);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    DWCi_MOV_WH_SetError(result);
    return FALSE;
}

static void DWCi_MOV_WH_StateOutReset(void *arg) {
    WMCallback *result = arg;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
        DWCi_MOV_WH_SetError(result->errcode);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_IDLE);
}

static void DWCi_MOV_WH_StateOutEnd(void *arg) {
    WMCallback *result = arg;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_ChangeSysState(WH_FATAL);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_STOP);
}

static inline void SetParentBufferSizes(void) {
    sWh->receiveSize = WM_SIZE_MP_PARENT_RECEIVE_BUFFER(CHILD_BYTES, MAX_CHILDREN, FALSE);
    sWh->sendSize = WM_SIZE_MP_PARENT_SEND_BUFFER(PARENT_BYTES, FALSE);
    if (gUtilMoveReport) {
        gUtilMoveReport(LOG_CATEGORY, sMessages.receiveSize, sWh->receiveSize);
    }
    if (gUtilMoveReport) {
        gUtilMoveReport(LOG_CATEGORY, sMessages.sendSize, sWh->sendSize);
    }
}

void DWCi_MOV_WH_SetGgid(u32 ggid) {
    sWh->parent.ggid = ggid;
}

u16 DWCi_MOV_WH_GetConnectedBitmap(void) {
    return sWh->connected;
}

int DWCi_MOV_WH_GetSysState(void) {
    return sWh->state;
}

BOOL DWCi_MOV_WH_StartMeasureChannel(void) {
    u16 mac[3], result;
    OS_GetMacAddress((u8 *)mac);
    sWh->random = OS_GetVBlankCount() + mac[0] + mac[1] + mac[2];
    sWh->random = sWh->random * 69069 + 12345;
    sWh->channel = 0;
    sWh->minBusy = 101;
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = DWCi_MOV_WH_StateInMeasureChannel(1);
    if (result == MEASURE_DONE) {
        DWCi_MOV_WH_SetError(MEASURE_DONE);
        DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
        return FALSE;
    }
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    DWCi_MOV_WH_SetError(result);
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
    return FALSE;
}

static u16 DWCi_MOV_WH_StateInMeasureChannel(u16 channel) {
    u16 allowed = WM_GetAllowedChannel();
    if (allowed == 0x8000) {
        DWCi_MOV_WH_SetError(WM_ERRCODE_ILLEGAL_STATE);
        DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    if (allowed == 0) {
        DWCi_MOV_WH_SetError(22);
        DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
        return MEASURE_DONE;
    }
    while (!(allowed & (1 << (channel - 1)))) {
        channel++;
        if (channel > 16) {
            return MEASURE_DONE;
        }
    }
    return DWCi_MOV_WH_MeasureChannel(DWCi_MOV_WH_StateOutMeasureChannel, channel);
}

static void DWCi_MOV_WH_StateOutMeasureChannel(void *arg) {
    WMMeasureChannelCallback *result = arg;
    u16 channel, ratio, next;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError(result->errcode);
        DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
        return;
    }
    if (gUtilMoveReport) {
        gUtilMoveReport(LOG_CATEGORY, sMessages.busy, result->channel, result->ccaBusyRatio);
    }
    ratio = result->ccaBusyRatio;
    channel = result->channel;
    if (sWh->minBusy > ratio) {
        sWh->minBusy = ratio;
        sWh->candidates = 1 << (channel - 1);
    } else if (sWh->minBusy == ratio) {
        sWh->candidates |= 1 << (channel - 1);
    }
    next = DWCi_MOV_WH_StateInMeasureChannel(channel + 1);
    if (next == MEASURE_DONE) {
        DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_MEASURECHANNEL);
        return;
    }
    if (next != WM_ERRCODE_OPERATING) {
        DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
    }
}

static WMErrCode DWCi_MOV_WH_MeasureChannel(WMCallbackFunc callback, u16 channel) {
    return WM_MeasureChannel(callback, 3, 17, channel, 30);
}

u16 DWCi_MOV_WH_GetMeasuredChannel(void) {
    if (sWh->state != DWCi_MOV_WH_SYSSTATE_MEASURECHANNEL) {
        OS_Terminate();
    }
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_IDLE);
    sWh->channel = DWCi_MOV_WH_SelectChannel(sWh->candidates);
    if (gUtilMoveReport) {
        gUtilMoveReport(LOG_CATEGORY, sMessages.channel, sWh->channel);
    }
    return sWh->channel;
}

static s16 DWCi_MOV_WH_SelectChannel(u16 mask) {
    s16 i, channel = 0;
    u16 count = 0, pick;
    for (i = 0; i < 16; i++) {
        if (mask & (1 << i)) {
            channel = i + 1;
            count++;
        }
    }
    if (count <= 1) {
        return channel;
    }
    sWh->random = sWh->random * 69069 + 12345;
    pick = (count * (sWh->random & 0xff)) >> 8;
    for (i = 0; i < 16; mask >>= 1, i++) {
        if (mask & 1) {
            if (!pick) {
                return i + 1;
            }
            pick--;
        }
    }
    return 0;
}

int DWCi_MOV_WH_Init(void) {
    sWh->receiveSize = 0;
    sWh->sendSize = 0;
    sWh->unk_48 = 0;
    sWh->aid = 0;
    sWh->connected = 1;
    sWh->error = 0;
    sWh->parent.userGameInfo = NULL;
    sWh->parent.userGameInfoLength = 0;
    sWh->accept = NULL;
    return !DWCi_MOV_WH_StateInInitialize() ? DWCi_MOV_WH_SYSSTATE_STOP : DWCi_MOV_WH_SYSSTATE_IDLE;
}

static void DWCi_MOV_WH_IndicateCallback(void *arg) {
    WMIndCallback *result = arg;
    if (result->errcode == WM_ERRCODE_FIFO_ERROR) {
        DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
        OS_Terminate();
    }
}

static BOOL DWCi_MOV_WH_StateInInitialize(void) {
    WMErrCode result;
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = WM_Initialize(sWh->system, DWCi_MOV_WH_StateOutInitialize, 2);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    DWCi_MOV_WH_SetError(result);
    DWCi_MOV_WH_ChangeSysState(WH_FATAL);
    return FALSE;
}

static void DWCi_MOV_WH_StateOutInitialize(void *arg) {
    WMCallback *result = arg;
    WMErrCode error;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError(result->errcode);
        DWCi_MOV_WH_ChangeSysState(WH_FATAL);
        return;
    }
    error = WM_SetIndCallback(DWCi_MOV_WH_IndicateCallback);
    if (error != WM_ERRCODE_SUCCESS) {
        DWCi_MOV_WH_SetError(error);
        DWCi_MOV_WH_ChangeSysState(WH_FATAL);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_IDLE);
}

// Fake match: the original keeps the result of this SDK assertion idiom after OS_Terminate.
#pragma push
#pragma opt_dead_assignments off
#pragma opt_propagation off

BOOL DWCi_MOV_WH_ConnectParent(int mode, u16 tgid, u16 channel) {
    (void)((sWh->state == DWCi_MOV_WH_SYSSTATE_IDLE) || (OS_Terminate(), 0));
    SetParentBufferSizes();
    sWh->mode = mode;
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_BUSY);
    sWh->parent.tgid = tgid;
    sWh->parent.channel = channel;
    sWh->parent.beaconPeriod = WM_GetDispersionBeaconPeriod();
    sWh->parent.parentMaxSize = PARENT_BYTES;
    sWh->parent.childMaxSize = CHILD_BYTES;
    sWh->parent.maxEntry = MAX_CHILDREN;
    sWh->parent.CS_Flag = FALSE;
    sWh->parent.multiBootFlag = FALSE;
    sWh->parent.entryFlag = TRUE;
    sWh->parent.KS_Flag = mode == 2;
    switch (mode) {
        case 0:
        case 2:
        case 4:
            return DWCi_MOV_WH_StateInSetParentParam();
        default:
            if (gUtilMoveReport) {
                gUtilMoveReport(LOG_CATEGORY, sMessages.invalidMode, mode);
            }
            return FALSE;
    }
}

#pragma pop

void DWCi_MOV_WH_SetAccept(UtilMoveAccept accept) {
    sWh->accept = accept;
}

u16 *DWCi_MOV_WH_GetSharedData(u16 aid) {
    return WM_GetSharedDataAddress(&sWh->sharing, &sWh->data, aid);
}

BOOL DWCi_MOV_WH_StepDataSharing(const u16 *data) {
    WMErrCode result = WM_StepDataSharing(&sWh->sharing, data, &sWh->data);
    if (result == WM_ERRCODE_NO_CHILD) {
        if (gUtilMoveReport) {
            gUtilMoveReport(LOG_CATEGORY, sMessages.noChild);
        }
        return FALSE;
    }
    if (result == WM_ERRCODE_NO_DATASET) {
        if (gUtilMoveReport) {
            gUtilMoveReport(LOG_CATEGORY, sMessages.noData);
        }
        DWCi_MOV_WH_SetError(result);
        return FALSE;
    }
    if (result == WM_ERRCODE_SUCCESS) {
        return TRUE;
    }
    DWCi_MOV_WH_SetError(result);
    return FALSE;
}

void DWCi_MOV_WH_Reset(void) {
    if (!DWCi_MOV_WH_StateInReset()) {
        DWCi_MOV_WH_ChangeSysState(WH_FATAL);
    }
}

void DWCi_MOV_WH_Finalize(void) {
    if (sWh->state == DWCi_MOV_WH_SYSSTATE_IDLE) {
        if (gUtilMoveReport) {
            gUtilMoveReport(LOG_CATEGORY, sMessages.idle);
        }
        return;
    }
    if (gUtilMoveReport) {
        gUtilMoveReport(LOG_CATEGORY, sMessages.finalize, sWh->state);
    }
    if (sWh->state != DWCi_MOV_WH_SYSSTATE_KEYSHARING && sWh->state != DWCi_MOV_WH_SYSSTATE_DATASHARING &&
        sWh->state != DWCi_MOV_WH_SYSSTATE_CONNECTED) {
        DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_BUSY);
        DWCi_MOV_WH_Reset();
        return;
    }
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_BUSY);
    switch (sWh->mode) {
        case 3:
            if (!DWCi_MOV_WH_StateInEndChildKeyShare()) {
                DWCi_MOV_WH_Reset();
            }
            break;
        case 1:
        case 5:
            if (!DWCi_MOV_WH_StateInEndChildMP()) {
                DWCi_MOV_WH_Reset();
            }
            break;
        case 2:
            if (!DWCi_MOV_WH_StateInEndParentKeyShare()) {
                DWCi_MOV_WH_Reset();
            }
            break;
        case 0:
        case 4:
            if (!DWCi_MOV_WH_StateInEndParentMP()) {
                DWCi_MOV_WH_Reset();
            }
            break;
    }
}

BOOL DWCi_MOV_WH_End(void) {
    WMErrCode result;
    if (sWh->state != DWCi_MOV_WH_SYSSTATE_IDLE) {
        OS_Terminate();
    }
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = WM_End(DWCi_MOV_WH_StateOutEnd);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    DWCi_MOV_WH_ChangeSysState(DWCi_MOV_WH_SYSSTATE_ERROR);
    return FALSE;
}
