#include <nitro.h>
#include <nitroWiFi.h>
#include <ac/dwc_ac_private.h>

void func_ov062_02162250(WCMNotice *notice) {
    DWCACWork *work = func_ov062_02161a38(DWC_AC_WORK_MAIN);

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
        func_ov062_02161cd4(notice->parameter[0].p);
    }
}
