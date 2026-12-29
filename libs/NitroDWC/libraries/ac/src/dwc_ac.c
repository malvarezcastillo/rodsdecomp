#include <nitro.h>
#include <nitroWiFi.h>
#include <string.h>
#include <ac/dwc_ac.h>
#include <ac/dwc_ac_private.h>
#include <bm/dwc_bm_init.h>

extern u8 *WCM_GetApEssid(u16 *length);

static DWCACControl *data_ov062_021cf5ac = NULL;
static DWCNetcheckParam *data_ov062_021cf5a8 = NULL;
static SOCConfig *data_ov062_021cf5a4 = NULL;
static u8 *data_ov062_021cf5a0 = NULL;
static DWCACWork *data_ov062_021cf5b0 = NULL;

BOOL DWC_AC_Create(DWCACConfig *config) {
    DWCACControl *control;
    DWCACWork *work;
    DWCNetcheckParam *netcheck;
    s32 result;

    data_ov062_021cf5ac = config->alloc(DWC_AC_WORK_CONTROL, sizeof(DWCACControl));
    MI_CpuClear32(data_ov062_021cf5ac, sizeof(DWCACControl));

    control = data_ov062_021cf5ac;
    control->alloc = config->alloc;
    control->free = config->free;
    control->phase = DWC_AC_PHASE_STARTUP;
    control->lastPhase = DWC_AC_PHASE_STARTUP;
    control->allocated = DWC_AC_WORK_CONTROL;

    data_ov062_021cf5b0 = func_ov062_02161870(DWC_AC_WORK_MAIN, sizeof(DWCACWork));
    data_ov062_021cf5a0 = func_ov062_02161870(DWC_AC_WORK_WCM, WCM_WORK_SIZE);
    data_ov062_021cf5a4 = func_ov062_02161870(DWC_AC_WORK_SOC, sizeof(SOCConfig));
    data_ov062_021cf5a8 = func_ov062_02161870(DWC_AC_WORK_NETCHECK, sizeof(DWCNetcheckParam));

    MI_CpuClear32(data_ov062_021cf5b0, sizeof(DWCACWork));
    MI_CpuClear32(data_ov062_021cf5a0, WCM_WORK_SIZE);
    MI_CpuClear32(data_ov062_021cf5a4, sizeof(SOCConfig));
    MI_CpuClear32(data_ov062_021cf5a8, sizeof(DWCNetcheckParam));

    work = data_ov062_021cf5b0;
    work->dmaNo = config->dmaNo;
    work->powerMode = config->powerMode;

    netcheck = data_ov062_021cf5a8;
    netcheck->alloc = (DWCAuthAlloc)config->alloc;
    netcheck->free = (DWCAuthFree)config->free;
    netcheck->bmworkarea = NULL;

    work->connectType = config->option.connectType;
    work->skipNetCheck = config->option.skipNetCheck;

    DWCi_BM_GetApInfo(work);

    result = WCM_Init(data_ov062_021cf5a0, WCM_WORK_SIZE);
    if (result == WCM_RESULT_FAILURE || result > WCM_RESULT_REJECT) {
        func_ov062_02161914();
        return FALSE;
    }
    return TRUE;
}

int DWC_AC_Process(void) {
    u8 phase = func_ov062_02161af0();
    int result;

    if (phase == DWC_AC_PHASE_STARTUP) {
        phase = func_ov062_02163814();
    } else if (phase < DWC_AC_PHASE_CONNECT_START) {
        OSIntrMode enabled = OS_DisableInterrupts();
        phase = func_ov062_02163044();
        func_ov062_02161a90(phase);
        OS_RestoreInterrupts(enabled);
    } else if (phase < DWC_AC_PHASE_RETRY) {
        phase = func_ov062_021622dc();
    } else if (phase < DWC_AC_PHASE_SOC_START) {
        phase = func_ov062_02162f68();
    } else if (phase < DWC_AC_PHASE_COMPLETE) {
        phase = func_ov062_0216389c();
    } else if (phase == DWC_AC_PHASE_CLOSE) {
        phase = func_ov062_02162974();
    }

    func_ov062_02161a90(phase);

    if (phase == DWC_AC_PHASE_COMPLETE) {
        result = func_ov062_02161c34();
        func_ov062_02161bfc();
        return result;
    }
    if (phase == DWC_AC_PHASE_ERROR) {
        func_ov062_02161bfc();
        return -1;
    }
    return 0;
}

