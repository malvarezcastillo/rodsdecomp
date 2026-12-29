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
void func_ov062_02161844(int index, const void *config);
void *func_ov062_02161870(u32 name, u32 size);
void func_ov062_021618b0(u32 name, void *ptr, u32 size);
void func_ov062_02161914(void);
void *func_ov062_02161a38(u32 name);
void func_ov062_02161a90(u8 phase);
u8 func_ov062_02161af0(void);
void func_ov062_02161b0c(int error);
int func_ov062_02161b30(void);
void func_ov062_02161b44(u8 type);
u8 func_ov062_02161bec(u8 type);
void func_ov062_02161bfc(void);
int func_ov062_02161c34(void);

// beacon.c
void func_ov062_02161cd4(WMBssDesc *bssDesc);
int func_ov062_02161e40(WMBssDesc *bssDesc);

// callback.c
void func_ov062_02162250(WCMNotice *notice);

// connect.c
u8 func_ov062_021622dc(void);

// close.c
BOOL func_ov062_02162814(u8 *phase);

// error.c
u8 func_ov062_02162974(void);
int func_ov062_02162998(void);

// makelist.c
u8 func_ov062_02162b60(int mode);
int func_ov062_02162bf4(WMBssDesc *bssDesc);

// retry.c
u8 func_ov062_02162f68(void);

// search_dwcac.c
u8 func_ov062_02163044(void);
void func_ov062_02163108(u16 channel);
void func_ov062_021631a4(u8 phase);

// start.c
u8 func_ov062_02163814(void);

// test.c
u8 func_ov062_0216389c(void);

// shop_usb.c
BOOL func_ov062_02163d58(const u8 *ssid);
void func_ov062_02163d90(const u8 *ssid, u8 *key);
void func_ov062_02163db8(const u8 *ssid, char *apSpotInfo);
BOOL func_ov062_02163e04(const u8 *ssid);
void func_ov062_02163e28(const u8 *ssid, u8 *key);

#ifdef __cplusplus
}
#endif

#endif
