#include <nitro.h>
#include <nitroWiFi.h>
#include <string.h>
#include <ac/dwc_ac.h>
#include <ac/dwc_ac_private.h>
#include <bm/dwc_bm_init.h>

extern u8 *WCM_GetApEssid(u16 *length);

static DWCACControl *sAcControl = NULL;
static DWCNetcheckParam *sAcNetcheckParam = NULL;
static SOCConfig *sAcSocConfig = NULL;
static u8 *sAcWcmWork = NULL;
static DWCACWork *sAcWork = NULL;

BOOL DWC_AC_Create(DWCACConfig *config) {
    DWCACControl *control;
    DWCACWork *work;
    DWCNetcheckParam *netcheck;
    s32 result;

    sAcControl = config->alloc(DWC_AC_WORK_CONTROL, sizeof(DWCACControl));
    MI_CpuClear32(sAcControl, sizeof(DWCACControl));

    control = sAcControl;
    control->alloc = config->alloc;
    control->free = config->free;
    control->phase = DWC_AC_PHASE_STARTUP;
    control->lastPhase = DWC_AC_PHASE_STARTUP;
    control->allocated = DWC_AC_WORK_CONTROL;

    sAcWork = DWCi_AC_AllocWork(DWC_AC_WORK_MAIN, sizeof(DWCACWork));
    sAcWcmWork = DWCi_AC_AllocWork(DWC_AC_WORK_WCM, WCM_WORK_SIZE);
    sAcSocConfig = DWCi_AC_AllocWork(DWC_AC_WORK_SOC, sizeof(SOCConfig));
    sAcNetcheckParam = DWCi_AC_AllocWork(DWC_AC_WORK_NETCHECK, sizeof(DWCNetcheckParam));

    MI_CpuClear32(sAcWork, sizeof(DWCACWork));
    MI_CpuClear32(sAcWcmWork, WCM_WORK_SIZE);
    MI_CpuClear32(sAcSocConfig, sizeof(SOCConfig));
    MI_CpuClear32(sAcNetcheckParam, sizeof(DWCNetcheckParam));

    work = sAcWork;
    work->dmaNo = config->dmaNo;
    work->powerMode = config->powerMode;

    netcheck = sAcNetcheckParam;
    netcheck->alloc = (DWCAuthAlloc)config->alloc;
    netcheck->free = (DWCAuthFree)config->free;
    netcheck->bmworkarea = NULL;

    work->connectType = config->option.connectType;
    work->skipNetCheck = config->option.skipNetCheck;

    DWCi_BM_GetApInfo(work);

    result = WCM_Init(sAcWcmWork, WCM_WORK_SIZE);
    if (result == WCM_RESULT_FAILURE || result > WCM_RESULT_REJECT) {
        DWCi_AC_FreeAllWork();
        return FALSE;
    }
    return TRUE;
}

int DWC_AC_Process(void) {
    u8 phase = DWCi_AC_GetPhase();
    int result;

    if (phase == DWC_AC_PHASE_STARTUP) {
        phase = DWCi_AC_ProcessStartup();
    } else if (phase < DWC_AC_PHASE_CONNECT_START) {
        OSIntrMode enabled = OS_DisableInterrupts();
        phase = DWCi_AC_ProcessSearch();
        DWCi_AC_SetPhase(phase);
        OS_RestoreInterrupts(enabled);
    } else if (phase < DWC_AC_PHASE_RETRY) {
        phase = DWCi_AC_ProcessConnect();
    } else if (phase < DWC_AC_PHASE_SOC_START) {
        phase = DWCi_AC_ProcessRetry();
    } else if (phase < DWC_AC_PHASE_COMPLETE) {
        phase = DWCi_AC_ProcessTest();
    } else if (phase == DWC_AC_PHASE_CLOSE) {
        phase = DWCi_AC_ProcessClose();
    }

    DWCi_AC_SetPhase(phase);

    if (phase == DWC_AC_PHASE_COMPLETE) {
        result = DWCi_AC_GetCompleteResult();
        DWCi_AC_FreeConnectWork();
        return result;
    }
    if (phase == DWC_AC_PHASE_ERROR) {
        DWCi_AC_FreeConnectWork();
        return -1;
    }
    return 0;
}

int DWC_AC_GetStatus(void) {
    u8 phase = DWCi_AC_GetPhase();

    if (phase <= DWC_AC_PHASE_STARTUP) {
        return DWC_AC_STATE_NULL;
    }
    if (phase < DWC_AC_PHASE_CONNECT_START) {
        return DWC_AC_STATE_SEARCH;
    }
    if (phase == DWC_AC_PHASE_RETRY) {
        return DWC_AC_STATE_RETRY;
    }
    if (phase < DWC_AC_PHASE_SOC_START) {
        return DWC_AC_STATE_CONNECT;
    }
    if (phase == DWC_AC_PHASE_SOC_CLEANUP) {
        return DWC_AC_STATE_RETRY;
    }
    if (phase < DWC_AC_PHASE_COMPLETE) {
        return DWC_AC_STATE_TEST;
    }
    if (phase == DWC_AC_PHASE_COMPLETE) {
        return DWC_AC_STATE_COMPLETE;
    }
    if (phase == DWC_AC_PHASE_CLOSE) {
        return DWC_AC_STATE_RETRY;
    }
    return DWCi_AC_GetErrorStatus();
}