int DWC_AC_GetStatus(void) {
    u8 phase = func_ov062_02161af0();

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
    return func_ov062_02162998();
}

u8 DWC_AC_GetApType(void) {
    u8 type = DWC_AC_AP_TYPE_FALSE;
    u8 phase = func_ov062_02161af0();

    if (phase >= DWC_AC_PHASE_SOC_START && phase <= DWC_AC_PHASE_COMPLETE) {
        type = data_ov062_021cf5ac->resultApType;
    }
    return type;
}

BOOL DWC_AC_GetApSpotInfo(u8 *apSpotInfo) {
    BOOL result = FALSE;
    u8 phase = func_ov062_02161af0();

    if (phase >= DWC_AC_PHASE_SOC_START && phase <= DWC_AC_PHASE_COMPLETE) {
        if (data_ov062_021cf5ac->resultApType == DWC_AC_AP_TYPE_SHOP ||
            data_ov062_021cf5ac->resultApType == DWC_AC_AP_TYPE_NINTENDOSPOT) {
            MI_CpuCopy8(data_ov062_021cf5ac->apSpotInfo, apSpotInfo, sizeof(data_ov062_021cf5ac->apSpotInfo));
            result = TRUE;
        }
    }
    return result;
}

BOOL DWC_AC_Destroy(void) {
    u8 phase = func_ov062_02161af0();

    if (phase == DWC_AC_PHASE_NULL || phase == DWC_AC_PHASE_ERROR) {
        func_ov062_02161914();
        return TRUE;
    }
    func_ov062_02162814(&phase);
    func_ov062_02161a90(phase);
    return FALSE;
}

void DWC_AC_SetSpecifyApEx(const void *ssid, const void *wep, int wepMode, const char *apSpotInfo, int overrideType) {
    DWCACControl *control = func_ov062_02161a38(DWC_AC_WORK_CONTROL);

    if (apSpotInfo != NULL) {
        MI_CpuCopy8(apSpotInfo, control->apSpotInfo, sizeof(control->apSpotInfo));
    } else {
        MI_CpuClear8(control->apSpotInfo, sizeof(control->apSpotInfo));
    }
    control->overrideApType = overrideType;
    DWC_AC_SetSpecifyAp(ssid, wep, wepMode);
}

