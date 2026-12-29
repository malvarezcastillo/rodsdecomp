#include <nitro.h>
#include <ac/dwc_ac.h>
#include <ac/wds.h>
#include <base/dwc_memfunc.h>

#define WDS_PHASE_STARTUP 0
#define WDS_PHASE_STARTUP_WAIT 1
#define WDS_PHASE_SCAN 2
#define WDS_PHASE_SCAN_WAIT 3
#define WDS_PHASE_SCAN_END 4
#define WDS_PHASE_STOP 5
#define WDS_PHASE_STOP_WAIT 6
#define WDS_PHASE_SELECT 7
#define WDS_PHASE_END_WAIT 8
#define WDS_PHASE_COMPLETE 9
#define WDS_PHASE_ERROR_END 10
#define WDS_PHASE_ERROR 11

typedef struct NintendoSpotWork {
    DWCWDSData *nspotInfo;
    OSTick startTick;
    WDSBriefApInfo info[WDS_AP_MAX];
    int index;
    BOOL powerMode;
} NintendoSpotWork; // size: 0x794

static void *data_ov062_021cf5bc = NULL;
static NintendoSpotWork *data_ov062_021cf5b8 = NULL;
static int data_ov062_021cf5c0 = WDS_PHASE_STARTUP;

static BOOL func_ov062_02164d50(const u8 *str);
static void func_ov062_02164d84(void *arg);
static void func_ov062_02164d98(void *arg);
static void func_ov062_02164dac(void *arg);
static void func_ov062_02164dc0(void *arg);
static void func_ov062_02164dd4(void *arg);

BOOL DWC_AC_StartupGetWDSInfo(DWCWDSData *nspotInfo, u16 powerMode) {
    data_ov062_021cf5bc = DWC_Alloc(DWC_ALLOCTYPE_AC, func_ov062_0216460c());
    data_ov062_021cf5b8 = DWC_Alloc(DWC_ALLOCTYPE_AC, sizeof(NintendoSpotWork));
    MI_CpuClear8(data_ov062_021cf5b8, sizeof(NintendoSpotWork));
    data_ov062_021cf5b8->nspotInfo = nspotInfo;
    data_ov062_021cf5b8->powerMode = powerMode;
    data_ov062_021cf5c0 = WDS_PHASE_STARTUP;
    return TRUE;
}

