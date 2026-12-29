#include <nitro.h>
#include <nitroWiFi.h>
#include <ac/dwc_ac_private.h>
#include <auth/dwc_netcheck.h>

static int DWCi_AC_CloseWcm(void);
static BOOL DWCi_AC_CloseSoc(void);

BOOL DWCi_AC_UpdateClose(u8 *phase) {
    if (*phase <= DWC_AC_PHASE_SOC_START) {
        int result = DWCi_AC_CloseWcm();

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
        if (DWCi_AC_CloseSoc() == TRUE) {
            *phase = DWC_AC_PHASE_SOC_START;
        }
    }
    return FALSE;
}

static int DWCi_AC_CloseWcm(void) {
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
            DWCi_AC_SetError(0);
            return -1;
    }
    return 0;
}

static BOOL DWCi_AC_CloseSoc(void) {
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
