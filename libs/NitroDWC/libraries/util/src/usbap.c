#include <util_private.h>

#include <string.h>

typedef struct UsbAccessPoint {
    u8 bssid[WM_SIZE_BSSID];
    u8 registered;
} UsbAccessPoint; // size: 0x7

typedef struct UsbWork {
    u8 system[WM_SYSTEM_BUF_SIZE];
    u8 scanBuf[WM_SIZE_SCAN_EX_BUF];
    UsbAccessPoint aps[WM_SCAN_EX_PARENT_MAX];
    void (*callback)(int event);
    WMScanExParam scan;
    WMStatus status;
    OSTick start;
    UtilTask *task;
    volatile u8 closing;
    u8 pending;
    u8 monitoring;
    u8 unk_1b97[9];
} UsbWork; // size: 0x1ba0

static const u8 sEmptyBssid[WM_SIZE_BSSID] = {0};
static const char sUsbId[] = "NWCUSBAP";
static const WMScanExParam sScan = {NULL,
                                    WM_SIZE_SCAN_EX_BUF,
                                    0x3fff,
                                    0,
                                    {0xff, 0xff, 0xff, 0xff, 0xff, 0xff},
                                    WM_SCANTYPE_ACTIVE_CUSTOM,
                                    WM_SIZE_SSID,
                                    {0},
                                    8};
static UsbWork *sUsb;

static BOOL UtilUsbAp_StartScan(void);
static void UtilUsbAp_WmCallback(void *arg);
static void UtilUsbAp_AddAccessPoints(WMStartScanExCallback *result);
static void UtilUsbAp_CheckRegistered(WMStartScanExCallback *result);
static void UtilUsbAp_ReportTask(UtilTask *task, void *arg);

BOOL UtilUsbAp_Init(void (*callback)(int event)) {
    OSOwnerInfo owner;
    OSTick start;

    // Fake match: the original reads the work pointer again after it stores the tick, just before the WM initialization.
    UsbWork *volatile *work = &sUsb;

    sUsb = UtilHeap_AllocClear(sizeof(UsbWork), 32);
    sUsb->callback = callback;
    start = OS_GetTick();
    sUsb->start = start;
    if (WM_Initialize((*work)->system, UtilUsbAp_WmCallback, 3) == WM_ERRCODE_OPERATING) {
        do {
            WM_ReadStatus(&sUsb->status);
        } while (sUsb->status.state != WM_STATE_IDLE);

        sUsb->scan = sScan;
        sUsb->scan.scanBuf = (WMBssDesc *)sUsb->scanBuf;
        sUsb->scan.maxChannelTime = WM_GetDispersionScanPeriod();
        OS_GetOwnerInfo(&owner);
        MI_CpuCopy8(sUsbId, sUsb->scan.ssid, 8);
        sUsb->scan.ssid[9] = 1;
        MI_CpuCopy8(owner.nickName, &sUsb->scan.ssid[12], owner.nickNameLength * sizeof(u16));
        if (UtilUsbAp_StartScan()) {
            sUsb->task = UtilTask_Add(0, UtilUsbAp_ReportTask, NULL, UTIL_TASK_PRIORITY_UI);
            return TRUE;
        }
    }
    UtilHeap_FreeAndClear(&sUsb);
    return FALSE;
}

static BOOL UtilUsbAp_StartScan(void) {
    return WM_StartScanEx(UtilUsbAp_WmCallback, &sUsb->scan) == WM_ERRCODE_OPERATING;
}

BOOL UtilUsbAp_Destroy(void) {
    sUsb->closing = 1;
    WM_ReadStatus(&sUsb->status);
    if (sUsb->status.state != WM_STATE_IDLE) {
        if (WM_Reset(UtilUsbAp_WmCallback) != WM_ERRCODE_OPERATING) {
            return FALSE;
        }
        do {
            WM_ReadStatus(&sUsb->status);
        } while (sUsb->status.state != WM_STATE_IDLE);
    }
    if (WM_End(UtilUsbAp_WmCallback) != WM_ERRCODE_OPERATING) {
        return FALSE;
    }
    if (sUsb->task != NULL) {
        UtilTask_Remove(0, sUsb->task);
    }
    while (sUsb->closing != 2) {
    }
    UtilHeap_FreeAndClear(&sUsb);
    return TRUE;
}

void UtilUsbAp_SetCallback(void (*callback)(int event)) {
    sUsb->callback = callback;
}