void DWC_AC_SetSpecifyAp(const void *ssid, const void *wep, int wepMode) {
    DWCACWork *work = func_ov062_02161a38(DWC_AC_WORK_MAIN);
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

void func_ov062_02161844(int index, const void *config) {
    DWCACWork *work = func_ov062_02161a38(DWC_AC_WORK_MAIN);

    MI_CpuCopy32(config, &work->config[index], 0xf0);
}

void *func_ov062_02161870(u32 name, u32 size) {
    DWCACControl *control = func_ov062_02161a38(DWC_AC_WORK_CONTROL);

    if (control->allocated & name) {
        return NULL;
    }
    control->allocated |= name;
    return control->alloc(name, size);
}

void func_ov062_021618b0(u32 name, void *ptr, u32 size) {
    DWCACControl *control = func_ov062_02161a38(DWC_AC_WORK_CONTROL);

    if (control == NULL) {
        return;
    }
    if (control->allocated & name) {
        control->allocated &= ~name;
        control->free(name, ptr, size);
        if (name == DWC_AC_WORK_CONTROL) {
            data_ov062_021cf5ac = NULL;
        }
    }
}

void func_ov062_02161914(void) {
    DWCACControl *control = func_ov062_02161a38(DWC_AC_WORK_CONTROL);
    void *work;

    if (control == NULL) {
        return;
    }
    if (control->allocated & DWC_AC_WORK_MAIN) {
        work = func_ov062_02161a38(DWC_AC_WORK_MAIN);
        control->allocated &= ~DWC_AC_WORK_MAIN;
        control->free(DWC_AC_WORK_MAIN, work, sizeof(DWCACWork));
    }
    if (control->allocated & DWC_AC_WORK_NETCHECK) {
        work = func_ov062_02161a38(DWC_AC_WORK_NETCHECK);
        control->allocated &= ~DWC_AC_WORK_NETCHECK;
        control->free(DWC_AC_WORK_NETCHECK, work, sizeof(DWCNetcheckParam));
    }
    if (control->allocated & DWC_AC_WORK_SOC) {
        work = func_ov062_02161a38(DWC_AC_WORK_SOC);
        control->allocated &= ~DWC_AC_WORK_SOC;
        control->free(DWC_AC_WORK_SOC, work, sizeof(SOCConfig));
    }
    if (control->allocated & DWC_AC_WORK_WCM) {
        work = func_ov062_02161a38(DWC_AC_WORK_WCM);
        control->allocated &= ~DWC_AC_WORK_WCM;
        control->free(DWC_AC_WORK_WCM, work, WCM_WORK_SIZE);
    }
    if (control->allocated & DWC_AC_WORK_CONTROL) {
        control->allocated &= ~DWC_AC_WORK_CONTROL;
        control->free(DWC_AC_WORK_CONTROL, control, sizeof(DWCACControl));
        data_ov062_021cf5ac = NULL;
    }
}

void *func_ov062_02161a38(u32 name) {
    if (name & DWC_AC_WORK_CONTROL) {
        return data_ov062_021cf5ac;
    }
    if (name & DWC_AC_WORK_WCM) {
        return data_ov062_021cf5a0;
    }
    if (name & DWC_AC_WORK_SOC) {
        return data_ov062_021cf5a4;
    }
    if (name & DWC_AC_WORK_NETCHECK) {
        return data_ov062_021cf5a8;
    }
    if (name & DWC_AC_WORK_MAIN) {
        return data_ov062_021cf5b0;
    }
    return NULL;
}

void func_ov062_02161a90(u8 phase) {
    DWCACControl *control = func_ov062_02161a38(DWC_AC_WORK_CONTROL);
    DWCACWork *work = func_ov062_02161a38(DWC_AC_WORK_MAIN);

    control->phase = phase;
    if (phase >= DWC_AC_PHASE_COMPLETE) {
        return;
    }
    if (phase > control->lastPhase) {
        control->lastPhase = phase;
        if (phase > DWC_AC_PHASE_CONNECT_START) {
            control->apType = func_ov062_02161bec(work->apType);
            control->foundResult = work->found[work->foundIndex].result;
        }
    }
}

u8 func_ov062_02161af0(void) {
    if (data_ov062_021cf5ac != NULL) {
        return data_ov062_021cf5ac->phase;
    }
    return DWC_AC_PHASE_NULL;
}

void func_ov062_02161b0c(int error) {
    DWCACControl *control = func_ov062_02161a38(DWC_AC_WORK_CONTROL);

    control->error = error;
    control->closePhase = func_ov062_02161af0();
}

int func_ov062_02161b30(void) {
    return data_ov062_021cf5ac->error;
}

void func_ov062_02161b44(u8 type) {
    u8 *essid;
    int i;

    data_ov062_021cf5ac->resultApType =
        data_ov062_021cf5ac->overrideApType ? data_ov062_021cf5ac->overrideApType : func_ov062_02161bec(type);

    essid = WCM_GetApEssid(NULL);
    if (essid != NULL) {
        DC_InvalidateRange(essid, WCM_ESSID_SIZE);
        func_ov062_02163db8(essid, data_ov062_021cf5ac->apSpotInfo);
    }

    for (i = 0; i < 10; i++) {
        if (data_ov062_021cf5ac->apSpotInfo[i] < 0x20 || data_ov062_021cf5ac->apSpotInfo[i] > 0x7e) {
            MI_CpuClear8(data_ov062_021cf5ac->apSpotInfo, sizeof(data_ov062_021cf5ac->apSpotInfo));
            break;
        }
    }
}

u8 func_ov062_02161bec(u8 type) {
    if (type > 2) {
        type -= DWC_AC_TYPE_USER_AOSS;
    }
    return type;
}

void func_ov062_02161bfc(void) {
    func_ov062_021618b0(DWC_AC_WORK_NETCHECK, data_ov062_021cf5a8, sizeof(DWCNetcheckParam));
    func_ov062_021618b0(DWC_AC_WORK_MAIN, data_ov062_021cf5b0, sizeof(DWCACWork));
}

int func_ov062_02161c34(void) {
    DWCACWork *work = data_ov062_021cf5b0;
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
