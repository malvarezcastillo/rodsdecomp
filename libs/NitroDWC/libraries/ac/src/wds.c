#include <nitro.h>
#include <crypto/rc4.h>
#include <ac/wds.h>

#define WDS_GGID 0x857

#define WDS_STATE_READY 0
#define WDS_STATE_SCANNING 1
#define WDS_STATE_STOPPED 2
#define WDS_STATE_END 3

typedef struct WDSGameInfo {
    u16 magicNumber;
    u8 version;
    u8 platform;
    u32 ggid;
    u16 apId;
    u8 unk_0a[6];
    WDSApInfo info;
} WDSGameInfo;

static const char sWdsKeyPrefix[4] = "!SDW";
static WDSWork *sWdsWork;

static u8 WDS_ConvertRssi(u16 rssi);
static void WDS_ScanCallback(void *arg);

static u8 WDS_ConvertRssi(u16 rssi) {
    if (rssi & 2) {
        return rssi >> 2;
    }
    return (rssi >> 2) + 25;
}

static void WDS_ScanCallback(void *arg) {
    WMStartScanExCallback *result = arg;
    u32 i;
    u32 j;
    BOOL found;
    WDSGameInfo *gameInfo;
    WDSApInfo *info;
    u8 key[8];
    u16 crc;

    DC_InvalidateRange(sWdsWork->scanBuf, WDS_SCAN_BUF_SIZE);

    if (result->errcode == WM_ERRCODE_SUCCESS && result->state == WM_STATECODE_PARENT_FOUND) {
        for (i = 0; i < result->bssDescCount; i++) {
            gameInfo = (WDSGameInfo *)&result->bssDesc[i]->gameInfo;
            if (gameInfo->magicNumber != 1 || gameInfo->ggid != WDS_GGID) {
                continue;
            }

            found = FALSE;
            for (j = 0; j < sWdsWork->apNum; j++) {
                u16 apId = sWdsWork->apId[j];

                if (apId == gameInfo->apId) {
                    found = TRUE;
                    break;
                }
            }
            if (found == TRUE) {
                continue;
            }

            MI_CpuCopy8(&gameInfo->info, &sWdsWork->apInfo[sWdsWork->apIndex], sizeof(WDSApInfo));

            MI_CpuCopy8(sWdsKeyPrefix, key, sizeof(sWdsKeyPrefix));
            MI_CpuCopy8(&result->bssDesc[i]->bssid[2], &key[4], 4);
            CRYPTO_RC4Init(&sWdsWork->rc4Context, key, sizeof(key));
            CRYPTO_RC4Encrypt(&sWdsWork->rc4Context, &sWdsWork->apInfo[sWdsWork->apIndex], sizeof(WDSApInfo),
                              &sWdsWork->apInfo[sWdsWork->apIndex]);

            info = &sWdsWork->apInfo[sWdsWork->apIndex];
            MATHi_CRC16UpdateRev(&sWdsWork->crcTable, &sWdsWork->crcContext, info, sizeof(WDSApInfo) - sizeof(u16));
            crc = MATH_CalcCRC16(&sWdsWork->crcTable, info, sizeof(WDSApInfo) - sizeof(u16));
            if (crc != sWdsWork->apInfo[sWdsWork->apIndex].crc && sWdsWork->apInfo[sWdsWork->apIndex].crc != 0) {
                MI_CpuClear8(&sWdsWork->apInfo[sWdsWork->apIndex], sizeof(WDSApInfo));
                continue;
            }

            sWdsWork->rssi[sWdsWork->apIndex] = WDS_ConvertRssi(result->bssDesc[i]->rssi & 0xff);
            sWdsWork->apId[sWdsWork->apIndex] = ((WDSGameInfo *)&result->bssDesc[i]->gameInfo)->apId;
            sWdsWork->apIndex = (sWdsWork->apIndex + 1) % WDS_AP_MAX;
            sWdsWork->apNum++;
            if (sWdsWork->apNum > WDS_AP_MAX) {
                sWdsWork->apNum = WDS_AP_MAX;
            }
        }
    }

    sWdsWork->state = WDS_STATE_STOPPED;
    if (sWdsWork->callback != NULL) {
        sWdsWork->callback(result);
    }
}

