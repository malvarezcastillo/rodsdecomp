#include <nitro.h>
#include <nitroWiFi.h>
#include <ac/dwc_ac_private.h>
#include <auth/dwc_netcheck.h>

static const SOCConfig data_ov062_021c6700 = {
    SOC_VENDOR_NINTENDO,
    SOC_VERSION,
    NULL,
    NULL,
    SOC_FLAG_DHCP,
    0,
    0,
    0,
    0,
    0,
    4096,
    4096,
    0,
    0,
    0,
    NULL,
    NULL,
    NULL,
    "NINTENDO-DS",
    4,
    0,
    0,
};

static u8 func_ov062_02163998(DWCACWork *work);
static u8 func_ov062_021639fc(DWCACWork *work);
static u8 func_ov062_02163a8c(void);
static u8 func_ov062_02163ab8(DWCACWork *work);
static u8 func_ov062_02163b24(DWCACWork *work);
static u8 func_ov062_02163b38(void);
static void func_ov062_02163b68(DWCACControl *control, DWCACWork *work, SOCConfig *config);
static u32 func_ov062_02163c28(const u8 *address);
static u32 func_ov062_02163c7c(int bits);
static void func_ov062_02163cd0(DWCACWork *work);

u8 func_ov062_0216389c(void) {
    u8 phase = func_ov062_02161af0();
    DWCACWork *work = func_ov062_02161a38(DWC_AC_WORK_MAIN);

    if (WCM_GetPhase() == WCM_PHASE_DCF) {
        switch (phase) {
            case DWC_AC_PHASE_SOC_START:
                phase = func_ov062_02163998(work);
                break;
            case DWC_AC_PHASE_SOC_WAIT:
                phase = func_ov062_021639fc(work);
                break;
            case DWC_AC_PHASE_NETCHECK_START:
                phase = func_ov062_02163a8c();
                break;
            case DWC_AC_PHASE_NETCHECK_WAIT:
                phase = func_ov062_02163ab8(work);
                break;
            case DWC_AC_PHASE_TEST_END:
                phase = func_ov062_02163b24(work);
                break;
            case DWC_AC_PHASE_SOC_CLEANUP:
                phase = func_ov062_02163b38();
                break;
        }
    } else {
        switch (phase) {
            case DWC_AC_PHASE_TEST_END:
                phase = func_ov062_02163b24(work);
                break;
            case DWC_AC_PHASE_SOC_CLEANUP:
                phase = func_ov062_02163b38();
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

static u8 func_ov062_02163998(DWCACWork *work) {
    DWCACControl *control = func_ov062_02161a38(DWC_AC_WORK_CONTROL);
    SOCConfig *config = func_ov062_02161a38(DWC_AC_WORK_SOC);

    func_ov062_02163b68(control, work, config);
    SOCLiYieldWait = 4;
    if (SOC_Startup(config) == 0) {
        return DWC_AC_PHASE_SOC_WAIT;
    }
    func_ov062_02161b0c(2);
    return DWC_AC_PHASE_CLOSE;
}

static u8 func_ov062_021639fc(DWCACWork *work) {
    if (SOC_GetHostID() != 0) {
        func_ov062_02163cd0(work);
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

static u8 func_ov062_02163a8c(void) {
    if (DWC_Netcheck_Create(func_ov062_02161a38(DWC_AC_WORK_NETCHECK)) == DWCNETCHECK_E_NOERR) {
        return DWC_AC_PHASE_NETCHECK_WAIT;
    }
    func_ov062_02161b0c(3);
    return DWC_AC_PHASE_CLOSE;
}

static u8 func_ov062_02163ab8(DWCACWork *work) {
    DWCACControl *control = func_ov062_02161a38(DWC_AC_WORK_CONTROL);
    DWCNetcheckError error = DWC_Netcheck_GetError();

    if (error != DWCNETCHECK_E_NOERR) {
        if (control->apType == func_ov062_02161bec(work->apType)) {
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

static u8 func_ov062_02163b24(DWCACWork *work) {
    func_ov062_02161b44(work->apType);
    return DWC_AC_PHASE_COMPLETE;
}

static u8 func_ov062_02163b38(void) {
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

static void func_ov062_02163b68(DWCACControl *control, DWCACWork *work, SOCConfig *config) {
    DWCACConfigAp *ap;

    MI_CpuCopy8(&data_ov062_021c6700, config, sizeof(SOCConfig));
    config->alloc = control->alloc;
    config->free = control->free;

    if (work->apType >= DWC_AC_TYPE_USB) {
        return;
    }
    ap = &work->config[func_ov062_02161bec(work->apType)];
    if (ap->address[0] != 0) {
        config->flag = 0;
        config->addr.addr = func_ov062_02163c28(ap->address);
        config->netmask.addr = func_ov062_02163c7c(ap->netmaskBits);
        config->router.addr = func_ov062_02163c28(ap->router);
        config->dns1.addr = func_ov062_02163c28(ap->dns1);
        config->dns2.addr = func_ov062_02163c28(ap->dns2);
    } else {
        config->flag = SOC_FLAG_DHCP;
        config->addr.addr = 0;
        config->netmask.addr = 0;
        config->router.addr = 0;
        config->dns1.addr = 0;
        config->dns2.addr = 0;
    }
}

static u32 func_ov062_02163c28(const u8 *address) {
    u32 result = 0;

    result |= address[0] << 24;
    result |= address[1] << 16;
    result |= address[2] << 8;
    result |= address[3];
    return SOC_HtoNl(result);
}

static u32 func_ov062_02163c7c(int bits) {
    u32 mask = 0xffffffff;
    int i;

    for (i = 0; i < 32 - bits; i++) {
        mask <<= 1;
    }
    return SOC_HtoNl(mask);
}

// Not matching yet: the original keeps config->dns1[3] in r2, the compiler in ip. About 5,200 variants from decomp-permuter
// didn't change that. If the first two bytes of dns1 are volatile, the register is right, but address[0] is loaded too late.
// When registers are assigned, the original has already compared address[0] before it loads dns1[2]; the compiler compares later.
static void func_ov062_02163cd0(DWCACWork *work) {
    DWCACConfigAp *config;
    SOCInAddr dns1;
    SOCInAddr dns2;
    int sum;

    if (work->apType >= DWC_AC_TYPE_USB) {
        return;
    }
    config = &work->config[func_ov062_02161bec(work->apType)];
    sum = config->dns1[0] + config->dns1[1] + config->dns1[2] + config->dns1[3];
    if (config->address[0] != 0) {
        return;
    }
    if (sum == 0) {
        return;
    }
    dns1.addr = func_ov062_02163c28(config->dns1);
    dns2.addr = func_ov062_02163c28(config->dns2);
    SOC_SetResolver(&dns1, &dns2);
}
