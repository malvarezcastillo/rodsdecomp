#include <nitro.h>
#include <nitroWiFi.h>
#include <string.h>
#include <wchar.h>
#include <wcm_cpsif.h>
#include <dwc_version.h>
#include <ac/dwc_ac.h>
#include <auth/dwc_cal.h>


BOOL DWC_Auth_GetCalInfoFromNVRAM(DWCAuthCalInfo *info) {
    DWCWiFiInfo wifiinfo;

    DWCi_BM_GetWiFiInfo(&wifiinfo);

    return DWC_Auth_GetCalInfoFromWiFiInfo(info, &wifiinfo);
}

BOOL DWC_Auth_GetCalInfoFromWiFiInfo(DWCAuthCalInfo *info, DWCWiFiInfo *wifiinfo) {
    OSOwnerInfo owner;
    RTCDate date;
    RTCTime time;
    u8 mac[6];
    u16 essidLen;
    int i;
    OSIntrMode enabled;
    u32 apType;
    const u8 *apMac;
    const u8 *essid;
    const u8 *macPtr;
    char *p;

    MI_CpuClear8(info, sizeof(DWCAuthCalInfo));

    if (wifiinfo->attestedUserId != 0) {
        OS_SNPrintf(info->userid, sizeof(info->userid), "%013llu", wifiinfo->attestedUserId);
    }
    else {
        OS_SNPrintf(info->userid, sizeof(info->userid), "%013llu", wifiinfo->notAttestedUserId);
    }

    OS_SNPrintf(info->passwd, sizeof(info->passwd), "%03u", wifiinfo->pass);

    if (*(const u8 *)(HW_ROM_HEADER_BUF + 0xc) == 0) {
        OS_Terminate();
    }

    MI_CpuCopy8((const void *)(HW_ROM_HEADER_BUF + 0xc), info->gamecd, 4);

    if (*(const u8 *)(HW_ROM_HEADER_BUF + 0x10) == 0) {
        OS_Terminate();
    }

    MI_CpuCopy8((const void *)(HW_ROM_HEADER_BUF + 0x10), info->makercd, 2);

    info->unitcd[0] = '0';

    OS_GetMacAddress(mac);

    macPtr = mac;
    p = info->macadr;

    for (i = 0; i < 6; i++, p += 2, macPtr++) {
        OS_SPrintf(p, "%02x", *macPtr);
    }

    OS_GetOwnerInfo(&owner);

    if (owner.language >= 8) {
        owner.language = OS_LANGUAGE_ENGLISH;
    }

    OS_SNPrintf(info->lang, sizeof(info->lang), "%02x", owner.language);
    MI_CpuCopy8(owner.nickName, info->devname, sizeof(u16) * OS_OWNERINFO_NICKNAME_MAX);
    OS_SNPrintf(info->birth, sizeof(info->birth), "%02x%02x", owner.birthday.month, owner.birthday.day);

    if (RTC_GetDateTime(&date, &time) != RTC_RESULT_SUCCESS) {
        return FALSE;
    }

    OS_SNPrintf(info->devtime, sizeof(info->devtime), "%02d%02d%02d%02d%02d%02d", date.year, date.month, date.day, time.hour, time.minute, time.second);

    enabled = OS_DisableInterrupts();
    apMac = WCM_GetApMacAddress();
    DC_InvalidateRange((void *)apMac, 6);

    if (apMac == NULL) {
        OS_RestoreInterrupts(enabled);
        return FALSE;
    }

    p = info->bssid;

    for (i = 0; i < 6; i++, p += 2) {
        OS_SPrintf(p, "%02x", apMac[i]);
    }

    apType = DWC_AC_GetApType();

    if ((apType == 0xff) || (apType > 99)) {
        apType = 99;
    }

    OS_SNPrintf(info->apinfo, sizeof(info->apinfo), "%02d:0000000-00", apType);

    essid = WCM_GetApEssid(&essidLen);
    DC_InvalidateRange((void *)essid, 32);

    if (essid == NULL) {
        OS_RestoreInterrupts(enabled);
        return FALSE;
    }

    MI_CpuCopy8(essid, info->ssid, 32);
    DWC_AC_GetApSpotInfo((u8 *)&info->apinfo[3]);
    OS_RestoreInterrupts(enabled);

    return TRUE;
}

