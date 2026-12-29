#include <nitro.h>
#include <nitroWiFi.h>
#include <string.h>
#include <ac/dwc_ac_private.h>

static u8 DWCi_AC_StartConnect(DWCACWork *work);
static u8 DWCi_AC_UpdateConnect(DWCACWork *work);
static u8 DWCi_AC_GetFoundApType(DWCACWork *work);
static u32 DWCi_AC_GetPowerOption(DWCACWork *work);
static u32 DWCi_AC_GetAuthOption(DWCACWork *work);
static BOOL DWCi_AC_GetWepKey(DWCACWork *work, u8 type, WCMWepDesc *wep);

u8 DWCi_AC_ProcessConnect(void) {
    u8 phase = DWCi_AC_GetPhase();
    DWCACWork *work = DWCi_AC_GetWork(DWC_AC_WORK_MAIN);

    switch (phase) {
        case DWC_AC_PHASE_CONNECT_START:
            phase = DWCi_AC_StartConnect(work);
            break;
        case DWC_AC_PHASE_CONNECT:
            phase = DWCi_AC_UpdateConnect(work);
            break;
    }
    return phase;
}

static u8 DWCi_AC_StartConnect(DWCACWork *work) {
    WMBssDesc *bss = &work->bss[work->foundIndex];

    work->apType = DWCi_AC_GetFoundApType(work);
    MI_CpuClear8(&work->wep, sizeof(work->wep));

    if (DWCi_AC_GetWepKey(work, work->apType, &work->wep)) {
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

static u8 DWCi_AC_UpdateConnect(DWCACWork *work) {
    s32 wcmPhase = WCM_GetPhase();
    WMBssDesc *bss = &work->bss[work->foundIndex];

    if (wcmPhase == WCM_PHASE_IDLE) {
        u32 option = DWCi_AC_GetPowerOption(work);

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
        WCM_ConnectAsync(bss, &work->wep, option | DWCi_AC_GetAuthOption(work));
    } else if (wcmPhase == WCM_PHASE_DCF) {
        work->retryCount = 0;
        work->tick = OS_GetTick();
        return DWC_AC_PHASE_SOC_START;
    }
    return DWC_AC_PHASE_CONNECT;
}

static u8 DWCi_AC_GetFoundApType(DWCACWork *work) {
    WMBssDesc *bss = &work->bss[work->foundIndex];
    int type = 0;
    int i;
    int count;

    if (work->duplicate == 0) {
        count = 0;

        if (bss->ssidLength == WCM_ESSID_SIZE) {
            type = DWCi_AC_GetUsbOrShopType(bss);
            if (type > 0) {
                count++;
            } else {
                type = 0;
            }
        } else if (bss->ssidLength == 8) {
            type = DWCi_AC_GetFreespotType(bss);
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

static u32 DWCi_AC_GetPowerOption(DWCACWork *work) {
    return work->powerMode == 1 ? WCM_OPTION_POWER_ACTIVE : WCM_OPTION_POWER_SAVE;
}

static u32 DWCi_AC_GetAuthOption(DWCACWork *work) {
    return work->authMode == 1 ? WCM_OPTION_AUTH_SHAREDKEY : WCM_OPTION_AUTH_OPENSYSTEM;
}

static BOOL DWCi_AC_GetWepKey(DWCACWork *work, u8 type, WCMWepDesc *wep) {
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
            DWCi_AC_GetUsbWepKey(work->bss[work->foundIndex].ssid, wep->key);
            break;

        case DWC_AC_TYPE_SHOP:
            wep->mode = WCM_WEPMODE_104;
            DWCi_AC_GetShopWepKey(work->bss[work->foundIndex].ssid, wep->key);
            break;

        case DWC_AC_TYPE_FREESPOT:
        case DWC_AC_TYPE_WAYPORT:
            break;
    }
    return wep->mode != WCM_WEPMODE_NONE;
}
