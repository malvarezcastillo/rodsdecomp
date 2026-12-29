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

static void func_ov062_02195d30(int state);
static void func_ov062_02195dac(int error);
static BOOL func_ov062_02195dcc(void);
static void func_ov062_02195e10(void *arg);
static BOOL func_ov062_02195e7c(void);
static void func_ov062_02195ee0(void *arg);
static BOOL func_ov062_02195f18(void);
static void func_ov062_02195f7c(void *arg);
static BOOL func_ov062_021960ec(void);
static void func_ov062_02196184(void *arg);
static BOOL func_ov062_021962b0(void);
static BOOL func_ov062_021962ec(void);
static BOOL func_ov062_0219631c(void);
static void func_ov062_0219634c(void *arg);
static BOOL func_ov062_021963a0(void);
static void func_ov062_021963c8(void *arg);
static BOOL func_ov062_021963ec(void);
static BOOL func_ov062_0219643c(void);
static void func_ov062_0219646c(void *arg);
static BOOL func_ov062_021964a0(void);
static void func_ov062_021964d8(void *arg);
static BOOL func_ov062_021964fc(void);
static void func_ov062_0219652c(void *arg);
static void func_ov062_02196560(void *arg);
static u16 func_ov062_0219669c(u16 channel);
static void func_ov062_02196738(void *arg);
static WMErrCode func_ov062_02196810(WMCallbackFunc callback, u16 channel);
static s16 func_ov062_021968a8(u16 mask);
static void func_ov062_02196a08(void *arg);
static BOOL func_ov062_02196a28(void);
static void func_ov062_02196a74(void *arg);

void func_ov062_02195cf4(UtilMoveWireless *work) {
    sWh = work;
    sWh->state = DWCi_MOV_WH_SYSSTATE_STOP;
    sWh->unk_13a8 = NULL;
    sWh->keyHandler = NULL;
    sWh->unk_13b0 = NULL;
}

static void func_ov062_02195d30(int state) {
    if (gUtilMoveReport) {
        gUtilMoveReport(LOG_CATEGORY, sMessages.from, sStateNames[sWh->state]);
    }
    sWh->state = state;
    if (gUtilMoveReport) {
        gUtilMoveReport(LOG_CATEGORY, sMessages.to, sStateNames[sWh->state]);
    }
}

static void func_ov062_02195dac(int error) {
    if (sWh->state == DWCi_MOV_WH_SYSSTATE_ERROR || sWh->state == WH_FATAL) {
        return;
    }
    sWh->error = error;
}

static BOOL func_ov062_02195dcc(void) {
    WMErrCode result;
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = WM_SetParentParameter(func_ov062_02195e10, &sWh->parent);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    func_ov062_02195dac(result);
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
    return FALSE;
}

static void func_ov062_02195e10(void *arg) {
    WMCallback *result = arg;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        func_ov062_02195dac(result->errcode);
        func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
        return;
    }
    if (sWh->keyHandler) {
        if (!func_ov062_02195e7c()) {
            func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
        }
    } else if (!func_ov062_02195f18()) {
        func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
    }
}

static BOOL func_ov062_02195e7c(void) {
    u16 mode;
    WMErrCode result;
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_BUSY);
    mode = sWh->keyHandler(sWh->key, &sWh->parent);
    result = WM_SetWEPKey(func_ov062_02195ee0, mode, sWh->key);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    func_ov062_02195dac(result);
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
    return FALSE;
}

static void func_ov062_02195ee0(void *arg) {
    WMCallback *result = arg;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        func_ov062_02195dac(result->errcode);
        func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
        return;
    }
    if (!func_ov062_02195f18()) {
        func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
    }
}

static BOOL func_ov062_02195f18(void) {
    WMErrCode result;
    if (sWh->state == DWCi_MOV_WH_SYSSTATE_CONNECTED || sWh->state == DWCi_MOV_WH_SYSSTATE_DATASHARING ||
        sWh->state == DWCi_MOV_WH_SYSSTATE_KEYSHARING) {
        return TRUE;
    }
    result = WM_StartParent(func_ov062_02195f7c);
    if (result != WM_ERRCODE_OPERATING) {
        func_ov062_02195dac(result);
        return FALSE;
    }
    sWh->aid = 0;
    sWh->connected = 1;
    return TRUE;
}