BOOL DWC_Auth_SetCalInfoToHttp(DWCHttp *http, DWCAuthCalInfo *info, BOOL ssid) {
    char version[33];

    OS_SNPrintf(version, sizeof(version), "%03d%03d", DWC_VERSION_MAJOR, DWC_VERSION_MINOR);

    if (DWC_Http_Add_PostBase64Item(http, "sdkver", version, strlen(version)) != DWCHTTP_E_NOERR) {
        return FALSE;
    }

    if (DWC_Http_Add_PostBase64Item(http, "userid", info->userid, strlen(info->userid)) != DWCHTTP_E_NOERR) {
        return FALSE;
    }

    if (DWC_Http_Add_PostBase64Item(http, "passwd", info->passwd, strlen(info->passwd)) != DWCHTTP_E_NOERR) {
        return FALSE;
    }

    if (DWC_Http_Add_PostBase64Item(http, "bssid", info->bssid, strlen(info->bssid)) != DWCHTTP_E_NOERR) {
        return FALSE;
    }

    if (DWC_Http_Add_PostBase64Item(http, "apinfo", info->apinfo, strlen(info->apinfo)) != DWCHTTP_E_NOERR) {
        return FALSE;
    }

    if (DWC_Http_Add_PostBase64Item(http, "gamecd", info->gamecd, strlen(info->gamecd)) != DWCHTTP_E_NOERR) {
        return FALSE;
    }

    if (DWC_Http_Add_PostBase64Item(http, "makercd", info->makercd, strlen(info->makercd)) != DWCHTTP_E_NOERR) {
        return FALSE;
    }

    if (DWC_Http_Add_PostBase64Item(http, "unitcd", info->unitcd, strlen(info->unitcd)) != DWCHTTP_E_NOERR) {
        return FALSE;
    }

    if (DWC_Http_Add_PostBase64Item(http, "macadr", info->macadr, strlen(info->macadr)) != DWCHTTP_E_NOERR) {
        return FALSE;
    }

    if (DWC_Http_Add_PostBase64Item(http, "lang", info->lang, strlen(info->lang)) != DWCHTTP_E_NOERR) {
        return FALSE;
    }

    if (DWC_Http_Add_PostBase64Item(http, "birth", info->birth, strlen(info->birth)) != DWCHTTP_E_NOERR) {
        return FALSE;
    }

    if (DWC_Http_Add_PostBase64Item(http, "devtime", info->devtime, strlen(info->devtime)) != DWCHTTP_E_NOERR) {
        return FALSE;
    }

    if (DWC_Http_Add_PostBase64Item(http, "devname", (const char *)info->devname, wcslen(info->devname) * sizeof(u16)) != DWCHTTP_E_NOERR) {
        return FALSE;
    }

    if (ssid == TRUE) {
        if (DWC_Http_Add_PostBase64Item(http, "ssid", info->ssid, strlen(info->ssid)) != DWCHTTP_E_NOERR) {
            return FALSE;
        }
    }

    OS_SNPrintf(version, sizeof(version), "Nitro WiFi SDK/%d.%d", DWC_VERSION_MAJOR, DWC_VERSION_MINOR);

    if (DWC_Http_Add_HeaderItem(http, "User-Agent", version) != DWCHTTP_E_NOERR) {
        return FALSE;
    }

    if (DWC_Http_Add_HeaderItem(http, "HTTP_X_GAMECD", info->gamecd) != DWCHTTP_E_NOERR) {
        return FALSE;
    }

    return TRUE;
}
