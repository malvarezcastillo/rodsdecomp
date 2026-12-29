#include <util_private.h>

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct SettingWork {
    UtilPage pages[DWC_BACKUP_PAGE_MAX];
    UtilSetting current;
    MATHCRC16Table crcTable;
} SettingWork; // size: 0x6f8

static const u8 sZeroAddress[4] = {0, 0, 0, 0};
static SettingWork *sSettings;

static void UtilSetting_WriteSlot(int slot);
static int UtilSetting_ParseHexDigit(u32 c);

void UtilSetting_Init(void) {
    sSettings = UtilHeap_AllocClear(sizeof(SettingWork), 32);
    MATH_CRC16InitTable(&sSettings->crcTable);
    DWCi_BACKUPlRead(sSettings->pages);
}

void UtilSetting_Destroy(void) {
    UtilHeap_FreeAndClear(&sSettings);
}

UtilSetting *UtilSetting_GetCurrent(void) {
    return &sSettings->current;
}

void UtilSetting_SetAutoIp(BOOL enabled) {
    sSettings->current.autoIp = enabled;
}

void UtilSetting_SetAutoDns(BOOL enabled) {
    sSettings->current.autoDns = enabled;
}

void UtilSetting_SetSsid(const u8 *ssid) {
    MI_CpuCopy8(ssid, sSettings->current.profile.ssid, 32);
    sSettings->current.profile.state = 0;
}

void UtilSetting_SetWepKey(const u8 *key) {
    int i;
    int length;
    u8 *dest;
    int high;

    MI_CpuClear8(sSettings->current.profile.wepKey[0], 16);
    length = UtilStr_GetLength(key, 32);
    switch (length) {
        case 0:
        case 10:
        case 26:
        case 32:
            sSettings->current.profile.wepAscii = FALSE;
            dest = sSettings->current.profile.wepKey[0];
            for (i = 0; i < length; i += 2) {
                high = UtilSetting_ParseHexDigit(key[i]);
                *dest++ = (high << 4) + UtilSetting_ParseHexDigit(key[i + 1]);
            }
            break;
        default:
            sSettings->current.profile.wepAscii = TRUE;
            MI_CpuCopy8(key, sSettings->current.profile.wepKey[0], 16);
            break;
    }

    switch (length) {
        case 0:
            sSettings->current.profile.wepMode = WM_WEPMODE_NO;
            break;
        case 5:
        case 10:
            sSettings->current.profile.wepMode = WM_WEPMODE_40BIT;
            break;
        case 13:
        case 26:
            sSettings->current.profile.wepMode = WM_WEPMODE_104BIT;
            break;
        default:
            sSettings->current.profile.wepMode = WM_WEPMODE_128BIT;
            break;
    }
}

void UtilSetting_SetIp(const u8 *text) {
    UtilSetting_ParseAddress(text, sSettings->current.profile.address);
}

void UtilSetting_SetNetmask(const u8 *text) {
    UtilSetting_ParseAddress(text, sSettings->current.netmask);
}

void UtilSetting_SetRouter(const u8 *text) {
    UtilSetting_ParseAddress(text, sSettings->current.profile.router);
}

void UtilSetting_SetDns1(const u8 *text) {
    UtilSetting_ParseAddress(text, sSettings->current.profile.dns1);
}

void UtilSetting_SetDns2(const u8 *text) {
    UtilSetting_ParseAddress(text, sSettings->current.profile.dns2);
}

void UtilSetting_GetSsid(u8 *ssid) {
    MI_CpuCopy8(sSettings->current.profile.ssid, ssid, 32);
}

void UtilSetting_GetIp(u8 *text) {
    OS_SPrintf((char *)text, "%3d%3d%3d%3d", sSettings->current.profile.address[0],
               sSettings->current.profile.address[1], sSettings->current.profile.address[2],
               sSettings->current.profile.address[3]);
}

void UtilSetting_GetNetmask(u8 *text) {
    OS_SPrintf((char *)text, "%3d%3d%3d%3d", sSettings->current.netmask[0], sSettings->current.netmask[1],
               sSettings->current.netmask[2], sSettings->current.netmask[3]);
}

void UtilSetting_GetRouter(u8 *text) {
    const u8 *address = sSettings->current.profile.router;

    OS_SPrintf((char *)text, "%3d%3d%3d%3d", address[0], address[1], address[2], address[3]);
}