u8 DWC_AC_GetApType(void) {
    u8 type = DWC_AC_AP_TYPE_FALSE;
    u8 phase = DWCi_AC_GetPhase();

    if (phase >= DWC_AC_PHASE_SOC_START && phase <= DWC_AC_PHASE_COMPLETE) {
        type = sAcControl->resultApType;
    }
    return type;
}

BOOL DWC_AC_GetApSpotInfo(u8 *apSpotInfo) {
    BOOL result = FALSE;
    u8 phase = DWCi_AC_GetPhase();

    if (phase >= DWC_AC_PHASE_SOC_START && phase <= DWC_AC_PHASE_COMPLETE) {
        if (sAcControl->resultApType == DWC_AC_AP_TYPE_SHOP ||
            sAcControl->resultApType == DWC_AC_AP_TYPE_NINTENDOSPOT) {
            MI_CpuCopy8(sAcControl->apSpotInfo, apSpotInfo, sizeof(sAcControl->apSpotInfo));
            result = TRUE;
        }
    }
    return result;
}

BOOL DWC_AC_Destroy(void) {
    u8 phase = DWCi_AC_GetPhase();

    if (phase == DWC_AC_PHASE_NULL || phase == DWC_AC_PHASE_ERROR) {
        DWCi_AC_FreeAllWork();
        return TRUE;
    }
    DWCi_AC_UpdateClose(&phase);
    DWCi_AC_SetPhase(phase);
    return FALSE;
}

void DWC_AC_SetSpecifyApEx(const void *ssid, const void *wep, int wepMode, const char *apSpotInfo, int overrideType) {
    DWCACControl *control = DWCi_AC_GetWork(DWC_AC_WORK_CONTROL);

    if (apSpotInfo != NULL) {
        MI_CpuCopy8(apSpotInfo, control->apSpotInfo, sizeof(control->apSpotInfo));
    } else {
        MI_CpuClear8(control->apSpotInfo, sizeof(control->apSpotInfo));
    }
    control->overrideApType = overrideType;
    DWC_AC_SetSpecifyAp(ssid, wep, wepMode);
}

void DWC_AC_SetSpecifyAp(const void *ssid, const void *wep, int wepMode) {
    DWCACWork *work = DWCi_AC_GetWork(DWC_AC_WORK_MAIN);
    int i;
    int length;
    const u8 *src = ssid;

    work->connectType = 1;
    MI_CpuClear8(&work->config[0], 0xf0);

    for (i = 0; i < WCM_ESSID_SIZE; i++) {
        if (src[i] == 0) {
            break;
        }
        work->config[0].ssid[i] = src[i];
    }

    if (wep == NULL || wepMode == 0) {
        work->config[0].wepMode = 0;
        return;
    }

    if (wepMode == 1) {
        length = 5;
    } else if (wepMode == 2) {
        length = 13;
    } else {
        length = 16;
    }
    MI_CpuCopy8(wep, work->config[0].wepKey, length);
    work->config[0].wepMode = (u8)wepMode;
}

void DWCi_AC_SetConfig(int index, const void *config) {
    DWCACWork *work = DWCi_AC_GetWork(DWC_AC_WORK_MAIN);

    MI_CpuCopy32(config, &work->config[index], 0xf0);
}

void *DWCi_AC_AllocWork(u32 name, u32 size) {
    DWCACControl *control = DWCi_AC_GetWork(DWC_AC_WORK_CONTROL);

    if (control->allocated & name) {
        return NULL;
    }
    control->allocated |= name;
    return control->alloc(name, size);
}

void DWCi_AC_FreeWork(u32 name, void *ptr, u32 size) {
    DWCACControl *control = DWCi_AC_GetWork(DWC_AC_WORK_CONTROL);

    if (control == NULL) {
        return;
    }
    if (control->allocated & name) {
        control->allocated &= ~name;
        control->free(name, ptr, size);
        if (name == DWC_AC_WORK_CONTROL) {
            sAcControl = NULL;
        }
    }
}

