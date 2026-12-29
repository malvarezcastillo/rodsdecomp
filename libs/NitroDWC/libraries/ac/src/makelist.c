#include <nitro.h>
#include <string.h>
#include <ac/dwc_ac_private.h>

static const char data_ov062_021c66b8[8] = "FREESPOT";
static const char data_ov062_021c66b0[8] = "Wayport2";
static const char data_ov062_021c66c0[] = "NINTENDOWFC";

static u8 func_ov062_02162c40(DWCACWork *work);
static u8 func_ov062_02162ca0(DWCACWork *work);
static u8 func_ov062_02162d8c(DWCACWork *work);
static u8 func_ov062_02162e94(DWCACWork *work);
static u8 func_ov062_02162f24(DWCACWork *work);

u8 func_ov062_02162b60(int mode) {
    DWCACWork *work = func_ov062_02161a38(DWC_AC_WORK_MAIN);

    switch (mode) {
        case 0:
            MI_CpuClear32(work->search, sizeof(work->search));
            work->searchNum = func_ov062_02162c40(work);
            break;
        case 1:
            work->searchNum = func_ov062_02162e94(work);
            work->searchIndex = func_ov062_02162f24(work);
            break;
        case 2:
            MI_CpuClear32(work->search, sizeof(work->search));
            work->searchIndex = 0;
            work->searchNum = func_ov062_02162ca0(work);
            break;
    }
    return work->searchNum;
}

int func_ov062_02162bf4(WMBssDesc *bssDesc) {
    DWCACWork *work = func_ov062_02161a38(DWC_AC_WORK_MAIN);

    if (work->connectType == 0 || work->connectType == 6) {
        if (strncmp((char *)bssDesc->ssid, data_ov062_021c66b8, sizeof(data_ov062_021c66b8)) == 0) {
            return DWC_AC_TYPE_FREESPOT;
        }
    }
    return 0;
}

static u8 func_ov062_02162c40(DWCACWork *work) {
    DWCACSearchAp *search = work->search;
    u8 num = func_ov062_02162d8c(work);

    search += num;
    if (work->connectType == 0 || work->connectType == 6) {
        MI_CpuCopy8(data_ov062_021c66b8, search->ssid, sizeof(data_ov062_021c66b8));
        search->ssidLength = sizeof(data_ov062_021c66b8);
        search->type = DWC_AC_TYPE_FREESPOT;
        num++;
    }
    return num;
}

static u8 func_ov062_02162ca0(DWCACWork *work) {
    u8 num;
    DWCACSearchAp *search = work->search;

    num = func_ov062_02162d8c(work);
    search += num;
    if (work->connectType == 0 || work->connectType == 4) {
        MI_CpuCopy8("NWCUSBAP", search->ssid, 8);
        search->ssidLength = 8;
        search->type = DWC_AC_TYPE_USB;
        num++;
        search++;
    }
    if (work->connectType == 0 || work->connectType == 7) {
        MI_CpuCopy8(data_ov062_021c66b0, search->ssid, sizeof(data_ov062_021c66b0));
        search->ssidLength = sizeof(data_ov062_021c66b0);
        search->type = DWC_AC_TYPE_WAYPORT;
        num++;
        search++;
    }
    if (work->connectType == 0 || work->connectType == 8) {
        MI_CpuCopy8(data_ov062_021c66c0, search->ssid, sizeof(data_ov062_021c66c0) - 1);
        search->ssidLength = sizeof(data_ov062_021c66c0) - 1;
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

static u8 func_ov062_02162d8c(DWCACWork *work) {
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

static u8 func_ov062_02162e94(DWCACWork *work) {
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

static u8 func_ov062_02162f24(DWCACWork *work) {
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