static void func_ov062_02195f7c(void *arg) {
    WMStartParentCallback *result = arg;
    u16 mask = 1 << result->aid;
    WMErrCode error;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        func_ov062_02195dac(result->errcode);
        func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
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
                    func_ov062_02195dac(error);
                    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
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
            if (!func_ov062_021960ec()) {
                func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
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

static BOOL func_ov062_021960ec(void) {
    WMErrCode result;
    if (sWh->state == DWCi_MOV_WH_SYSSTATE_CONNECTED || sWh->state == DWCi_MOV_WH_SYSSTATE_DATASHARING ||
        sWh->state == DWCi_MOV_WH_SYSSTATE_KEYSHARING) {
        return TRUE;
    }
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_CONNECTED);
    result = WM_StartMP(func_ov062_02196184, sWh->receive, sWh->receiveSize, sWh->send, sWh->sendSize, 1);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    func_ov062_02195dac(result);
    return FALSE;
}

static void func_ov062_02196184(void *arg) {
    WMStartMPCallback *result = arg;
    WMErrCode error;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        func_ov062_02195dac(result->errcode);
        func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
        return;
    }
    switch (result->state) {
        case WM_STATECODE_MP_START:
            if (sWh->mode == 2) {
                if (sWh->state == DWCi_MOV_WH_SYSSTATE_CONNECTED) {
                    if (!func_ov062_021962b0()) {
                        if (gUtilMoveReport) {
                            gUtilMoveReport(LOG_CATEGORY, sMessages.keyError);
                        }
                        func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
                    }
                    return;
                }
                if (sWh->state == DWCi_MOV_WH_SYSSTATE_KEYSHARING) {
                    return;
                }
            } else if (sWh->mode == 4) {
                error = WM_StartDataSharing(&sWh->sharing, SHARING_PORT, 7, CHILD_BYTES, TRUE);
                if (error != WM_ERRCODE_SUCCESS) {
                    func_ov062_02195dac(error);
                    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
                    return;
                }
                func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_DATASHARING);
                return;
            }
            func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_CONNECTED);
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

static BOOL func_ov062_021962b0(void) {
    WMErrCode result;
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_KEYSHARING);
    result = WM_StartKeySharing(&sWh->keys, SHARING_PORT);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    func_ov062_02195dac(result);
    return FALSE;
}

static BOOL func_ov062_021962ec(void) {
    WMErrCode result;
    result = WM_EndKeySharing(&sWh->keys);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    func_ov062_02195dac(result);
    return FALSE;
}

static BOOL func_ov062_0219631c(void) {
    WMErrCode result;
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = WM_EndMP(func_ov062_0219634c);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    func_ov062_02195dac(result);
    return FALSE;
}

static void func_ov062_0219634c(void *arg) {
    WMCallback *result = arg;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        func_ov062_02195dac(result->errcode);
        func_ov062_02196d20();
        return;
    }
    if (!func_ov062_021963a0()) {
        if (gUtilMoveReport) {
            gUtilMoveReport(LOG_CATEGORY, sMessages.parentError);
        }
        func_ov062_02196d20();
    }
}

static BOOL func_ov062_021963a0(void) {
    WMErrCode result;
    result = WM_EndParent(func_ov062_021963c8);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    func_ov062_02195dac(result);
    return FALSE;
}

static void func_ov062_021963c8(void *arg) {
    WMCallback *result = arg;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        func_ov062_02195dac(result->errcode);
        return;
    }
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_IDLE);
}

static BOOL func_ov062_021963ec(void) {
    WMErrCode result;
    if (sWh->state != DWCi_MOV_WH_SYSSTATE_KEYSHARING) {
        return FALSE;
    }
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = WM_EndKeySharing(&sWh->keys);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    func_ov062_02195dac(result);
    return FALSE;
}