DWCWDSState DWC_AC_ProcessGetWDSInfo(void) {
    int i;
    u16 rssi;
    DWCWDSState state;

    if (data_ov062_021cf5bc == NULL || data_ov062_021cf5b8 == NULL) {
        return DWC_WDS_STATE_FAILED;
    }

    state = DWC_WDS_STATE_PROCESS;
    switch (data_ov062_021cf5c0) {
        case WDS_PHASE_STARTUP:
            data_ov062_021cf5c0 = WDS_PHASE_STARTUP_WAIT;
            if (func_ov062_02164618(data_ov062_021cf5bc, func_ov062_02164d84, 0, data_ov062_021cf5b8->powerMode) != 0) {
                data_ov062_021cf5c0 = WDS_PHASE_ERROR;
            }
            break;

        case WDS_PHASE_SCAN:
            data_ov062_021cf5c0 = WDS_PHASE_SCAN_WAIT;
            if (func_ov062_021646f0(func_ov062_02164d98) == 0) {
                if (data_ov062_021cf5b8->startTick == 0) {
                    data_ov062_021cf5b8->startTick = OS_GetTick();
                }
            } else {
                data_ov062_021cf5c0 = WDS_PHASE_ERROR_END;
            }
            break;

        case WDS_PHASE_SCAN_END:
            if (OS_TicksToMilliSeconds(OS_GetTick() - data_ov062_021cf5b8->startTick) < 3000) {
                data_ov062_021cf5c0 = WDS_PHASE_SCAN;
            } else {
                data_ov062_021cf5c0 = WDS_PHASE_STOP;
            }
            break;

        case WDS_PHASE_STOP:
            data_ov062_021cf5c0 = WDS_PHASE_STOP_WAIT;
            if (func_ov062_021647b8(func_ov062_02164dac) != 0) {
                data_ov062_021cf5c0 = WDS_PHASE_ERROR_END;
            }
            break;

        case WDS_PHASE_SELECT:
            if (func_ov062_0216488c(data_ov062_021cf5b8->info) != 0) {
                data_ov062_021cf5c0 = WDS_PHASE_ERROR_END;
            }
            i = 0;
            rssi = 0;
            data_ov062_021cf5b8->index = -1;
            for (; i < WDS_AP_MAX; i++) {
                if (data_ov062_021cf5b8->info[i].isValid && (data_ov062_021cf5b8->info[i].info.flags & 2) &&
                    data_ov062_021cf5b8->info[i].info.wepMode <= 3 &&
                    func_ov062_02164d50(data_ov062_021cf5b8->info[i].info.apnum) &&
                    data_ov062_021cf5b8->info[i].rssi >= rssi) {
                    data_ov062_021cf5b8->index = i;
                    rssi = data_ov062_021cf5b8->info[i].rssi;
                }
            }
            data_ov062_021cf5c0 = WDS_PHASE_END_WAIT;
            if (func_ov062_021646b0(func_ov062_02164dc0) != 0) {
                data_ov062_021cf5c0 = WDS_PHASE_ERROR;
            }
            break;

        case WDS_PHASE_COMPLETE:
            if (data_ov062_021cf5b8->index < 0) {
                data_ov062_021cf5c0 = WDS_PHASE_ERROR;
                break;
            }
            MI_CpuCopy8(data_ov062_021cf5b8->info[data_ov062_021cf5b8->index].info.ssid,
                        data_ov062_021cf5b8->nspotInfo->ssid, DWC_WDS_SSID_BUF_SIZE);
            MI_CpuCopy8(data_ov062_021cf5b8->info[data_ov062_021cf5b8->index].info.wep,
                        data_ov062_021cf5b8->nspotInfo->wep, DWC_WDS_WEPKEY_BUF_SIZE);
            data_ov062_021cf5b8->nspotInfo->wepMode =
                data_ov062_021cf5b8->info[data_ov062_021cf5b8->index].info.wepMode;
            MI_CpuCopy8(data_ov062_021cf5b8->info[data_ov062_021cf5b8->index].info.apnum,
                        data_ov062_021cf5b8->nspotInfo->apnum, sizeof(data_ov062_021cf5b8->nspotInfo->apnum));
            state = DWC_WDS_STATE_COMPLETED;
            break;

        case WDS_PHASE_ERROR_END:
            data_ov062_021cf5c0 = WDS_PHASE_END_WAIT;
            if (func_ov062_021646b0(func_ov062_02164dd4) != 0) {
                data_ov062_021cf5c0 = WDS_PHASE_ERROR;
            }
            break;

        case WDS_PHASE_ERROR:
            state = DWC_WDS_STATE_FAILED;
            break;
    }
    return state;
}

void func_ov062_02164cd8(void) {
    if (data_ov062_021cf5c0 == WDS_PHASE_SCAN_END) {
        data_ov062_021cf5c0 = WDS_PHASE_STOP;
    }
}

void DWC_AC_CleanupGetWDSInfo(void) {
    if (data_ov062_021cf5bc != NULL) {
        DWC_Free(DWC_ALLOCTYPE_AC, data_ov062_021cf5bc, 0);
        data_ov062_021cf5bc = NULL;
    }
    if (data_ov062_021cf5b8 != NULL) {
        DWC_Free(DWC_ALLOCTYPE_AC, data_ov062_021cf5b8, 0);
        data_ov062_021cf5b8 = NULL;
    }
}

static BOOL func_ov062_02164d50(const u8 *str) {
    int i;

    for (i = 0; i < 10; i++) {
        if (str[i] < 0x20 || str[i] > 0x7e) {
            return FALSE;
        }
    }
    return TRUE;
}

static void func_ov062_02164d84(void *arg) {
    data_ov062_021cf5c0 = WDS_PHASE_SCAN;
}

static void func_ov062_02164d98(void *arg) {
    data_ov062_021cf5c0 = WDS_PHASE_SCAN_END;
}

static void func_ov062_02164dac(void *arg) {
    data_ov062_021cf5c0 = WDS_PHASE_SELECT;
}

static void func_ov062_02164dc0(void *arg) {
    data_ov062_021cf5c0 = WDS_PHASE_COMPLETE;
}

static void func_ov062_02164dd4(void *arg) {
    data_ov062_021cf5c0 = WDS_PHASE_ERROR;
}
