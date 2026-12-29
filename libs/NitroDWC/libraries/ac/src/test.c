#include <nitro.h>
#include <nitroWiFi.h>
#include <ac/dwc_ac_private.h>
#include <auth/dwc_netcheck.h>

static const SOCConfig sAcDefaultSocConfig = {
    SOC_VENDOR_NINTENDO, SOC_VERSION, NULL, NULL, SOC_FLAG_DHCP, 0, 0, 0, 0, 0, 4096, 4096, 0, 0, 0, NULL, NULL, NULL,
    "NINTENDO-DS",       4,           0,    0,
};

static u8 DWCi_AC_StartSoc(DWCACWork *work);
static u8 DWCi_AC_WaitSoc(DWCACWork *work);
static u8 DWCi_AC_StartNetcheck(void);
static u8 DWCi_AC_WaitNetcheck(DWCACWork *work);
static u8 DWCi_AC_EndTest(DWCACWork *work);
static u8 DWCi_AC_CleanupSoc(void);
static void DWCi_AC_SetSocConfig(DWCACControl *control, DWCACWork *work, SOCConfig *config);
static u32 DWCi_AC_ConvertAddress(const u8 *address);
static u32 DWCi_AC_ConvertNetmask(int bits);
static void DWCi_AC_SetResolver(DWCACWork *work);

u8 DWCi_AC_ProcessTest(void) {
    u8 phase = DWCi_AC_GetPhase();
    DWCACWork *work = DWCi_AC_GetWork(DWC_AC_WORK_MAIN);

    if (WCM_GetPhase() == WCM_PHASE_DCF) {
        switch (phase) {
            case DWC_AC_PHASE_SOC_START:
                phase = DWCi_AC_StartSoc(work);
                break;
            case DWC_AC_PHASE_SOC_WAIT:
                phase = DWCi_AC_WaitSoc(work);
                break;
            case DWC_AC_PHASE_NETCHECK_START:
                phase = DWCi_AC_StartNetcheck();
                break;
            case DWC_AC_PHASE_NETCHECK_WAIT:
                phase = DWCi_AC_WaitNetcheck(work);
                break;
            case DWC_AC_PHASE_TEST_END:
                phase = DWCi_AC_EndTest(work);
                break;
            case DWC_AC_PHASE_SOC_CLEANUP:
                phase = DWCi_AC_CleanupSoc();
                break;
        }
    } else {
        switch (phase) {
            case DWC_AC_PHASE_TEST_END:
                phase = DWCi_AC_EndTest(work);
                break;
            case DWC_AC_PHASE_SOC_CLEANUP:
                phase = DWCi_AC_CleanupSoc();
                break;
            case DWC_AC_PHASE_NETCHECK_WAIT:
                DWC_Netcheck_Abort();
                DWC_Netcheck_Destroy();
            default:
                work->found[work->foundIndex].result = DWC_AC_FOUND_CLOSED;
                phase = DWC_AC_PHASE_SOC_CLEANUP;
                break;
        }
    }
    return phase;
}

static u8 DWCi_AC_StartSoc(DWCACWork *work) {
    DWCACControl *control = DWCi_AC_GetWork(DWC_AC_WORK_CONTROL);
    SOCConfig *config = DWCi_AC_GetWork(DWC_AC_WORK_SOC);

    DWCi_AC_SetSocConfig(control, work, config);
    SOCLiYieldWait = 4;
    if (SOC_Startup(config) == 0) {
        return DWC_AC_PHASE_SOC_WAIT;
    }
    DWCi_AC_SetError(2);
    return DWC_AC_PHASE_CLOSE;
}

static u8 DWCi_AC_WaitSoc(DWCACWork *work) {
    if (SOC_GetHostID() != 0) {
        DWCi_AC_SetResolver(work);
        if (work->skipNetCheck == TRUE) {
            return DWC_AC_PHASE_TEST_END;
        }
        return DWC_AC_PHASE_NETCHECK_START;
    }
    if (OS_TicksToSeconds(OS_GetTick() - work->tick) < 10) {
        return DWC_AC_PHASE_SOC_WAIT;
    }
    work->found[work->foundIndex].result = DWC_AC_FOUND_NO_ANSWER;
    return DWC_AC_PHASE_SOC_CLEANUP;
}