void UtilSetting_GetDns1(u8 *text) {
    const u8 *address = sSettings->current.profile.dns1;

    OS_SPrintf((char *)text, "%3d%3d%3d%3d", address[0], address[1], address[2], address[3]);
}

void UtilSetting_GetDns2(u8 *text) {
    const u8 *address = sSettings->current.profile.dns2;

    OS_SPrintf((char *)text, "%3d%3d%3d%3d", address[0], address[1], address[2], address[3]);
}

u8 UtilSetting_GetSlotState(int slot) {
    return sSettings->pages[slot].profile.state;
}

// Copy the saved configuration to the editor and expand the CIDR mask.
void UtilSetting_SelectSlot(int slot) {
    UtilProfile *profile = &sSettings->pages[slot].profile;

    sSettings->current.profile = *profile;
    sSettings->current.slot = slot;
    if (memcmp(profile->address, sZeroAddress, 4) != 0) {
        sSettings->current.autoIp = FALSE;
    } else {
        sSettings->current.autoIp = TRUE;
    }
    if (memcmp(profile->dns1, sZeroAddress, 4) != 0 || memcmp(profile->dns2, sZeroAddress, 4) != 0) {
        sSettings->current.autoDns = FALSE;
    } else {
        sSettings->current.autoDns = TRUE;
    }
    DWCi_BACKUPlConvMaskAddr(profile->netmaskBits, sSettings->current.netmask);
}

void UtilSetting_SaveCurrent(void) {
    UtilSetting *current = &sSettings->current;
    UtilProfile *profile = &sSettings->pages[current->slot].profile;

    *profile = current->profile;
    if (current->autoIp) {
        MI_CpuClear8(profile->address, 4);
        MI_CpuClear8(profile->router, 4);
        profile->netmaskBits = 0;
    } else {
        MI_CpuCopy8(current->profile.address, profile->address, 4);
        MI_CpuCopy8(current->profile.router, profile->router, 4);
        profile->netmaskBits = DWCi_BACKUPlConvMaskCidr(current->netmask);
    }
    if (current->autoDns) {
        MI_CpuClear8(profile->dns1, 8);
    } else {
        MI_CpuCopy8(current->profile.dns1, profile->dns1, 8);
    }
    UtilSetting_WriteSlot(current->slot);
}

void UtilSetting_SaveRaku(const UtilRakuConfig *config) {
    UtilSetting *current = &sSettings->current;
    int size;
    int i;

    MI_CpuClear8(&current->profile, offsetof(UtilProfile, configured));
    MI_CpuCopy8(config->ssid, current->profile.ssid, 32);
    switch (config->wepMode) {
        case WM_WEPMODE_40BIT:
            current->profile.wepMode = WM_WEPMODE_40BIT;
            size = 5;
            break;
        case WM_WEPMODE_104BIT:
            current->profile.wepMode = WM_WEPMODE_104BIT;
            size = 13;
            break;
        case WM_WEPMODE_128BIT:
            current->profile.wepMode = WM_WEPMODE_128BIT;
            size = 16;
            break;
        default:
            current->profile.wepMode = WM_WEPMODE_NO;
            size = 0;
            break;
    }
    current->profile.wepAscii = FALSE;
    for (i = 0; i < 4; i++) {
        MI_CpuCopy8(config->keys[i], current->profile.wepKey[i], size);
    }
    current->profile.state = 2;
    MI_CpuClear8(current->netmask, 4);
    current->autoIp = TRUE;
    current->autoDns = TRUE;
    UtilSetting_SaveCurrent();
}

