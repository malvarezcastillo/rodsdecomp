#ifndef DWC_CAL_H_
#define DWC_CAL_H_

#include <nitro.h>
#include <bm/util_wifiidtool.h>
#include "dwc_http.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    char userid[13 + 1];
    char passwd[6 + 1];
    char gamecd[4 + 1];
    char makercd[2 + 1];
    char unitcd[1 + 1];
    char macadr[12 + 1];
    char lang[2 + 1];
    char birth[4 + 1];
    char devtime[12 + 1];
    char bssid[12 + 1];
    char ssid[32 + 1];
    char apinfo[13 + 1];
    u16 devname[10 + 1];
} DWCAuthCalInfo;

BOOL DWC_Auth_GetCalInfoFromNVRAM(DWCAuthCalInfo * info);
BOOL DWC_Auth_GetCalInfoFromWiFiInfo(DWCAuthCalInfo * info, DWCWiFiInfo * wifiinfo);
BOOL DWC_Auth_SetCalInfoToHttp(DWCHttp * http, DWCAuthCalInfo * info, BOOL ssid);

#ifdef __cplusplus
}
#endif

#endif