static BOOL func_ov062_0219643c(void) {
    WMErrCode result;
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = WM_EndMP(func_ov062_0219646c);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    func_ov062_02195dac(result);
    return FALSE;
}

static void func_ov062_0219646c(void *arg) {
    WMCallback *result = arg;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        func_ov062_02195dac(result->errcode);
        func_ov062_02196d3c();
        return;
    }
    if (!func_ov062_021964a0()) {
        func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
    }
}

static BOOL func_ov062_021964a0(void) {
    WMErrCode result;
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = WM_Disconnect(func_ov062_021964d8, 0);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    func_ov062_02195dac(result);
    func_ov062_02196d20();
    return FALSE;
}

static void func_ov062_021964d8(void *arg) {
    WMCallback *result = arg;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        func_ov062_02195dac(result->errcode);
        return;
    }
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_IDLE);
}

static BOOL func_ov062_021964fc(void) {
    WMErrCode result;
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = WM_Reset(func_ov062_0219652c);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    func_ov062_02195dac(result);
    return FALSE;
}

static void func_ov062_0219652c(void *arg) {
    WMCallback *result = arg;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
        func_ov062_02195dac(result->errcode);
        return;
    }
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_IDLE);
}

static void func_ov062_02196560(void *arg) {
    WMCallback *result = arg;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        func_ov062_02195d30(WH_FATAL);
        return;
    }
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_STOP);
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

void func_ov062_02196588(u32 ggid) {
    sWh->parent.ggid = ggid;
}

u16 func_ov062_0219659c(void) {
    return sWh->connected;
}

int func_ov062_021965b0(void) {
    return sWh->state;
}

BOOL func_ov062_021965c4(void) {
    u16 mac[3], result;
    OS_GetMacAddress((u8 *)mac);
    sWh->random = OS_GetVBlankCount() + mac[0] + mac[1] + mac[2];
    sWh->random = sWh->random * 69069 + 12345;
    sWh->channel = 0;
    sWh->minBusy = 101;
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = func_ov062_0219669c(1);
    if (result == MEASURE_DONE) {
        func_ov062_02195dac(MEASURE_DONE);
        func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
        return FALSE;
    }
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    func_ov062_02195dac(result);
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
    return FALSE;
}

static u16 func_ov062_0219669c(u16 channel) {
    u16 allowed = WM_GetAllowedChannel();
    if (allowed == 0x8000) {
        func_ov062_02195dac(WM_ERRCODE_ILLEGAL_STATE);
        func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    if (allowed == 0) {
        func_ov062_02195dac(22);
        func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
        return MEASURE_DONE;
    }
    while (!(allowed & (1 << (channel - 1)))) {
        channel++;
        if (channel > 16) {
            return MEASURE_DONE;
        }
    }
    return func_ov062_02196810(func_ov062_02196738, channel);
}

static void func_ov062_02196738(void *arg) {
    WMMeasureChannelCallback *result = arg;
    u16 channel, ratio, next;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        func_ov062_02195dac(result->errcode);
        func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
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
    next = func_ov062_0219669c(channel + 1);
    if (next == MEASURE_DONE) {
        func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_MEASURECHANNEL);
        return;
    }
    if (next != WM_ERRCODE_OPERATING) {
        func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
    }
}

static WMErrCode func_ov062_02196810(WMCallbackFunc callback, u16 channel) {
    return WM_MeasureChannel(callback, 3, 17, channel, 30);
}

u16 func_ov062_02196830(void) {
    if (sWh->state != DWCi_MOV_WH_SYSSTATE_MEASURECHANNEL) {
        OS_Terminate();
    }
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_IDLE);
    sWh->channel = func_ov062_021968a8(sWh->candidates);
    if (gUtilMoveReport) {
        gUtilMoveReport(LOG_CATEGORY, sMessages.channel, sWh->channel);
    }
    return sWh->channel;
}

