#include <nitro.h>
#include <string.h>
#include <ac/dwc_ac_private.h>

static const char sAcFreespotSsid[8] = "FREESPOT";
static const char sAcWayportSsid[8] = "Wayport2";
static const char sAcNintendoWfcSsid[] = "NINTENDOWFC";

static u8 DWCi_AC_MakeBeaconList(DWCACWork *work);
static u8 DWCi_AC_MakeActiveList(DWCACWork *work);
static u8 DWCi_AC_MakeConfigList(DWCACWork *work);
static u8 DWCi_AC_MarkUnsearchedAps(DWCACWork *work);
static u8 DWCi_AC_FindUnsearchedAp(DWCACWork *work);

u8 DWCi_AC_MakeSearchList(int mode) {
    DWCACWork *work = DWCi_AC_GetWork(DWC_AC_WORK_MAIN);

    switch (mode) {
        case 0:
            MI_CpuClear32(work->search, sizeof(work->search));
            work->searchNum = DWCi_AC_MakeBeaconList(work);
            break;
        case 1:
            work->searchNum = DWCi_AC_MarkUnsearchedAps(work);
            work->searchIndex = DWCi_AC_FindUnsearchedAp(work);
            break;
        case 2:
            MI_CpuClear32(work->search, sizeof(work->search));
            work->searchIndex = 0;
            work->searchNum = DWCi_AC_MakeActiveList(work);
            break;
    }
    return work->searchNum;
}

int DWCi_AC_GetFreespotType(WMBssDesc *bssDesc) {
    DWCACWork *work = DWCi_AC_GetWork(DWC_AC_WORK_MAIN);

    if (work->connectType == 0 || work->connectType == 6) {
        if (strncmp((char *)bssDesc->ssid, sAcFreespotSsid, sizeof(sAcFreespotSsid)) == 0) {
            return DWC_AC_TYPE_FREESPOT;
        }
    }
    return 0;
}

static u8 DWCi_AC_MakeBeaconList(DWCACWork *work) {
    DWCACSearchAp *search = work->search;
    u8 num = DWCi_AC_MakeConfigList(work);

    search += num;
    if (work->connectType == 0 || work->connectType == 6) {
        MI_CpuCopy8(sAcFreespotSsid, search->ssid, sizeof(sAcFreespotSsid));
        search->ssidLength = sizeof(sAcFreespotSsid);
        search->type = DWC_AC_TYPE_FREESPOT;
        num++;
    }
    return num;
}

static u8 DWCi_AC_MakeActiveList(DWCACWork *work) {
    u8 num;
    DWCACSearchAp *search = work->search;

    num = DWCi_AC_MakeConfigList(work);
    search += num;
    if (work->connectType == 0 || work->connectType == 4) {
        MI_CpuCopy8("NWCUSBAP", search->ssid, 8);
        search->ssidLength = 8;
        search->type = DWC_AC_TYPE_USB;
        num++;
        search++;
    }
    if (work->connectType == 0 || work->connectType == 7) {
        MI_CpuCopy8(sAcWayportSsid, search->ssid, sizeof(sAcWayportSsid));
        search->ssidLength = sizeof(sAcWayportSsid);
        search->type = DWC_AC_TYPE_WAYPORT;
        num++;
        search++;
    }
    if (work->connectType == 0 || work->connectType == 8) {
        MI_CpuCopy8(sAcNintendoWfcSsid, search->ssid, sizeof(sAcNintendoWfcSsid) - 1);
        search->ssidLength = sizeof(sAcNintendoWfcSsid) - 1;
        search->type = DWC_AC_TYPE_NINTENDOWFC;
        num++;
    }
    return num;
}

static inline BOOL AddConfigSsid(DWCACSearchAp *search, const u8 *ssid, u8 type) {
    u8 i;

    for (i = 0; i < WCM_ESSID_SIZE; i++) {
        if (ssid[i] == 0) {
            break;
        }
        search->ssid[i] = ssid[i];
    }
    if (i != 0) {
        search->ssidLength = i;
        search->type = type;
        return TRUE;
    }
    return FALSE;
}

static u8 DWCi_AC_MakeConfigList(DWCACWork *work) {
    int i;
    u8 num = 0;
    DWCACConfigAp *config = work->config;
    DWCACSearchAp *search = work->search;

    for (i = 0; i < DWC_AC_CONFIG_AP_MAX; i++, config++) {
        if (work->connectType == 0 || work->connectType == i + 1) {
            if (config->state != 0xff) {
                if (AddConfigSsid(search, config->ssid, i)) {
                    num++;
                    search++;
                }
                if (config->state == 1) {
                    if (AddConfigSsid(search, config->aossSsid, i + DWC_AC_TYPE_USER_AOSS)) {
                        num++;
                        search++;
                    }
                }
            }
        }
    }
    return num;
}

static u8 DWCi_AC_MarkUnsearchedAps(DWCACWork *work) {
    int i;
    u8 num = 0;

    for (i = 0; i < work->foundNum; i++) {
        if (work->found[i].result == DWC_AC_FOUND_NONE && work->bss[i].channel - 1 != work->found[i].channel) {
            work->found[i].searched = FALSE;
            num++;
        } else {
            work->found[i].searched = TRUE;
        }
    }
    return num;
}

static u8 DWCi_AC_FindUnsearchedAp(DWCACWork *work) {
    u8 i;
    u8 index = 0;

    for (i = 0; i < work->foundNum; i++) {
        if (work->found[i].searched == FALSE) {
            index = i;
            break;
        }
    }
    return index;
}
