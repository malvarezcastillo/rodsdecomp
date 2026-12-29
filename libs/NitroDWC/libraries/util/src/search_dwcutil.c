#include <util_private.h>

#include <string.h>

typedef struct SearchWork {
    u8 system[WM_SYSTEM_BUF_SIZE];
    u8 scanBuf[WM_SIZE_SCAN_EX_BUF];
    UtilAccessPoint aps[UTIL_AP_MAX];
    WMScanExParam scan;
    WMStatus status;
    u8 closing;
} SearchWork; // size: 0x1e60

static const u8 sWpaId[] = {0, 0x50, 0xf2, 1};
static const u8 sEmptyBssid[WM_SIZE_BSSID] = {0};
static const WMScanExParam sScan = {
    NULL, WM_SIZE_SCAN_EX_BUF, 0x3fff, 0, {0xff, 0xff, 0xff, 0xff, 0xff, 0xff}, WM_SCANTYPE_ACTIVE};
static SearchWork *sSearch;

static BOOL UtilSearch_StartScan(void);
static void UtilSearch_WmCallback(void *arg);
static void UtilSearch_AddAccessPoints(WMStartScanExCallback *result);

void UtilSearch_Init(void) {
    if (sSearch != NULL) {
        return;
    }
    sSearch = UtilHeap_AllocClear(sizeof(SearchWork), 32);
}

void UtilSearch_Destroy(void) {
    if (sSearch == NULL) {
        return;
    }
    while (WM_GetAllowedChannel() != 0x8000) {
    }
    UtilHeap_FreeAndClear(&sSearch);
}

BOOL UtilSearch_Start(void) {
    MI_CpuClear16(sSearch->aps, sizeof(sSearch->aps));
    if (WM_Initialize(sSearch->system, UtilSearch_WmCallback, 3) != WM_ERRCODE_OPERATING) {
        return FALSE;
    }
    do {
        WM_ReadStatus(&sSearch->status);
    } while (sSearch->status.state != WM_STATE_IDLE);
    sSearch->scan = sScan;
    sSearch->scan.scanBuf = (WMBssDesc *)sSearch->scanBuf;
    sSearch->scan.maxChannelTime = WM_GetDispersionScanPeriod();
    if (!UtilSearch_StartScan()) {
        return FALSE;
    }
    return TRUE;
}

static BOOL UtilSearch_StartScan(void) {
    return WM_StartScanEx(UtilSearch_WmCallback, &sSearch->scan) == WM_ERRCODE_OPERATING;
}

BOOL UtilSearch_Stop(void) {
    sSearch->closing = TRUE;
    WM_ReadStatus(&sSearch->status);
    if (sSearch->status.state != WM_STATE_IDLE) {
        if (WM_Reset(UtilSearch_WmCallback) != WM_ERRCODE_OPERATING) {
            return FALSE;
        }
        do {
            WM_ReadStatus(&sSearch->status);
        } while (sSearch->status.state != WM_STATE_IDLE);
    }
    if (WM_End(UtilSearch_WmCallback) != WM_ERRCODE_OPERATING) {
        return FALSE;
    }
    return TRUE;
}

int UtilSearch_GetApList(UtilAccessPoint **list) {
    int count = 0;
    int i;
    UtilAccessPoint *aps = sSearch->aps;

    *list = aps;
    for (i = 0; i < UTIL_AP_MAX; i++) {
        if (memcmp(aps[i].bssid, sEmptyBssid, WM_SIZE_BSSID) != 0) {
            count++;
        }
    }
    return count;
}

static void UtilSearch_WmCallback(void *arg) {
    WMStartScanExCallback *result = arg;

    if (result->errcode != WM_ERRCODE_SUCCESS) {
        return;
    }
    if (sSearch->closing || result->apiid != WM_APIID_START_SCAN_EX) {
        return;
    }
    switch (result->state) {
        case WM_STATECODE_PARENT_FOUND:
            UtilSearch_AddAccessPoints(result);
            UtilSearch_StartScan();
            break;
        case WM_STATECODE_PARENT_NOT_FOUND:
            UtilSearch_StartScan();
            break;
        default:
            OS_Terminate();
    }
}

static void UtilSearch_AddAccessPoints(WMStartScanExCallback *result) {
    UtilAccessPoint *aps = sSearch->aps;
    WMBssDesc *desc;
    int j;
    int k;
    int i;
    WMOtherElements elements;
    int count;
    UtilAccessPoint *ap;

    DC_InvalidateRange(sSearch->scanBuf, WM_SIZE_SCAN_EX_BUF);
    for (i = 0; i < result->bssDescCount; i++) {
        desc = result->bssDesc[i];
        if (!desc->ssid[0] || desc->gameInfoLength != 0) {
            continue;
        }
        for (j = 0; j < UTIL_AP_MAX; j++) {
            if (!memcmp(desc->bssid, aps[j].bssid, WM_SIZE_BSSID)) {
                break;
            }
        }
        if (j == UTIL_AP_MAX) {
            for (j = 0; j < UTIL_AP_MAX; j++) {
                if (!memcmp(aps[j].bssid, sEmptyBssid, WM_SIZE_BSSID)) {
                    break;
                }
            }
            if (j == UTIL_AP_MAX) {
                return;
            }
        }
        ap = &aps[j];
        MI_CpuCopy8(desc->bssid, ap->bssid, WM_SIZE_BSSID);
        MI_CpuCopy8(desc->ssid, ap->ssid, WM_SIZE_SSID);
        ap->linkLevel = result->linkLevel[i];

        if (!(desc->capaInfo & 0x10)) {
            ap->security = 0;
            continue;
        }
        ap->security = 1;
        elements = WM_GetOtherElements(desc);
        count = elements.count;
        for (k = 0; k < count; k++) {
            if (elements.element[k].id == 0x30) {
                ap->security = 2;
                break;
            }
            if (elements.element[k].id == 0xdd && elements.element[k].length >= sizeof(sWpaId) &&
                memcmp(elements.element[k].body, sWpaId, sizeof(sWpaId)) == 0) {
                ap->security = 2;
                break;
            }
        }
    }
}
