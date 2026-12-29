#ifndef DWC_BACKUP_H_
#define DWC_BACKUP_H_

#include <nitro.h>
#include <bm/util_wifiidtool.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DWC_BACKUP_PAGE_SIZE 0x100
#define DWC_BACKUP_PAGE_MAX 4
#define DWC_BACKUP_CONFIG_MAX 3
#define DWC_BACKUP_WIFI_ID_SIZE 14

// One page of the settings: an access point and a copy of the Wi-Fi ID
typedef struct DWCBackupPage {
    u8 unk_00[0x40];
    u8 ssid[32];
    u8 aossSsid[32];
    u8 wepKey[4][16];
    u8 address[4];
    u8 router[4];
    u8 dns1[4];
    u8 dns2[4];
    u8 netmaskBits;
    u8 unk_d1[0x16];
    u8 state;
    u8 unk_e8[7];
    u8 configured; // One bit for each access point
    u8 wifiId[DWC_BACKUP_WIFI_ID_SIZE];
    u16 crc;
} DWCBackupPage; // size: 0x100

typedef struct DWCBackupWork {
    DWCBackupPage pages[DWC_BACKUP_PAGE_MAX];
    u8 verify[DWC_BACKUP_PAGE_SIZE];
    MATHCRC16Table crcTable;
} DWCBackupWork; // size: 0x700

extern const u8 gBackupZeroAddress[4];

BOOL DWCi_BM_SetWiFiInfo(const DWCWiFiInfo *info, void *work);
BOOL DWCi_BACKUPlInit(void *work);
BOOL DWCi_BACKUPlRead(void *dest);
BOOL DWCi_BACKUPlWritePage(const void *data, const BOOL *pages, void *work);
BOOL DWCi_BACKUPlWriteAll(void *work);
void DWCi_BACKUPlSetWiFi(const void *wifiId);
u8 DWCi_BACKUPlConvMaskCidr(const u8 *mask);
void DWCi_BACKUPlConvMaskAddr(int cidr, u8 *mask);
BOOL DWC_BACKUPlCheckSsid(const u8 *ssid);
BOOL DWC_BACKUPlCheckIp(const u8 *address, const u8 *mask);
BOOL DWC_BACKUPlCheckAddress(const u8 *address);
u8 *DWCi_BACKUPlConvWifiInfo(const DWCWiFiInfo *info);
u8 *DWCi_BACKUPlGetWifi(void);

#ifdef __cplusplus
}
#endif

#endif