static void UtilUsbAp_WmCallback(void *arg) {
    WMStartScanExCallback *result = arg;

    if (result->errcode != WM_ERRCODE_SUCCESS) {
        return;
    }
    if (sUsb->closing) {
        if (result->apiid == WM_APIID_END) {
            sUsb->closing = 2;
        }
        return;
    }
    if (result->apiid != WM_APIID_START_SCAN_EX) {
        return;
    }
    switch (result->state) {
        case WM_STATECODE_PARENT_FOUND:
            if (sUsb->monitoring) {
                UtilUsbAp_CheckRegistered(result);
            } else {
                UtilUsbAp_AddAccessPoints(result);
            }
            UtilUsbAp_StartScan();
            break;
        case WM_STATECODE_PARENT_NOT_FOUND:
            UtilUsbAp_StartScan();
            break;
        default:
            OS_Terminate();
    }
}

// Remember each connector and whether the console was already registered with it.
static void UtilUsbAp_AddAccessPoints(WMStartScanExCallback *result) {
    WMBssDesc *desc;
    int i, j;

    for (i = 0; i < result->bssDescCount; i++) {
        desc = result->bssDesc[i];
        DC_InvalidateRange(desc, sizeof(WMBssDesc));
        if (memcmp(desc->ssid, sUsbId, 8) != 0) {
            continue;
        }
        for (j = 0; j < WM_SCAN_EX_PARENT_MAX; j++) {
            if (!memcmp(desc->bssid, sUsb->aps[j].bssid, WM_SIZE_BSSID)) {
                if (!sUsb->aps[j].registered && (desc->ssid[9] & 1)) {
                    if (sUsb->callback != NULL) {
                        sUsb->callback(1);
                    }
                    return;
                }
                goto next;
            }
        }
        for (j = 0; j < WM_SCAN_EX_PARENT_MAX; j++) {
            if (!memcmp(sUsb->aps[j].bssid, sEmptyBssid, WM_SIZE_BSSID)) {
                MI_CpuCopy8(desc->bssid, sUsb->aps[j].bssid, WM_SIZE_BSSID);
                sUsb->aps[j].registered = (desc->ssid[9] & 1) != 0;
                break;
            }
        }
    next:
        continue;
    }
}

static void UtilUsbAp_CheckRegistered(WMStartScanExCallback *result) {
    WMBssDesc *desc;
    int i, j, count;

    if (sUsb->pending) {
        if (sUsb->callback != NULL) {
            sUsb->callback(sUsb->pending);
        }
        return;
    }
    DC_InvalidateRange(sUsb->scanBuf, WM_SIZE_SCAN_EX_BUF);
    count = result->bssDescCount;
    for (i = 0; i < count; i++) {
        desc = result->bssDesc[i];
        if (memcmp(desc->ssid, sUsbId, 8) != 0) {
            continue;
        }
        if (!(desc->ssid[9] & 1)) {
            continue;
        }
        for (j = 0; j < WM_SCAN_EX_PARENT_MAX; j++) {
            if (!memcmp(desc->bssid, sUsb->aps[j].bssid, WM_SIZE_BSSID)) {
                if (!sUsb->aps[j].registered) {
                    if (sUsb->callback != NULL) {
                        sUsb->callback(1);
                    } else {
                        sUsb->pending = TRUE;
                    }
                    return;
                }
                break;
            }
        }
    }
}

static void UtilUsbAp_ReportTask(UtilTask *task, void *arg) {
    int i;
    BOOL registered;
    BOOL unregistered;
    OSTick now = OS_GetTick();

    unregistered = FALSE;
    if (now < sUsb->start + OS_SecondsToTicks(3)) {
        return;
    }
    registered = FALSE;
    for (i = 0; i < WM_SCAN_EX_PARENT_MAX; i++) {
        if (memcmp(sUsb->aps[i].bssid, sEmptyBssid, WM_SIZE_BSSID) != 0) {
            if (sUsb->aps[i].registered) {
                registered = TRUE;
            } else {
                unregistered = TRUE;
            }
        }
    }
    if (registered && unregistered) {
        if (sUsb->callback != NULL) {
            sUsb->callback(2);
        }
    } else if (registered) {
        if (sUsb->callback != NULL) {
            sUsb->callback(1);
        }
    } else if (!unregistered) {
        if (sUsb->callback != NULL) {
            sUsb->callback(0);
        }
    }
    sUsb->task = NULL;
    sUsb->monitoring = TRUE;
    UtilTask_RemoveLater(0, task);
}