void DWCi_AC_FreeAllWork(void) {
    DWCACControl *control = DWCi_AC_GetWork(DWC_AC_WORK_CONTROL);
    void *work;

    if (control == NULL) {
        return;
    }
    if (control->allocated & DWC_AC_WORK_MAIN) {
        work = DWCi_AC_GetWork(DWC_AC_WORK_MAIN);
        control->allocated &= ~DWC_AC_WORK_MAIN;
        control->free(DWC_AC_WORK_MAIN, work, sizeof(DWCACWork));
    }
    if (control->allocated & DWC_AC_WORK_NETCHECK) {
        work = DWCi_AC_GetWork(DWC_AC_WORK_NETCHECK);
        control->allocated &= ~DWC_AC_WORK_NETCHECK;
        control->free(DWC_AC_WORK_NETCHECK, work, sizeof(DWCNetcheckParam));
    }
    if (control->allocated & DWC_AC_WORK_SOC) {
        work = DWCi_AC_GetWork(DWC_AC_WORK_SOC);
        control->allocated &= ~DWC_AC_WORK_SOC;
        control->free(DWC_AC_WORK_SOC, work, sizeof(SOCConfig));
    }
    if (control->allocated & DWC_AC_WORK_WCM) {
        work = DWCi_AC_GetWork(DWC_AC_WORK_WCM);
        control->allocated &= ~DWC_AC_WORK_WCM;
        control->free(DWC_AC_WORK_WCM, work, WCM_WORK_SIZE);
    }
    if (control->allocated & DWC_AC_WORK_CONTROL) {
        control->allocated &= ~DWC_AC_WORK_CONTROL;
        control->free(DWC_AC_WORK_CONTROL, control, sizeof(DWCACControl));
        sAcControl = NULL;
    }
}

void *DWCi_AC_GetWork(u32 name) {
    if (name & DWC_AC_WORK_CONTROL) {
        return sAcControl;
    }
    if (name & DWC_AC_WORK_WCM) {
        return sAcWcmWork;
    }
    if (name & DWC_AC_WORK_SOC) {
        return sAcSocConfig;
    }
    if (name & DWC_AC_WORK_NETCHECK) {
        return sAcNetcheckParam;
    }
    if (name & DWC_AC_WORK_MAIN) {
        return sAcWork;
    }
    return NULL;
}

void DWCi_AC_SetPhase(u8 phase) {
    DWCACControl *control = DWCi_AC_GetWork(DWC_AC_WORK_CONTROL);
    DWCACWork *work = DWCi_AC_GetWork(DWC_AC_WORK_MAIN);

    control->phase = phase;
    if (phase >= DWC_AC_PHASE_COMPLETE) {
        return;
    }
    if (phase > control->lastPhase) {
        control->lastPhase = phase;
        if (phase > DWC_AC_PHASE_CONNECT_START) {
            control->apType = DWCi_AC_ConvertApType(work->apType);
            control->foundResult = work->found[work->foundIndex].result;
        }
    }
}

u8 DWCi_AC_GetPhase(void) {
    if (sAcControl != NULL) {
        return sAcControl->phase;
    }
    return DWC_AC_PHASE_NULL;
}

void DWCi_AC_SetError(int error) {
    DWCACControl *control = DWCi_AC_GetWork(DWC_AC_WORK_CONTROL);

    control->error = error;
    control->closePhase = DWCi_AC_GetPhase();
}

int DWCi_AC_GetError(void) {
    return sAcControl->error;
}

void DWCi_AC_SetResultAp(u8 type) {
    u8 *essid;
    int i;

    sAcControl->resultApType = sAcControl->overrideApType ? sAcControl->overrideApType : DWCi_AC_ConvertApType(type);

    essid = WCM_GetApEssid(NULL);
    if (essid != NULL) {
        DC_InvalidateRange(essid, WCM_ESSID_SIZE);
        DWCi_AC_GetShopApSpotInfo(essid, sAcControl->apSpotInfo);
    }

    for (i = 0; i < 10; i++) {
        if (sAcControl->apSpotInfo[i] < 0x20 || sAcControl->apSpotInfo[i] > 0x7e) {
            MI_CpuClear8(sAcControl->apSpotInfo, sizeof(sAcControl->apSpotInfo));
            break;
        }
    }
}

u8 DWCi_AC_ConvertApType(u8 type) {
    if (type > 2) {
        type -= DWC_AC_TYPE_USER_AOSS;
    }
    return type;
}

void DWCi_AC_FreeConnectWork(void) {
    DWCi_AC_FreeWork(DWC_AC_WORK_NETCHECK, sAcNetcheckParam, sizeof(DWCNetcheckParam));
    DWCi_AC_FreeWork(DWC_AC_WORK_MAIN, sAcWork, sizeof(DWCACWork));
}

int DWCi_AC_GetCompleteResult(void) {
    DWCACWork *work = sAcWork;
    u8 i;
    u8 index = work->foundIndex;
    char *bssid = (char *)work->bss[index].bssid;

    if (work->apType >= DWC_AC_TYPE_USB) {
        return 1;
    }
    for (i = 0; i < work->foundNum; i++) {
        if (i != index && work->found[i].type < DWC_AC_TYPE_USB) {
            if (strncmp(bssid, (char *)work->bss[i].bssid, work->bss[i].ssidLength) == 0) {
                return 2;
            }
        }
    }
    return 1;
}
