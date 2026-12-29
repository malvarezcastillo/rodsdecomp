#ifndef DWC_AC_PRIVATE_H_
#define DWC_AC_PRIVATE_H_

#include <nitro.h>
#include <nitroWiFi.h>
#include <ac/dwc_ac.h>
#include <auth/dwc_netcheck.h>

#ifdef __cplusplus
extern "C" {
#endif

// Work areas, also used as bits of DWCACControl::allocated
#define DWC_AC_WORK_CONTROL 0x01
#define DWC_AC_WORK_WCM 0x02
#define DWC_AC_WORK_SOC 0x04
#define DWC_AC_WORK_NETCHECK 0x08
#define DWC_AC_WORK_MAIN 0x10

#define DWC_AC_CONFIG_AP_MAX 3
#define DWC_AC_SEARCH_LIST_MAX 9
#define DWC_AC_FOUND_MAX 10

// States of the connection
#define DWC_AC_PHASE_NULL 0
#define DWC_AC_PHASE_STARTUP 1
#define DWC_AC_PHASE_SEARCH_START 2
#define DWC_AC_PHASE_SEARCH_BEACON 3
#define DWC_AC_PHASE_SEARCH_FOUND 4
#define DWC_AC_PHASE_SEARCH_LIST 5
#define DWC_AC_PHASE_SEARCH_END 6
#define DWC_AC_PHASE_CONNECT_START 7
#define DWC_AC_PHASE_CONNECT 8
#define DWC_AC_PHASE_RETRY 9
#define DWC_AC_PHASE_SOC_START 10
#define DWC_AC_PHASE_SOC_CLEANUP 11
#define DWC_AC_PHASE_SOC_WAIT 12
#define DWC_AC_PHASE_NETCHECK_START 13
#define DWC_AC_PHASE_NETCHECK_WAIT 14
#define DWC_AC_PHASE_TEST_END 15
#define DWC_AC_PHASE_COMPLETE 16
#define DWC_AC_PHASE_CLOSE 17
#define DWC_AC_PHASE_ERROR 18

// Types of access points. The public types don't tell apart the two SSIDs of a setting.
#define DWC_AC_TYPE_USER 0
#define DWC_AC_TYPE_USER_AOSS 3
#define DWC_AC_TYPE_USB 6
#define DWC_AC_TYPE_SHOP 7
#define DWC_AC_TYPE_FREESPOT 8
#define DWC_AC_TYPE_WAYPORT 9
#define DWC_AC_TYPE_NINTENDOWFC 10

// Results of the connection to a found access point
#define DWC_AC_FOUND_NONE 0
#define DWC_AC_FOUND_NO_ANSWER 1
#define DWC_AC_FOUND_CLOSED 2
#define DWC_AC_FOUND_WRONG_KEY 3
#define DWC_AC_FOUND_REJECTED 4

typedef struct DWCACControl {
    void *(*alloc)(u32 name, s32 size);
    void (*free)(u32 name, void *ptr, s32 size);
    u8 allocated;
    u8 phase;
    u8 closePhase;
    u8 beaconReceived;
    int error;
    int netcheckResult;
    u8 foundResult;
    u8 apType;
    u8 lastPhase;
    u8 resultApType;
    char apSpotInfo[10];
    u8 overrideApType;
} DWCACControl; // size: 0x24

// Setting of an access point in the backup memory
typedef struct DWCACConfigAp {
    u8 unk_00[0x40];
    u8 ssid[32];
    u8 aossSsid[32];
    u8 wepKey[4][16];
    u8 address[4];
    u8 router[4];
    u8 dns1[4];
    u8 dns2[4];
    u8 netmaskBits;
    u8 aossWepKey[4][5];
    u8 unk_e5;
    u8 wepMode : 2;
    u8 state;
    u8 unk_e8[0x18];
} DWCACConfigAp; // size: 0x100

// Access point to search for
typedef struct DWCACSearchAp {
    u8 found : 4;
    u8 duplicate : 4;
    u8 type;
    u8 unk_02;
    u8 ssidLength;
    u8 ssid[32];
} DWCACSearchAp; // size: 0x24

// Data for an access point whose beacon was received
typedef struct DWCACFoundAp {
    u8 result;
    u8 type;
    u8 rssi;
    u8 channel : 7;
    u8 searched : 1;
} DWCACFoundAp; // size: 0x4

typedef struct DWCACWork {
    DWCACConfigAp config[DWC_AC_CONFIG_AP_MAX];
    DWCACSearchAp search[DWC_AC_SEARCH_LIST_MAX];
    DWCACFoundAp found[DWC_AC_FOUND_MAX + 1];
    WMBssDesc bss[DWC_AC_FOUND_MAX + 1];
    OSTick tick;
    WCMWepDesc wep;
    u8 dmaNo;
    u8 powerMode : 2;
    u8 authMode : 2;
    u8 searchCount : 4;
    u8 connectType : 4;
    u8 skipNetCheck : 2;
    u8 duplicate : 2;
    u8 apType;
    u8 searchPhase;
    u8 searchIndex;
    u8 searchNum;
    s8 channel;
    u8 foundNum;
    u8 foundIndex;
    u8 connectError;
    u8 retryCount;
    u16 channelBits;
} DWCACWork; // size: 0xd18

// dwc_ac.c
void DWCi_AC_SetConfig(int index, const void *config);
void *DWCi_AC_AllocWork(u32 name, u32 size);
void DWCi_AC_FreeWork(u32 name, void *ptr, u32 size);
void DWCi_AC_FreeAllWork(void);
void *DWCi_AC_GetWork(u32 name);
void DWCi_AC_SetPhase(u8 phase);
u8 DWCi_AC_GetPhase(void);
void DWCi_AC_SetError(int error);
int DWCi_AC_GetError(void);
void DWCi_AC_SetResultAp(u8 type);
u8 DWCi_AC_ConvertApType(u8 type);
void DWCi_AC_FreeConnectWork(void);
int DWCi_AC_GetCompleteResult(void);

// beacon.c
void DWCi_AC_HandleBeacon(WMBssDesc *bssDesc);
int DWCi_AC_GetUsbOrShopType(WMBssDesc *bssDesc);

// callback.c
void DWCi_AC_WcmCallback(WCMNotice *notice);

// connect.c
u8 DWCi_AC_ProcessConnect(void);

// close.c
BOOL DWCi_AC_UpdateClose(u8 *phase);

// error.c
u8 DWCi_AC_ProcessClose(void);
int DWCi_AC_GetErrorStatus(void);

// makelist.c
u8 DWCi_AC_MakeSearchList(int mode);
int DWCi_AC_GetFreespotType(WMBssDesc *bssDesc);

// retry.c
u8 DWCi_AC_ProcessRetry(void);

// search_dwcac.c
u8 DWCi_AC_ProcessSearch(void);
void DWCi_AC_AddSearchChannel(u16 channel);
void DWCi_AC_StartSearch(u8 phase);

// start.c
u8 DWCi_AC_ProcessStartup(void);

// test.c
u8 DWCi_AC_ProcessTest(void);

// shop_usb.c
BOOL DWCi_AC_IsShopSsid(const u8 *ssid);
void DWCi_AC_GetShopWepKey(const u8 *ssid, u8 *key);
void DWCi_AC_GetShopApSpotInfo(const u8 *ssid, char *apSpotInfo);
BOOL DWCi_AC_IsUsbSsid(const u8 *ssid);
void DWCi_AC_GetUsbWepKey(const u8 *ssid, u8 *key);

#ifdef __cplusplus
}
#endif

#endif
