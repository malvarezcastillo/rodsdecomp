#include <nitro.h>
#include <nitroWiFi.h>
#include <ac/dwc_ac_private.h>
#include <auth/dwc_netcheck.h>

static int func_ov062_0216289c(void);
static BOOL func_ov062_0216292c(void);

BOOL func_ov062_02162814(u8 *phase) {
    if (*phase <= DWC_AC_PHASE_SOC_START) {
        int result = func_ov062_0216289c();

        if (result == 1) {
            *phase = DWC_AC_PHASE_NULL;
            return TRUE;
        }
        if (result == -1) {
            *phase = DWC_AC_PHASE_ERROR;
            return TRUE;
        }
    } else if (*phase == DWC_AC_PHASE_NETCHECK_WAIT) {
        DWC_Netcheck_Abort();
        DWC_Netcheck_Destroy();
        *phase = DWC_AC_PHASE_SOC_WAIT;
    } else if (*phase < DWC_AC_PHASE_ERROR) {
        if (func_ov062_0216292c() == TRUE) {
            *phase = DWC_AC_PHASE_SOC_START;
        }
    }
    return FALSE;
}

static int func_ov062_0216289c(void) {
    switch (WCM_GetPhase()) {
        case WCM_PHASE_NULL:
            return 1;
        case WCM_PHASE_WAIT:
            WCM_Finish();
            break;
        case WCM_PHASE_IDLE:
            WCM_CleanupAsync();
            break;
        case WCM_PHASE_SEARCH:
            WCM_EndSearchAsync();
            break;
        case WCM_PHASE_DCF:
            WCM_DisconnectAsync();
            break;
        case WCM_PHASE_IRREGULAR:
            WCM_TerminateAsync();
            break;
        case WCM_PHASE_FATAL_ERROR:
            func_ov062_02161b0c(0);
            return -1;
    }
    return 0;
}

static BOOL func_ov062_0216292c(void) {
    int result;

    if (SOCLiConfigPtr == NULL) {
        return TRUE;
    }
    if (SOCL_CalmDown() != 0) {
        return FALSE;
    }
    result = SOC_Cleanup();
    if (result == 0 || result == SOC_ENETRESET) {
        return TRUE;
    }
    return FALSE;
}
