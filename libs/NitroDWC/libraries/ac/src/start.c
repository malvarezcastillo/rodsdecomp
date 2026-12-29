#include <nitro.h>
#include <nitroWiFi.h>
#include <ac/dwc_ac_private.h>

u8 func_ov062_02163814(void) {
    s32 wcmPhase = WCM_GetPhase();
    DWCACWork *work = func_ov062_02161a38(DWC_AC_WORK_MAIN);
    WCMConfig config;
    s32 result;

    if (wcmPhase == WCM_PHASE_WAIT) {
        config.dmano = work->dmaNo;
        config.pbdbuffer = NULL;
        config.nbdbuffer = 0;
        config.nbdmode = WCM_APLIST_MODE_IGNORE;
        func_ov062_02162b60(0);

        result = WCM_StartupAsync(&config, func_ov062_02162250);
        if (result == WCM_RESULT_FAILURE || result >= WCM_RESULT_REJECT) {
            func_ov062_02161b0c(1);
            return DWC_AC_PHASE_CLOSE;
        }
    } else {
        return DWC_AC_PHASE_STARTUP;
    }
    return DWC_AC_PHASE_SEARCH_START;
}
