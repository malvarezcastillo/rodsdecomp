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

static void *sNintendoSpotWdsWork = NULL;
static NintendoSpotWork *sNintendoSpotWork = NULL;
static int sNintendoSpotPhase = WDS_PHASE_STARTUP;

static BOOL DWCi_AC_IsPrintable(const u8 *str);
static void DWCi_AC_WdsInitCallback(void *arg);
static void DWCi_AC_WdsScanCallback(void *arg);
static void DWCi_AC_WdsEndScanCallback(void *arg);
static void DWCi_AC_WdsEndCallback(void *arg);
static void DWCi_AC_WdsErrorEndCallback(void *arg);

BOOL DWC_AC_StartupGetWDSInfo(DWCWDSData *nspotInfo, u16 powerMode) {
    sNintendoSpotWdsWork = DWC_Alloc(DWC_ALLOCTYPE_AC, WDS_GetWorkSize());
    sNintendoSpotWork = DWC_Alloc(DWC_ALLOCTYPE_AC, sizeof(NintendoSpotWork));
    MI_CpuClear8(sNintendoSpotWork, sizeof(NintendoSpotWork));
    sNintendoSpotWork->nspotInfo = nspotInfo;
    sNintendoSpotWork->powerMode = powerMode;
    sNintendoSpotPhase = WDS_PHASE_STARTUP;
    return TRUE;
}

DWCWDSState DWC_AC_ProcessGetWDSInfo(void) {
    int i;
    u16 rssi;
    DWCWDSState state;

    if (sNintendoSpotWdsWork == NULL || sNintendoSpotWork == NULL) {
        return DWC_WDS_STATE_FAILED;
    }

    state = DWC_WDS_STATE_PROCESS;
    switch (sNintendoSpotPhase) {
        case WDS_PHASE_STARTUP:
            sNintendoSpotPhase = WDS_PHASE_STARTUP_WAIT;
            if (WDS_Init(sNintendoSpotWdsWork, DWCi_AC_WdsInitCallback, 0, sNintendoSpotWork->powerMode) != 0) {
                sNintendoSpotPhase = WDS_PHASE_ERROR;
            }
            break;

        case WDS_PHASE_SCAN:
            sNintendoSpotPhase = WDS_PHASE_SCAN_WAIT;
            if (WDS_StartScan(DWCi_AC_WdsScanCallback) == 0) {
                if (sNintendoSpotWork->startTick == 0) {
                    sNintendoSpotWork->startTick = OS_GetTick();
                }
            } else {
                sNintendoSpotPhase = WDS_PHASE_ERROR_END;
            }
            break;

        case WDS_PHASE_SCAN_END:
            if (OS_TicksToMilliSeconds(OS_GetTick() - sNintendoSpotWork->startTick) < 3000) {
                sNintendoSpotPhase = WDS_PHASE_SCAN;
            } else {
                sNintendoSpotPhase = WDS_PHASE_STOP;
            }
            break;

        case WDS_PHASE_STOP:
            sNintendoSpotPhase = WDS_PHASE_STOP_WAIT;
            if (WDS_EndScan(DWCi_AC_WdsEndScanCallback) != 0) {
                sNintendoSpotPhase = WDS_PHASE_ERROR_END;
            }
            break;

        case WDS_PHASE_SELECT:
            if (WDS_GetAllApInfo(sNintendoSpotWork->info) != 0) {
                sNintendoSpotPhase = WDS_PHASE_ERROR_END;
            }
            i = 0;
            rssi = 0;
            sNintendoSpotWork->index = -1;
            for (; i < WDS_AP_MAX; i++) {
                if (sNintendoSpotWork->info[i].isValid && (sNintendoSpotWork->info[i].info.flags & 2) &&
                    sNintendoSpotWork->info[i].info.wepMode <= 3 &&
                    DWCi_AC_IsPrintable(sNintendoSpotWork->info[i].info.apnum) &&
                    sNintendoSpotWork->info[i].rssi >= rssi) {
                    sNintendoSpotWork->index = i;
                    rssi = sNintendoSpotWork->info[i].rssi;
                }
            }
            sNintendoSpotPhase = WDS_PHASE_END_WAIT;
            if (WDS_End(DWCi_AC_WdsEndCallback) != 0) {
                sNintendoSpotPhase = WDS_PHASE_ERROR;
            }
            break;

        case WDS_PHASE_COMPLETE:
            if (sNintendoSpotWork->index < 0) {
                sNintendoSpotPhase = WDS_PHASE_ERROR;
                break;
            }
            MI_CpuCopy8(sNintendoSpotWork->info[sNintendoSpotWork->index].info.ssid, sNintendoSpotWork->nspotInfo->ssid,
                        DWC_WDS_SSID_BUF_SIZE);
            MI_CpuCopy8(sNintendoSpotWork->info[sNintendoSpotWork->index].info.wep, sNintendoSpotWork->nspotInfo->wep,
                        DWC_WDS_WEPKEY_BUF_SIZE);
            sNintendoSpotWork->nspotInfo->wepMode = sNintendoSpotWork->info[sNintendoSpotWork->index].info.wepMode;
            MI_CpuCopy8(sNintendoSpotWork->info[sNintendoSpotWork->index].info.apnum,
                        sNintendoSpotWork->nspotInfo->apnum, sizeof(sNintendoSpotWork->nspotInfo->apnum));
            state = DWC_WDS_STATE_COMPLETED;
            break;

        case WDS_PHASE_ERROR_END:
            sNintendoSpotPhase = WDS_PHASE_END_WAIT;
            if (WDS_End(DWCi_AC_WdsErrorEndCallback) != 0) {
                sNintendoSpotPhase = WDS_PHASE_ERROR;
            }
            break;

        case WDS_PHASE_ERROR:
            state = DWC_WDS_STATE_FAILED;
            break;
    }
    return state;
}

void DWC_AC_StopGetWDSInfo(void) {
    if (sNintendoSpotPhase == WDS_PHASE_SCAN_END) {
        sNintendoSpotPhase = WDS_PHASE_STOP;
    }
}

void DWC_AC_CleanupGetWDSInfo(void) {
    if (sNintendoSpotWdsWork != NULL) {
        DWC_Free(DWC_ALLOCTYPE_AC, sNintendoSpotWdsWork, 0);
        sNintendoSpotWdsWork = NULL;
    }
    if (sNintendoSpotWork != NULL) {
        DWC_Free(DWC_ALLOCTYPE_AC, sNintendoSpotWork, 0);
        sNintendoSpotWork = NULL;
    }
}

static BOOL DWCi_AC_IsPrintable(const u8 *str) {
    int i;

    for (i = 0; i < 10; i++) {
        if (str[i] < 0x20 || str[i] > 0x7e) {
            return FALSE;
        }
    }
    return TRUE;
}

static void DWCi_AC_WdsInitCallback(void *arg) {
    sNintendoSpotPhase = WDS_PHASE_SCAN;
}

static void DWCi_AC_WdsScanCallback(void *arg) {
    sNintendoSpotPhase = WDS_PHASE_SCAN_END;
}

static void DWCi_AC_WdsEndScanCallback(void *arg) {
    sNintendoSpotPhase = WDS_PHASE_SELECT;
}

static void DWCi_AC_WdsEndCallback(void *arg) {
    sNintendoSpotPhase = WDS_PHASE_COMPLETE;
}

static void DWCi_AC_WdsErrorEndCallback(void *arg) {
    sNintendoSpotPhase = WDS_PHASE_ERROR;
}
