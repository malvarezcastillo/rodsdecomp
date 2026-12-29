#include <nitro.h>
#include <nitroWiFi.h>
#include <ac/dwc_ac_private.h>

u8 func_ov062_02162f68(void) {
    DWCACWork *work = func_ov062_02161a38(DWC_AC_WORK_MAIN);
    u8 phase = DWC_AC_PHASE_RETRY;

    switch (WCM_GetPhase()) {
        case WCM_PHASE_IDLE:
            phase = work->searchPhase;
            if (work->duplicate == TRUE) {
                work->found[work->foundIndex].result = DWC_AC_FOUND_NONE;
                phase = DWC_AC_PHASE_CONNECT_START;
            } else if (phase >= DWC_AC_PHASE_SEARCH_BEACON && phase <= DWC_AC_PHASE_SEARCH_LIST) {
                func_ov062_021631a4(phase);
            }
            break;
        case WCM_PHASE_SEARCH:
            WCM_EndSearchAsync();
            break;
        case WCM_PHASE_DCF:
            WCM_DisconnectAsync();
            break;
        case WCM_PHASE_IRREGULAR:
            WCM_TerminateAsync();
            func_ov062_02161b0c(4);
            phase = DWC_AC_PHASE_CLOSE;
            break;
        case WCM_PHASE_FATAL_ERROR:
            func_ov062_02161b0c(0);
            phase = DWC_AC_PHASE_CLOSE;
            break;
    }
    return phase;
}