static s16 func_ov062_021968a8(u16 mask) {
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

// Preserve the two conditional moves in the order used by the utility.
#pragma push
#pragma opt_rebuildconditionals off

BOOL func_ov062_02196990(void) {
    sWh->receiveSize = 0;
    sWh->sendSize = 0;
    sWh->unk_48 = 0;
    sWh->aid = 0;
    sWh->connected = 1;
    sWh->error = 0;
    sWh->parent.userGameInfo = NULL;
    sWh->parent.userGameInfoLength = 0;
    sWh->accept = NULL;
    if (!func_ov062_02196a28()) {
        return FALSE;
    }
    return TRUE;
}

#pragma pop

static void func_ov062_02196a08(void *arg) {
    WMIndCallback *result = arg;
    if (result->errcode == WM_ERRCODE_FIFO_ERROR) {
        func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
        OS_Terminate();
    }
}

static BOOL func_ov062_02196a28(void) {
    WMErrCode result;
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = WM_Initialize(sWh->system, func_ov062_02196a74, 2);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    func_ov062_02195dac(result);
    func_ov062_02195d30(WH_FATAL);
    return FALSE;
}

static void func_ov062_02196a74(void *arg) {
    WMCallback *result = arg;
    WMErrCode error;
    if (result->errcode != WM_ERRCODE_SUCCESS) {
        func_ov062_02195dac(result->errcode);
        func_ov062_02195d30(WH_FATAL);
        return;
    }
    error = WM_SetIndCallback(func_ov062_02196a08);
    if (error != WM_ERRCODE_SUCCESS) {
        func_ov062_02195dac(error);
        func_ov062_02195d30(WH_FATAL);
        return;
    }
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_IDLE);
}

// This check uses the SDK assertion idiom even in the final build. Keep its result after OS_Terminate.
#pragma push
#pragma opt_dead_assignments off
#pragma opt_propagation off

BOOL func_ov062_02196ac4(int mode, u16 tgid, u16 channel) {
    (void)((sWh->state == DWCi_MOV_WH_SYSSTATE_IDLE) || (OS_Terminate(), 0));
    SetParentBufferSizes();
    sWh->mode = mode;
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_BUSY);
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
            return func_ov062_02195dcc();
        default:
            if (gUtilMoveReport) {
                gUtilMoveReport(LOG_CATEGORY, sMessages.invalidMode, mode);
            }
            return FALSE;
    }
}

#pragma pop

void func_ov062_02196c3c(UtilMoveAccept accept) {
    sWh->accept = accept;
}

u16 *func_ov062_02196c50(u16 aid) {
    return WM_GetSharedDataAddress(&sWh->sharing, &sWh->data, aid);
}

BOOL func_ov062_02196c78(const u16 *data) {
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
        func_ov062_02195dac(result);
        return FALSE;
    }
    if (result == WM_ERRCODE_SUCCESS) {
        return TRUE;
    }
    func_ov062_02195dac(result);
    return FALSE;
}

void func_ov062_02196d20(void) {
    if (!func_ov062_021964fc()) {
        func_ov062_02195d30(WH_FATAL);
    }
}

void func_ov062_02196d3c(void) {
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
        func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_BUSY);
        func_ov062_02196d20();
        return;
    }
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_BUSY);
    switch (sWh->mode) {
        case 3:
            if (!func_ov062_021963ec()) {
                func_ov062_02196d20();
            }
            break;
        case 1:
        case 5:
            if (!func_ov062_0219643c()) {
                func_ov062_02196d20();
            }
            break;
        case 2:
            if (!func_ov062_021962ec()) {
                func_ov062_02196d20();
            }
            break;
        case 0:
        case 4:
            if (!func_ov062_0219631c()) {
                func_ov062_02196d20();
            }
            break;
    }
}

BOOL func_ov062_02196e44(void) {
    WMErrCode result;
    if (sWh->state != DWCi_MOV_WH_SYSSTATE_IDLE) {
        OS_Terminate();
    }
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_BUSY);
    result = WM_End(func_ov062_02196560);
    if (result == WM_ERRCODE_OPERATING) {
        return TRUE;
    }
    func_ov062_02195d30(DWCi_MOV_WH_SYSSTATE_ERROR);
    return FALSE;
}
