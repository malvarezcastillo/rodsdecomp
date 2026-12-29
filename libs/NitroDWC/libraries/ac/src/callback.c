#include <nitro.h>
#include <nitroWiFi.h>
#include <ac/dwc_ac_private.h>

void DWCi_AC_WcmCallback(WCMNotice *notice) {
    DWCACWork *work = DWCi_AC_GetWork(DWC_AC_WORK_MAIN);

    if (notice->notify == WCM_NOTIFY_CONNECT) {
        if (notice->result == WCM_RESULT_SUCCESS) {
            return;
        }
        switch (notice->parameter[1].n) {
            case 13:
                work->connectError = 1;
                break;
            case 15:
                work->connectError = 2;
                break;
            case 17:
                work->connectError = 3;
                break;
            default:
                work->connectError = 4;
                break;
        }
    } else if (notice->notify == WCM_NOTIFY_FOUND_AP) {
        DWCi_AC_HandleBeacon(notice->parameter[0].p);
    }
}