static u8 DWCi_AC_StartNetcheck(void) {
    if (DWC_Netcheck_Create(DWCi_AC_GetWork(DWC_AC_WORK_NETCHECK)) == DWCNETCHECK_E_NOERR) {
        return DWC_AC_PHASE_NETCHECK_WAIT;
    }
    DWCi_AC_SetError(3);
    return DWC_AC_PHASE_CLOSE;
}

static u8 DWCi_AC_WaitNetcheck(DWCACWork *work) {
    DWCACControl *control = DWCi_AC_GetWork(DWC_AC_WORK_CONTROL);
    DWCNetcheckError error = DWC_Netcheck_GetError();

    if (error != DWCNETCHECK_E_NOERR) {
        if (control->apType == DWCi_AC_ConvertApType(work->apType)) {
            control->netcheckResult = DWC_Netcheck_GetReturnCode();
        }
        DWC_Netcheck_Destroy();
        if (error == DWCNETCHECK_E_NETAVAIL) {
            return DWC_AC_PHASE_TEST_END;
        }
        work->found[work->foundIndex].result = DWC_AC_FOUND_NO_ANSWER;
        return DWC_AC_PHASE_SOC_CLEANUP;
    }
    return DWC_AC_PHASE_NETCHECK_WAIT;
}

static u8 DWCi_AC_EndTest(DWCACWork *work) {
    DWCi_AC_SetResultAp(work->apType);
    return DWC_AC_PHASE_COMPLETE;
}

static u8 DWCi_AC_CleanupSoc(void) {
    int result;

    if (SOCL_CalmDown() != 0) {
        return DWC_AC_PHASE_SOC_CLEANUP;
    }
    result = SOC_Cleanup();
    if (result == 0 || result == SOC_ENETRESET) {
        return DWC_AC_PHASE_RETRY;
    }
    return DWC_AC_PHASE_SOC_CLEANUP;
}

static void DWCi_AC_SetSocConfig(DWCACControl *control, DWCACWork *work, SOCConfig *config) {
    DWCACConfigAp *ap;

    MI_CpuCopy8(&sAcDefaultSocConfig, config, sizeof(SOCConfig));
    config->alloc = control->alloc;
    config->free = control->free;

    if (work->apType >= DWC_AC_TYPE_USB) {
        return;
    }
    ap = &work->config[DWCi_AC_ConvertApType(work->apType)];
    if (ap->address[0] != 0) {
        config->flag = 0;
        config->addr.addr = DWCi_AC_ConvertAddress(ap->address);
        config->netmask.addr = DWCi_AC_ConvertNetmask(ap->netmaskBits);
        config->router.addr = DWCi_AC_ConvertAddress(ap->router);
        config->dns1.addr = DWCi_AC_ConvertAddress(ap->dns1);
        config->dns2.addr = DWCi_AC_ConvertAddress(ap->dns2);
    } else {
        config->flag = SOC_FLAG_DHCP;
        config->addr.addr = 0;
        config->netmask.addr = 0;
        config->router.addr = 0;
        config->dns1.addr = 0;
        config->dns2.addr = 0;
    }
}

static u32 DWCi_AC_ConvertAddress(const u8 *address) {
    u32 result = 0;

    result |= address[0] << 24;
    result |= address[1] << 16;
    result |= address[2] << 8;
    result |= address[3];
    return SOC_HtoNl(result);
}

static u32 DWCi_AC_ConvertNetmask(int bits) {
    u32 mask = 0xffffffff;
    int i;

    for (i = 0; i < 32 - bits; i++) {
        mask <<= 1;
    }
    return SOC_HtoNl(mask);
}

static void DWCi_AC_SetResolver(DWCACWork *work) {
    DWCACConfigAp *config;
    SOCInAddr dns1;
    SOCInAddr dns2;
    int sum;

    if (work->apType < DWC_AC_TYPE_USB) {
        config = &work->config[DWCi_AC_ConvertApType(work->apType)];
    } else {
        return;
    }
    sum = config->dns1[0] + config->dns1[1] + config->dns1[2] + config->dns1[3];
    if (config->address[0] != 0) {
        return;
    }
    if (sum == 0) {
        return;
    }
    dns1.addr = DWCi_AC_ConvertAddress(config->dns1);
    dns2.addr = DWCi_AC_ConvertAddress(config->dns2);
    SOC_SetResolver(&dns1, &dns2);
}