void UtilSetting_SaveAoss(const UtilAossConfig *config) {
    UtilSetting *current = &sSettings->current;

    MI_CpuClear8(&current->profile, offsetof(UtilProfile, configured));
    MI_CpuCopy8(config->keys40[0], current->profile.aossWepKey[0], 5);
    MI_CpuCopy8(config->keys40[1], current->profile.aossWepKey[1], 5);
    MI_CpuCopy8(config->keys40[2], current->profile.aossWepKey[2], 5);
    MI_CpuCopy8(config->keys40[3], current->profile.aossWepKey[3], 5);
    MI_CpuCopy8(config->ssid40, current->profile.aossSsid, 32);
    MI_CpuCopy8(config->keys104[0], current->profile.wepKey[0], 13);
    MI_CpuCopy8(config->keys104[1], current->profile.wepKey[1], 13);
    MI_CpuCopy8(config->keys104[2], current->profile.wepKey[2], 13);
    MI_CpuCopy8(config->keys104[3], current->profile.wepKey[3], 13);
    MI_CpuCopy8(config->ssid104, current->profile.ssid, 32);
    current->profile.wepMode = WM_WEPMODE_104BIT;
    current->profile.wepAscii = FALSE;
    current->profile.state = 1;
    MI_CpuClear8(current->netmask, 4);
    current->autoIp = TRUE;
    current->autoDns = TRUE;
    UtilSetting_SaveCurrent();
}

UtilPage *UtilSetting_GetPages(void) {
    return sSettings->pages;
}

void UtilSetting_EraseSlot(int slot) {
    UtilProfile *profile = &sSettings->pages[slot].profile;

    MI_CpuClear8(profile, offsetof(UtilProfile, configured));
    profile->state = 0xff;
    UtilSetting_WriteSlot(slot);
}

void UtilSetting_EraseAll(void) {
    DWCWiFiInfo info;
    u8 *wifiId;
    int i;

    MI_CpuClear16(sSettings->pages, sizeof(sSettings->pages));
    for (i = 0; i < DWC_BACKUP_CONFIG_MAX; i++) {
        sSettings->pages[i].profile.state = 0xff;
    }
    DWCi_AUTH_GetNewWiFiInfo(&info);
    wifiId = DWCi_BACKUPlConvWifiInfo(&info);
    for (i = 0; i < 2; i++) {
        MI_CpuCopy8(wifiId, sSettings->pages[i].backup.wifiId, DWC_BACKUP_WIFI_ID_SIZE);
    }
    for (i = 0; i < DWC_BACKUP_PAGE_MAX; i++) {
        UtilSetting_WriteSlot(i);
    }
}

// The first two pages both store the bitmap of configured slots.
static void UtilSetting_WriteSlot(int slot) {
    BOOL dirty[DWC_BACKUP_PAGE_MAX];
    int mask = 1 << slot;
    int state = sSettings->pages[slot].profile.state;
    BOOL configured = FALSE;
    int i;
    void *work;

    MI_CpuClear8(dirty, sizeof(dirty));
    dirty[slot] = TRUE;
    if (slot <= 2) {
        if (sSettings->pages[0].profile.configured & mask) {
            configured = TRUE;
        }
        if (state == 0xff && configured) {
            sSettings->pages[0].profile.configured &= ~mask;
            sSettings->pages[1].profile.configured &= ~mask;
            dirty[0] = dirty[1] = TRUE;
        } else if (state != 0xff && !configured) {
            sSettings->pages[0].profile.configured |= mask;
            sSettings->pages[1].profile.configured |= mask;
            dirty[0] = dirty[1] = TRUE;
        }
    }
    for (i = 0; i < DWC_BACKUP_PAGE_MAX; i++) {
        if (dirty[i]) {
            sSettings->pages[i].backup.crc =
                MATH_CalcCRC16(&sSettings->crcTable, &sSettings->pages[i], DWC_BACKUP_PAGE_SIZE - sizeof(u16));
        }
    }
    work = UtilHeap_AllocClear(DWC_BACKUP_PAGE_SIZE, 32);
    DWCi_BACKUPlWritePage(sSettings->pages, dirty, work);
    UtilHeap_FreeAndClear(&work);
}

// Each octet occupies three columns in the editor.
void UtilSetting_ParseAddress(const u8 *text, u8 *address) {
    u8 field[4];
    int i, j;

    MI_CpuClear8(field, sizeof(field));
    for (i = 0; i < 4; i++) {
        MI_CpuCopy8(text + i * 3, field, 3);
        for (j = 0; j < 3; j++) {
            if (field[j] != 0) {
                break;
            }
            field[j] = ' ';
        }
        address[i] = atoi((const char *)field);
    }
}

static int UtilSetting_ParseHexDigit(u32 c) {
    if (c <= '9') {
        return c - '0';
    }
    if (c <= 'F') {
        return c - 'A' + 10;
    }
    return c - 'a' + 10;
}
