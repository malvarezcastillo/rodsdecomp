#ifndef DWC_UTIL_WIFIIDTOOL_H_
#define DWC_UTIL_WIFIIDTOOL_H_

#include <nitro.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u64 uId;
    u64 notAttestedId;
    u32 flg;
} DWCAuthWiFiId;

typedef struct {
    u64 attestedUserId;
    u64 notAttestedUserId;
    u16 pass;
    u16 randomHistory;
} DWCWiFiInfo;

void DWCi_BM_GetWiFiInfo(DWCWiFiInfo * info);
u64 DWCi_Util_WiFiId_scrambleUid(u16 random, u32 macAddress, u8 isOther, u8 version);
BOOL DWCi_AUTH_GetNewWiFiInfo(DWCWiFiInfo * info);
BOOL DWCi_AUTH_MakeWiFiID(void * work);
BOOL DWCi_AUTH_UpDateWiFiID(DWCWiFiInfo * info, void * work);
BOOL DWCi_AUTH_RemakeWiFiID(DWCWiFiInfo * info);
void DWC_Auth_GetId(DWCAuthWiFiId * id);
BOOL DWC_Auth_CheckPseudoWiFiID(void);
BOOL DWC_Auth_CheckWiFiIDNeedCreate(void);

#ifdef __cplusplus
}
#endif

#endif
