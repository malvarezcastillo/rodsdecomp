#include <nitro.h>
#include <nitroWiFi.h>
#include <string.h>
#include <ac/dwc_ac_private.h>

static int DWCi_AC_FindSearchType(WMBssDesc *bssDesc, int num, DWCACSearchAp *search);
static int DWCi_AC_FindFoundType(WMBssDesc *bssDesc, DWCACWork *work);
static int DWCi_AC_AddFoundAp(int type, WMBssDesc *bssDesc, u8 channel, DWCACWork *work);
static void DWCi_AC_SetNewFoundAp(u8 type, WMBssDesc *bssDesc, u8 channel, DWCACWork *work);
static void DWCi_AC_UpdateFoundAp(int index, WMBssDesc *bssDesc, u8 channel, DWCACWork *work);
static void DWCi_AC_SortFoundAp(int index, DWCACWork *work);

void DWCi_AC_HandleBeacon(WMBssDesc *bssDesc) {
    int type = -1;
    u8 channel;
    DWCACWork *work = DWCi_AC_GetWork(DWC_AC_WORK_MAIN);
    DWCACControl *control = DWCi_AC_GetWork(DWC_AC_WORK_CONTROL);

    control->beaconReceived = TRUE;

    switch (DWCi_AC_GetPhase()) {
        case DWC_AC_PHASE_SEARCH_BEACON:
            channel = work->channel;
            if (bssDesc->ssidLength == 0 || bssDesc->ssid[0] == 0) {
                DWCi_AC_AddSearchChannel(bssDesc->channel);
            } else if (bssDesc->ssidLength == 1 && bssDesc->ssid[0] == ' ') {
                DWCi_AC_AddSearchChannel(bssDesc->channel);
                type = DWCi_AC_FindSearchType(bssDesc, work->searchNum, work->search);
            } else {
                type = DWCi_AC_FindSearchType(bssDesc, work->searchNum, work->search);
            }
            break;

        case DWC_AC_PHASE_SEARCH_FOUND:
            channel = work->bss[work->searchIndex].channel - 1;
            type = DWCi_AC_FindFoundType(bssDesc, work);
            if (type >= 0) {
                work->found[work->searchIndex].searched = TRUE;
            }
            break;

        case DWC_AC_PHASE_SEARCH_LIST:
            channel = work->channel;
            type = DWCi_AC_FindSearchType(bssDesc, 1, &work->search[work->searchIndex]);
            if (type >= 0) {
                work->search[work->searchIndex].found = TRUE;
            }
            break;

        default:
            return;
    }

    if (type >= 0) {
        DWCi_AC_SortFoundAp(DWCi_AC_AddFoundAp(type, bssDesc, channel, work), work);
    }
}

int DWCi_AC_GetUsbOrShopType(WMBssDesc *bssDesc) {
    DWCACWork *work = DWCi_AC_GetWork(DWC_AC_WORK_MAIN);

    if (work->connectType == 0 || work->connectType == 4) {
        if (((bssDesc->capaInfo >> 4) & 1) == TRUE && DWCi_AC_IsUsbSsid(bssDesc->ssid) == TRUE) {
            return DWC_AC_TYPE_USB;
        }
    }
    if (work->connectType == 0 || work->connectType == 5) {
        if (((bssDesc->capaInfo >> 4) & 1) == TRUE && DWCi_AC_IsShopSsid(bssDesc->ssid) == TRUE) {
            return DWC_AC_TYPE_SHOP;
        }
    }
    return -1;
}

static int DWCi_AC_FindSearchType(WMBssDesc *bssDesc, int num, DWCACSearchAp *search) {
    int i;

    if (bssDesc->ssidLength == WCM_ESSID_SIZE) {
        int type = DWCi_AC_GetUsbOrShopType(bssDesc);
        if (type > 0) {
            return type;
        }
    }
    for (i = 0; i < num; i++, search++) {
        if ((u8)bssDesc->ssidLength == search->ssidLength &&
            strncmp((char *)bssDesc->ssid, (char *)search->ssid, bssDesc->ssidLength) == 0) {
            return search->type;
        }
    }
    return -1;
}

