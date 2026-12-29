#include <nitro.h>
#include <nitroWiFi.h>
#include <ac/dwc_ac_private.h>

u8 DWCi_AC_ProcessStartup(void) {
    s32 wcmPhase = WCM_GetPhase();
    DWCACWork *work = DWCi_AC_GetWork(DWC_AC_WORK_MAIN);
    WCMConfig config;
    s32 result;

    if (wcmPhase == WCM_PHASE_WAIT) {
        config.dmano = work->dmaNo;
        config.pbdbuffer = NULL;
        config.nbdbuffer = 0;
        config.nbdmode = WCM_APLIST_MODE_IGNORE;
        DWCi_AC_MakeSearchList(0);

        result = WCM_StartupAsync(&config, DWCi_AC_WcmCallback);
        if (result == WCM_RESULT_FAILURE || result >= WCM_RESULT_REJECT) {
            DWCi_AC_SetError(1);
            return DWC_AC_PHASE_CLOSE;
        }
    } else {
        return DWC_AC_PHASE_STARTUP;
    }
    return DWC_AC_PHASE_SEARCH_START;
}
