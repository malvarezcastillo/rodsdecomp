#include <nitro.h>
#include <nitroWiFi.h>
#include <string.h>
#include <ac/dwc_ac_private.h>

static u8 func_ov062_02162320(DWCACWork *work);
static u8 func_ov062_02162418(DWCACWork *work);
static u8 func_ov062_02162554(DWCACWork *work);
static u32 func_ov062_021626f0(DWCACWork *work);
static u32 func_ov062_0216270c(DWCACWork *work);
static BOOL func_ov062_02162728(DWCACWork *work, u8 type, WCMWepDesc *wep);

u8 func_ov062_021622dc(void) {
    u8 phase = func_ov062_02161af0();
    DWCACWork *work = func_ov062_02161a38(DWC_AC_WORK_MAIN);

    switch (phase) {
        case DWC_AC_PHASE_CONNECT_START:
            phase = func_ov062_02162320(work);
            break;
        case DWC_AC_PHASE_CONNECT:
            phase = func_ov062_02162418(work);
            break;
    }
    return phase;
}

static u8 func_ov062_02162320(DWCACWork *work) {
    WMBssDesc *bss = &work->bss[work->foundIndex];

    work->apType = func_ov062_02162554(work);
    MI_CpuClear8(&work->wep, sizeof(work->wep));

    if (func_ov062_02162728(work, work->apType, &work->wep)) {
        work->authMode = 1;
        if (!((bss->capaInfo >> 4) & 1)) {
            work->found[work->foundIndex].result = DWC_AC_FOUND_WRONG_KEY;
            return DWC_AC_PHASE_RETRY;
        }
        if (work->apType == DWC_AC_TYPE_USB && bss->ssid[9] == 0) {
            work->found[work->foundIndex].result = DWC_AC_FOUND_WRONG_KEY;
            return DWC_AC_PHASE_RETRY;
        }
    } else {
        work->authMode = 0;
        if (((bss->capaInfo >> 4) & 1) == TRUE) {
            work->found[work->foundIndex].result = DWC_AC_FOUND_WRONG_KEY;
            return DWC_AC_PHASE_RETRY;
        }
    }

    work->retryCount = 0;
    work->connectError = 0;
    return DWC_AC_PHASE_CONNECT;
}

static u8 func_ov062_02162418(DWCACWork *work) {
    s32 wcmPhase = WCM_GetPhase();
    WMBssDesc *bss = &work->bss[work->foundIndex];

    if (wcmPhase == WCM_PHASE_IDLE) {
        u32 option = func_ov062_021626f0(work);

        work->retryCount++;
        if (work->retryCount > 3) {
            work->retryCount = 0;
            work->found[work->foundIndex].result = DWC_AC_FOUND_NO_ANSWER;
            return DWC_AC_PHASE_RETRY;
        }
        if (work->retryCount != 1) {
            if (work->connectError == 1) {
                work->authMode = 0;
            } else if (work->connectError == 2) {
                work->retryCount = 0;
                work->found[work->foundIndex].result = DWC_AC_FOUND_WRONG_KEY;
                return DWC_AC_PHASE_RETRY;
            } else if (work->connectError == 3) {
                work->retryCount = 0;
                work->found[work->foundIndex].result = DWC_AC_FOUND_REJECTED;
                return DWC_AC_PHASE_RETRY;
            } else if (work->retryCount == 3) {
                work->authMode = 0;
            }
        }
        WCM_ConnectAsync(bss, &work->wep, option | func_ov062_0216270c(work));
    } else if (wcmPhase == WCM_PHASE_DCF) {
        work->retryCount = 0;
        work->tick = OS_GetTick();
        return DWC_AC_PHASE_SOC_START;
    }
    return DWC_AC_PHASE_CONNECT;
}

static u8 func_ov062_02162554(DWCACWork *work) {
    WMBssDesc *bss = &work->bss[work->foundIndex];
    int type = 0;
    int i;
    int count;

    if (work->duplicate == 0) {
        count = 0;

        if (bss->ssidLength == WCM_ESSID_SIZE) {
            type = func_ov062_02161e40(bss);
            if (type > 0) {
                count++;
            } else {
                type = 0;
            }
        } else if (bss->ssidLength == 8) {
            type = func_ov062_02162bf4(bss);
            if (type != 0) {
                count++;
            } else {
                type = 0;
            }
        }
        for (i = 0; i < work->searchNum; i++) {
            if (bss->ssidLength == work->search[i].ssidLength &&
                strncmp((char *)bss->ssid, (char *)work->search[i].ssid, bss->ssidLength) == 0) {
                if (count == 0) {
                    type = work->search[i].type;
                } else {
                    work->search[i].duplicate = TRUE;
                    work->duplicate = TRUE;
                }
                count++;
            }
        }
    } else {
        for (i = 0, count = 0; i < work->searchNum; i++) {
            if (work->search[i].duplicate == TRUE) {
                if (count == 0) {
                    work->search[i].duplicate = FALSE;
                    type = work->search[i].type;
                }
                count++;
            }
        }
        if (count == 1) {
            work->duplicate = FALSE;
        }
    }
    return type;
}

static u32 func_ov062_021626f0(DWCACWork *work) {
    return work->powerMode == 1 ? WCM_OPTION_POWER_ACTIVE : WCM_OPTION_POWER_SAVE;
}

static u32 func_ov062_0216270c(DWCACWork *work) {
    return work->authMode == 1 ? WCM_OPTION_AUTH_SHAREDKEY : WCM_OPTION_AUTH_OPENSYSTEM;
}

static BOOL func_ov062_02162728(DWCACWork *work, u8 type, WCMWepDesc *wep) {
    DWCACConfigAp *config = work->config;

    switch (type) {
        case 2:
            config++;
        case 1:
            config++;
        case 0:
            wep->mode = config->wepMode;
            MI_CpuCopy8(config->wepKey[0], wep->key, sizeof(config->wepKey[0]));
            break;

        case DWC_AC_TYPE_USER_AOSS + 2:
            config++;
        case DWC_AC_TYPE_USER_AOSS + 1:
            config++;
        case DWC_AC_TYPE_USER_AOSS:
            wep->mode = WCM_WEPMODE_40;
            MI_CpuCopy8(config->aossWepKey[0], wep->key, sizeof(config->aossWepKey[0]));
            break;

        case DWC_AC_TYPE_USB:
            wep->mode = WCM_WEPMODE_104;
            func_ov062_02163e28(work->bss[work->foundIndex].ssid, wep->key);
            break;

        case DWC_AC_TYPE_SHOP:
            wep->mode = WCM_WEPMODE_104;
            func_ov062_02163d90(work->bss[work->foundIndex].ssid, wep->key);
            break;

        case DWC_AC_TYPE_FREESPOT:
        case DWC_AC_TYPE_WAYPORT:
            break;
    }
    return wep->mode != WCM_WEPMODE_NONE;
}
