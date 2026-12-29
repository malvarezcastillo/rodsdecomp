#ifndef DWC_WDS_H_
#define DWC_WDS_H_

#include <nitro.h>
#include <crypto/rc4.h>

#ifdef __cplusplus
extern "C" {
#endif

#define WDS_AP_MAX 16
#define WDS_SCAN_BUF_SIZE 1024

// Data of an access point in its beacon
typedef struct WDSApInfo {
    u8 ssid[32];
    u8 apnum[10];
    u8 unk_2a[0x1a];
    u8 wep[32];
    u8 unk_64;
    u8 wepMode;
    u8 flags;
    u8 unk_67[7];
    u16 crc;
} WDSApInfo; // size: 0x70

typedef struct WDSBriefApInfo {
    BOOL isValid;
    u16 rssi;
    WDSApInfo info;
} WDSBriefApInfo; // size: 0x78

typedef struct WDSWork {
    u8 wmWork[WM_SYSTEM_BUF_SIZE];
    u8 scanBuf[WDS_SCAN_BUF_SIZE];
    WMScanExParam scanParam;
    WMCallbackFunc callback;
    WDSApInfo apInfo[WDS_AP_MAX];
    u16 rssi[WDS_AP_MAX];
    u16 apId[WDS_AP_MAX];
    int apNum;
    int apIndex;
    int state;
    MATHCRC16Context crcContext;
    MATHCRC16Table crcTable;
    CRYPTORC4Context rc4Context;
} WDSWork; // size: 0x1d9c

int func_ov062_0216460c(void);
int func_ov062_02164618(void *work, WMCallbackFunc callback, u16 dmaNo, BOOL blink);
int func_ov062_021646b0(WMCallbackFunc callback);
int func_ov062_021646f0(WMCallbackFunc callback);
int func_ov062_021647b8(WMCallbackFunc callback);
int func_ov062_021647f0(int index, WDSBriefApInfo *info);
int func_ov062_0216488c(WDSBriefApInfo *info);

#ifdef __cplusplus
}
#endif

#endif
