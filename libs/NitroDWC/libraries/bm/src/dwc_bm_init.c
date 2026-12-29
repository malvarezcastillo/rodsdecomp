#include <nitro.h>
#include <string.h>
#include <bm/dwc_backup.h>
#include <bm/dwc_bm_init.h>
#include <bm/util_wifiidtool.h>

#define DWC_BM_INIT_ERROR_WRITE -10000
#define DWC_BM_INIT_ERROR_READ -10001
#define DWC_BM_INIT_ERROR_BROKEN_SETTING -10002
#define DWC_BM_INIT_ERROR_BROKEN_ALL -10003

#define DWC_BACKUP_CRC_SIZE (sizeof(DWCBackupPage) - sizeof(u16))

static BOOL checkAp(DWCBackupPage *page);
static BOOL init(DWCBackupWork *work);
static void initPage(DWCBackupWork *work, int index);

int DWC_BM_Init(void *work) {
    DWCBackupWork *backup = work;
    BOOL valid[DWC_BACKUP_PAGE_MAX];
    BOOL changed;
    int i;
    u16 crc;

    MI_CpuClear8(backup, sizeof(DWCBackupWork));

    if (!DWCi_BACKUPlInit(backup)) {
        return DWC_BM_INIT_ERROR_READ;
    }
    MATHi_CRC16InitTableRev(&backup->crcTable, 0xa001);
    if (!DWCi_BACKUPlRead(backup)) {
        return DWC_BM_INIT_ERROR_READ;
    }

    MI_CpuClear8(valid, sizeof(valid));
    for (i = 0; i < DWC_BACKUP_CONFIG_MAX; i++) {
        crc = MATH_CalcCRC16(&backup->crcTable, &((DWCBackupWork *)work)->pages[i], DWC_BACKUP_CRC_SIZE);
        if (crc == backup->pages[i].crc) {
            if (checkAp(&backup->pages[i])) {
                valid[i] = TRUE;
            }
        }
    }
    crc = MATH_CalcCRC16(&backup->crcTable, &backup->pages[3], DWC_BACKUP_CRC_SIZE);
    if (crc == backup->pages[3].crc) {
        valid[3] = TRUE;
    }

    if (valid[0] && valid[1] && valid[2] && valid[3]) {
        DWCi_BACKUPlSetWiFi(backup->pages[0].wifiId);
        return 0;
    }

    if (!valid[0] && !valid[1] && !valid[2] && !valid[3]) {
        init(backup);
        if (!DWCi_BACKUPlWriteAll(backup)) {
            return DWC_BM_INIT_ERROR_WRITE;
        }
        return 0;
    }

    if ((!valid[0] || !valid[1]) && (!valid[2] || !valid[3])) {
        init(backup);
        if (DWCi_BACKUPlWriteAll(backup)) {
            return 0;
        }
        return DWC_BM_INIT_ERROR_WRITE;
    }

    if (!valid[0] && !valid[1]) {
        init(backup);
        if (!DWCi_BACKUPlWriteAll(backup)) {
            return DWC_BM_INIT_ERROR_WRITE;
        }
        return DWC_BM_INIT_ERROR_BROKEN_ALL;
    }

    if (!valid[0]) {
        initPage(backup, 0);
        MI_CpuCopy8(backup->pages[1].wifiId, backup->pages[0].wifiId, DWC_BACKUP_WIFI_ID_SIZE);
        backup->pages[0].configured = backup->pages[1].configured;
    } else if (!valid[1]) {
        initPage(backup, 1);
        MI_CpuCopy8(backup->pages[0].wifiId, backup->pages[1].wifiId, DWC_BACKUP_WIFI_ID_SIZE);
        backup->pages[1].configured = backup->pages[0].configured;
    }
    DWCi_BACKUPlSetWiFi(backup->pages[0].wifiId);

    if (!valid[2]) {
        initPage(backup, 2);
    }
    if (!valid[3]) {
        MI_CpuClear16(&backup->pages[3], sizeof(DWCBackupPage));
    }

    changed = FALSE;
    for (i = 0; i < DWC_BACKUP_CONFIG_MAX; i++) {
        if (!valid[i] && (backup->pages[0].configured & (1 << i))) {
            changed = TRUE;
            backup->pages[0].configured &= ~(1 << i);
            backup->pages[1].configured = backup->pages[0].configured;
        }
    }

    if (!DWCi_BACKUPlWriteAll(backup)) {
        return DWC_BM_INIT_ERROR_WRITE;
    }
    return changed ? DWC_BM_INIT_ERROR_BROKEN_SETTING : 0;
}

static BOOL checkAp(DWCBackupPage *page) {
    u8 mask[4];

    if (page->state == 0xff) {
        return TRUE;
    }
    if (page->state > 2) {
        return FALSE;
    }
    if (!DWC_BACKUPlCheckSsid(page->ssid)) {
        return FALSE;
    }

    if (memcmp(page->address, gBackupZeroAddress, sizeof(page->address)) != 0) {
        if (!DWC_BACKUPlCheckAddress(page->router)) {
            return FALSE;
        }
        if (page->netmaskBits > 32) {
            return FALSE;
        }
        DWCi_BACKUPlConvMaskAddr(page->netmaskBits, mask);
        if (!DWC_BACKUPlCheckIp(page->address, mask)) {
            return FALSE;
        }
    }

    if (memcmp(page->dns1, gBackupZeroAddress, sizeof(page->dns1)) != 0 && !DWC_BACKUPlCheckAddress(page->dns1) &&
        !DWC_BACKUPlCheckAddress(page->dns2)) {
        return FALSE;
    }
    return TRUE;
}

static BOOL init(DWCBackupWork *work) {
    int i;
    DWCWiFiInfo info;
    const u8 *wifiId;

    MI_CpuClear16(work->pages, sizeof(work->pages));
    for (i = 0; i < DWC_BACKUP_CONFIG_MAX; i++) {
        work->pages[i].state = 0xff;
    }

    DWCi_AUTH_GetNewWiFiInfo(&info);
    wifiId = DWCi_BACKUPlConvWifiInfo(&info);
    for (i = 0; i < 2; i++) {
        MI_CpuCopy8(wifiId, work->pages[i].wifiId, DWC_BACKUP_WIFI_ID_SIZE);
    }
    return FALSE;
}

static void initPage(DWCBackupWork *work, int index) {
    MI_CpuClear16(&work->pages[index], sizeof(DWCBackupPage));
    work->pages[index].state = 0xff;
}