int WDS_GetWorkSize(void) {
    return MATH_ROUNDUP(sizeof(WDSWork), 32);
}

int WDS_Init(void *work, WMCallbackFunc callback, u16 dmaNo, BOOL blink) {
    int result;

    if (callback == NULL) {
        return -1;
    }
    sWdsWork = work;
    MI_CpuClear8(sWdsWork, WDS_GetWorkSize());
    sWdsWork->state = WDS_STATE_READY;
    sWdsWork->crcContext = 0;
    MATHi_CRC16InitTableRev(&sWdsWork->crcTable, 0xa001);
    result = WM_InitializeForListening(sWdsWork, callback, dmaNo, blink);
    if (result == WM_ERRCODE_OPERATING) {
        return 0;
    }
    return result;
}

int WDS_End(WMCallbackFunc callback) {
    int result;

    if (callback == NULL) {
        return -1;
    }
    sWdsWork->state = WDS_STATE_END;
    sWdsWork = NULL;
    result = WM_End(callback);
    if (result == WM_ERRCODE_OPERATING) {
        return 0;
    }
    return result;
}

int WDS_StartScan(WMCallbackFunc callback) {
    int result;

    if (callback == NULL) {
        return -1;
    }
    sWdsWork->scanParam.scanBuf = (WMBssDesc *)sWdsWork->scanBuf;
    sWdsWork->scanParam.scanBufSize = WDS_SCAN_BUF_SIZE;
    sWdsWork->scanParam.channelList = WM_GetAllowedChannel();
    sWdsWork->scanParam.maxChannelTime = WM_GetDispersionScanPeriod();
    sWdsWork->scanParam.scanType = WM_SCANTYPE_PASSIVE;
    MI_CpuFill8(sWdsWork->scanParam.bssid, 0xff, sizeof(sWdsWork->scanParam.bssid));
    sWdsWork->callback = callback;
    sWdsWork->state = WDS_STATE_SCANNING;
    result = WM_StartScanEx(WDS_ScanCallback, &sWdsWork->scanParam);
    if (result == WM_ERRCODE_OPERATING) {
        return 0;
    }
    return result;
}

int WDS_EndScan(WMCallbackFunc callback) {
    int result;

    if (callback == NULL) {
        return -1;
    }
    sWdsWork->state = WDS_STATE_STOPPED;
    result = WM_EndScan(callback);
    if (result == WM_ERRCODE_OPERATING) {
        return 0;
    }
    return result;
}

int WDS_GetApInfo(int index, WDSBriefApInfo *info) {
    if (sWdsWork->state != WDS_STATE_STOPPED) {
        return -1;
    }
    if (index < 0 || index >= sWdsWork->apNum) {
        return -1;
    }
    MI_CpuClear8(info, sizeof(WDSBriefApInfo));
    info->isValid = TRUE;
    info->rssi = sWdsWork->rssi[index];
    MI_CpuCopy8(&sWdsWork->apInfo[index], &info->info, sizeof(WDSApInfo));
    return 0;
}

int WDS_GetAllApInfo(WDSBriefApInfo *info) {
    int i;

    if (sWdsWork->state != WDS_STATE_STOPPED) {
        return -1;
    }
    MI_CpuClear8(info, sizeof(WDSBriefApInfo) * WDS_AP_MAX);
    for (i = 0; i < WDS_AP_MAX; i++) {
        info[i].isValid = FALSE;
    }
    for (i = 0; i < sWdsWork->apNum; i++) {
        if (WDS_GetApInfo(i, &info[i]) == -1) {
            break;
        }
    }
    return 0;
}