static int DWCi_AC_FindFoundType(WMBssDesc *bssDesc, DWCACWork *work) {
    int i;

    if (bssDesc->ssidLength == WCM_ESSID_SIZE) {
        int type = DWCi_AC_GetUsbOrShopType(bssDesc);
        if (type > 0) {
            return type;
        }
    }
    for (i = 0; i < work->foundNum; i++) {
        if (bssDesc->ssidLength == work->bss[i].ssidLength &&
            strncmp((char *)bssDesc->ssid, (char *)work->bss[i].ssid, bssDesc->ssidLength) == 0) {
            return work->found[i].type;
        }
    }
    return -1;
}

static inline BOOL CompareBssid(const u8 *a, const u8 *b) {
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3] && a[4] == b[4] && a[5] == b[5];
}

static int DWCi_AC_AddFoundAp(int type, WMBssDesc *bssDesc, u8 channel, DWCACWork *work) {
    int index = -1;
    int i;

    for (i = 0; i < work->foundNum; i++) {
        u8 *bssid = work->bss[i].bssid;
        if (CompareBssid(bssDesc->bssid, bssid)) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        DWCi_AC_SetNewFoundAp(type, bssDesc, channel, work);
        index = DWC_AC_FOUND_MAX;
        if (work->foundNum < DWC_AC_FOUND_MAX) {
            work->foundNum++;
        }
    } else {
        DWCi_AC_UpdateFoundAp(index, bssDesc, channel, work);
    }
    return index;
}

static inline u8 GetRssi(u16 rssi) {
    if (rssi & 2) {
        return rssi >> 2;
    }
    return (rssi >> 2) + 25;
}

static void DWCi_AC_SetNewFoundAp(u8 type, WMBssDesc *bssDesc, u8 channel, DWCACWork *work) {
    DWCACFoundAp *found = &work->found[DWC_AC_FOUND_MAX];
    WMBssDesc *bss = &work->bss[DWC_AC_FOUND_MAX];

    found->type = type;
    found->rssi = GetRssi(bssDesc->rssi);
    found->channel = channel;
    MI_CpuCopy32(bssDesc, bss, sizeof(WMBssDesc));
}

static void DWCi_AC_UpdateFoundAp(int index, WMBssDesc *bssDesc, u8 channel, DWCACWork *work) {
    DWCACFoundAp *found = &work->found[index];
    WMBssDesc *bss = &work->bss[index];
    u8 rssi = (int)GetRssi(bssDesc->rssi);

    if (rssi > found->rssi) {
        found->rssi = rssi;
        found->channel = channel;
    }
    MI_CpuCopy32(bssDesc, bss, sizeof(WMBssDesc));
}

static void DWCi_AC_SortFoundAp(int index, DWCACWork *work) {
    int i;
    DWCACFoundAp *found = work->found;
    WMBssDesc *bss = work->bss;
    DWCACFoundAp tmpFound;
    WMBssDesc tmpBss;

    for (i = index - 1; i >= 0; i--) {
        if (found[index].rssi < found[i].rssi) {
            break;
        }
        MI_CpuCopy32(&found[i], &tmpFound, sizeof(DWCACFoundAp));
        MI_CpuCopy32(&found[index], &found[i], sizeof(DWCACFoundAp));
        MI_CpuCopy32(&tmpFound, &found[index], sizeof(DWCACFoundAp));

        MI_CpuCopy32(&bss[i], &tmpBss, sizeof(WMBssDesc));
        MI_CpuCopy32(&bss[index], &bss[i], sizeof(WMBssDesc));
        MI_CpuCopy32(&tmpBss, &bss[index], sizeof(WMBssDesc));
        index = i;
    }
    MI_CpuClear32(&found[DWC_AC_FOUND_MAX], sizeof(DWCACFoundAp));
    MI_CpuClear32(&bss[DWC_AC_FOUND_MAX], sizeof(WMBssDesc));
}
