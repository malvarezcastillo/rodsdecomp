#include <base/dwc_init.h>
#include <base/dwc_memfunc.h>
#include <bm/dwc_bm_init.h>
#include <bm/util_wifiidtool.h>
#include <dwc_version.h>
#include <nitro.h>
#include <gs/common/gsCommon.h>

// dsd cannot place Nintendo's ".version" section, so the linker uses the original string in the main module instead of
// this weak one.
SDK_WEAK_SYMBOL char dwc_id_string[] = SDK_MIDDLEWARE_STRING("NINTENDO", DWC_VERSION_STRING);

int DWC_Init(void *work) {
    int ret;
    BOOL created = FALSE;

    SDK_USING_MIDDLEWARE(dwc_id_string);

    ret = DWC_BM_Init(work);

    if (DWC_Auth_CheckWiFiIDNeedCreate()) {
        DWCi_AUTH_MakeWiFiID(work);
        created = TRUE;
    }

    if (ret < 0) {
        if (created) {
            ret = DWC_INIT_RESULT_DESTROY_USERID;
        } else {
            ret = DWC_INIT_RESULT_DESTROY_OTHER_SETTING;
        }
    } else if (created) {
        ret = DWC_INIT_RESULT_CREATE_USERID;
    } else {
        ret = DWC_INIT_RESULT_NOERROR;
    }

    gsiMemoryCallbacksSet(DWCi_GsMalloc, DWCi_GsFree, DWCi_GsRealloc, DWCi_GsMemalign);
    return ret;
}
