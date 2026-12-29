#include <nitro.h>
#include <bm/dwc_backup.h>
#include <bm/util_wifiidtool.h>

#define WIFI_ID_NINTENDO_VENDOR 0x0009bf
#define WIFI_ID_PASS_MAX 1000

#define WIFI_ID_RAND_MUL 1566083941
#define WIFI_ID_RAND_ADD 2531011

static const u8 data_ov062_021c67bc[16] = {5, 9, 1, 14, 12, 2, 10, 0, 11, 13, 3, 4, 8, 6, 15, 7};
static const u8 data_ov062_021c67b4[8] = {1, 2, 0, 4, 3, 5, 6, 7};

// Makes a 43-bit ID
u64 DWCi_Util_WiFiId_scrambleUid(u16 random, u32 macAddress, u8 isOther, u8 version) {
    union {
        u64 value;
        u8 bytes[8];
    } id;
    u8 copy[8];
    int i;

    id.value = ((u64)version & 3) | (((u64)isOther & 1) << 2) | (((u64)macAddress & 0xffffff) << 3) |
         (((u64)random & 0xffff) << 27);

    for (i = 0; i < 6; i++) {
        id.bytes[i] ^= 0xd6;
    }
    for (i = 0; i < 5; i++) {
        id.bytes[i] = (data_ov062_021c67bc[(id.bytes[i] >> 4) & 0xf] << 4) | data_ov062_021c67bc[id.bytes[i] & 0xf];
    }

    MI_CpuCopy8(&id.value, copy, sizeof(copy));
    for (i = 0; i < 5; i++) {
        id.bytes[data_ov062_021c67b4[i]] = copy[i];
    }
    id.bytes[7] = 0;
    id.bytes[6] = 0;
    id.bytes[5] &= 7;

    id.value <<= 1;
    id.bytes[0] |= (id.bytes[5] >> 3) & 1;
    for (i = 0; i < 6; i++) {
        id.bytes[i] ^= 0x67;
    }
    id.bytes[7] = 0;
    id.bytes[6] = 0;
    id.bytes[5] &= 7;
    return id.value;
}

BOOL DWCi_AUTH_GetNewWiFiInfo(DWCWiFiInfo *info) {
    RTCDate date;
    RTCTime time;
    u8 mac[6];
    s64 seconds;
    u32 vendor;
    u8 isOther;
    u32 device;
    u32 random;

    DWCi_BM_GetWiFiInfo(info);
    RTC_Init();
    if (RTC_GetDate(&date) != RTC_RESULT_SUCCESS) {
        return FALSE;
    }
    if (RTC_GetTime(&time) != RTC_RESULT_SUCCESS) {
        return FALSE;
    }
    seconds = RTC_ConvertDateTimeToSecond(&date, &time);
    if (seconds < 0) {
        return FALSE;
    }
    if (OS_IsTickAvailable()) {
        // The original adds the address of the function, not the tick
        seconds += (u32)OS_GetTick;
    }
    OS_GetMacAddress(mac);

    vendor = (mac[0] << 16) | (mac[1] << 8) | mac[2];
    isOther = vendor != WIFI_ID_NINTENDO_VENDOR ? 1 : 0;
    device = (mac[3] << 16) | (mac[4] << 8) | mac[5];

    random = (u32)seconds * WIFI_ID_RAND_MUL + WIFI_ID_RAND_ADD;
    info->pass = ((random >> 16) * WIFI_ID_PASS_MAX) >> 16;
    info->attestedUserId = 0;
    if (info->randomHistory == 0) {
        info->notAttestedUserId = 0;
        while (info->notAttestedUserId == 0) {
            random = random * WIFI_ID_RAND_MUL + WIFI_ID_RAND_ADD;
            while (random == 0) {
                random = random * WIFI_ID_RAND_MUL + WIFI_ID_RAND_ADD;
            }
            info->randomHistory = random;
            info->notAttestedUserId = DWCi_Util_WiFiId_scrambleUid(info->randomHistory, device, isOther, 0);
        }
    } else {
        info->notAttestedUserId = 0;
        while (info->notAttestedUserId == 0) {
            info->randomHistory++;
            info->notAttestedUserId = DWCi_Util_WiFiId_scrambleUid(info->randomHistory, device, isOther, 0);
        }
    }
    return TRUE;
}

BOOL DWCi_AUTH_MakeWiFiID(void *work) {
    DWCWiFiInfo info;

    if (!DWCi_AUTH_GetNewWiFiInfo(&info)) {
        return FALSE;
    }
    return DWCi_BM_SetWiFiInfo(&info, work) ? TRUE : FALSE;
}

BOOL DWCi_AUTH_UpDateWiFiID(DWCWiFiInfo *info, void *work) {
    DWCWiFiInfo current;

    DWCi_BM_GetWiFiInfo(&current);
    info->attestedUserId = info->notAttestedUserId;
    info->notAttestedUserId = current.notAttestedUserId;
    return DWCi_BM_SetWiFiInfo(info, work) ? TRUE : FALSE;
}

BOOL DWCi_AUTH_RemakeWiFiID(DWCWiFiInfo *info) {
    RTCDate date;
    RTCTime time;
    u8 mac[6] = {0};
    s64 seconds;
    u32 vendor;
    u8 isOther;
    u32 device;
    u32 random;

    DWCi_BM_GetWiFiInfo(info);
    RTC_Init();
    if (RTC_GetDate(&date) != RTC_RESULT_SUCCESS) {
        return FALSE;
    }
    if (RTC_GetTime(&time) != RTC_RESULT_SUCCESS) {
        return FALSE;
    }
    seconds = RTC_ConvertDateTimeToSecond(&date, &time);
    if (seconds < 0) {
        return FALSE;
    }
    if (OS_IsTickAvailable()) {
        seconds += (u32)OS_GetTick;
    }
    OS_GetMacAddress(mac);

    vendor = (mac[0] << 16) | (mac[1] << 8) | mac[2];
    isOther = vendor != WIFI_ID_NINTENDO_VENDOR ? 1 : 0;
    device = (mac[3] << 16) | (mac[4] << 8) | mac[5];

    random = (u32)seconds * WIFI_ID_RAND_MUL + WIFI_ID_RAND_ADD;
    info->pass = ((random >> 16) * WIFI_ID_PASS_MAX) >> 16;
    info->notAttestedUserId = 0;

    while (info->notAttestedUserId == 0) {
        random = random * WIFI_ID_RAND_MUL + WIFI_ID_RAND_ADD;
        while (random == 0 || info->randomHistory == (u16)random) {
            random = random * WIFI_ID_RAND_MUL + WIFI_ID_RAND_ADD;
        }
        info->randomHistory = random;
        info->notAttestedUserId = DWCi_Util_WiFiId_scrambleUid(info->randomHistory, device, isOther, 0);
    }
    return TRUE;
}

void DWC_Auth_GetId(DWCAuthWiFiId *id) {
    DWCWiFiInfo info;

    DWCi_BM_GetWiFiInfo(&info);
    id->uId = info.attestedUserId;
    id->notAttestedId = info.notAttestedUserId;
    if (info.attestedUserId != 0) {
        id->flg = TRUE;
    } else {
        id->flg = FALSE;
    }
}

BOOL DWC_Auth_CheckWiFiIDNeedCreate(void) {
    DWCWiFiInfo info;

    DWCi_BM_GetWiFiInfo(&info);
    if (info.notAttestedUserId == 0 && info.attestedUserId == 0) {
        return TRUE;
    }
    return FALSE;
}
