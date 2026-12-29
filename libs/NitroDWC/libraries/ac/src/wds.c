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

static const char data_ov062_021c6794[4] = "!SDW";
static WDSWork *data_ov062_021cf5b4;

static u8 func_ov062_0216430c(u16 rssi);
static void func_ov062_02164320(void *arg);

static u8 func_ov062_0216430c(u16 rssi) {
    if (rssi & 2) {
        return rssi >> 2;
    }
    return (rssi >> 2) + 25;
}

static void func_ov062_02164320(void *arg) {
    WMStartScanExCallback *result = arg;
    u32 i;
    u32 j;
    BOOL found;
    WDSGameInfo *gameInfo;
    WDSApInfo *info;
    u8 key[8];
    u16 crc;

    DC_InvalidateRange(data_ov062_021cf5b4->scanBuf, WDS_SCAN_BUF_SIZE);

    if (result->errcode == WM_ERRCODE_SUCCESS && result->state == WM_STATECODE_PARENT_FOUND) {
        for (i = 0; i < result->bssDescCount; i++) {
            gameInfo = (WDSGameInfo *)&result->bssDesc[i]->gameInfo;
            if (gameInfo->magicNumber != 1 || gameInfo->ggid != WDS_GGID) {
                continue;
            }

            found = FALSE;
            for (j = 0; j < data_ov062_021cf5b4->apNum; j++) {
                u16 apId = data_ov062_021cf5b4->apId[j];

                if (apId == gameInfo->apId) {
                    found = TRUE;
                    break;
                }
            }
            if (found == TRUE) {
                continue;
            }

            MI_CpuCopy8(&gameInfo->info, &data_ov062_021cf5b4->apInfo[data_ov062_021cf5b4->apIndex], sizeof(WDSApInfo));

            MI_CpuCopy8(data_ov062_021c6794, key, sizeof(data_ov062_021c6794));
            MI_CpuCopy8(&result->bssDesc[i]->bssid[2], &key[4], 4);
            CRYPTO_RC4Init(&data_ov062_021cf5b4->rc4Context, key, sizeof(key));
            CRYPTO_RC4Encrypt(&data_ov062_021cf5b4->rc4Context,
                              &data_ov062_021cf5b4->apInfo[data_ov062_021cf5b4->apIndex], sizeof(WDSApInfo),
                              &data_ov062_021cf5b4->apInfo[data_ov062_021cf5b4->apIndex]);

            info = &data_ov062_021cf5b4->apInfo[data_ov062_021cf5b4->apIndex];
            MATHi_CRC16UpdateRev(&data_ov062_021cf5b4->crcTable, &data_ov062_021cf5b4->crcContext, info,
                                 sizeof(WDSApInfo) - sizeof(u16));
            crc = MATH_CalcCRC16(&data_ov062_021cf5b4->crcTable, info, sizeof(WDSApInfo) - sizeof(u16));
            if (crc != data_ov062_021cf5b4->apInfo[data_ov062_021cf5b4->apIndex].crc &&
                data_ov062_021cf5b4->apInfo[data_ov062_021cf5b4->apIndex].crc != 0) {
                MI_CpuClear8(&data_ov062_021cf5b4->apInfo[data_ov062_021cf5b4->apIndex], sizeof(WDSApInfo));
                continue;
            }

            data_ov062_021cf5b4->rssi[data_ov062_021cf5b4->apIndex] = func_ov062_0216430c(result->bssDesc[i]->rssi & 0xff);
            data_ov062_021cf5b4->apId[data_ov062_021cf5b4->apIndex] = ((WDSGameInfo *)&result->bssDesc[i]->gameInfo)->apId;
            data_ov062_021cf5b4->apIndex = (data_ov062_021cf5b4->apIndex + 1) % WDS_AP_MAX;
            data_ov062_021cf5b4->apNum++;
            if (data_ov062_021cf5b4->apNum > WDS_AP_MAX) {
                data_ov062_021cf5b4->apNum = WDS_AP_MAX;
            }
        }
    }

    data_ov062_021cf5b4->state = WDS_STATE_STOPPED;
    if (data_ov062_021cf5b4->callback != NULL) {
        data_ov062_021cf5b4->callback(result);
    }
}

int func_ov062_0216460c(void) {
    return MATH_ROUNDUP(sizeof(WDSWork), 32);
}

int func_ov062_02164618(void *work, WMCallbackFunc callback, u16 dmaNo, BOOL blink) {
    int result;

    if (callback == NULL) {
        return -1;
    }
    data_ov062_021cf5b4 = work;
    MI_CpuClear8(data_ov062_021cf5b4, func_ov062_0216460c());
    data_ov062_021cf5b4->state = WDS_STATE_READY;
    data_ov062_021cf5b4->crcContext = 0;
    MATHi_CRC16InitTableRev(&data_ov062_021cf5b4->crcTable, 0xa001);
    result = WM_InitializeForListening(data_ov062_021cf5b4, callback, dmaNo, blink);
    if (result == WM_ERRCODE_OPERATING) {
        return 0;
    }
    return result;
}

int func_ov062_021646b0(WMCallbackFunc callback) {
    int result;

    if (callback == NULL) {
        return -1;
    }
    data_ov062_021cf5b4->state = WDS_STATE_END;
    data_ov062_021cf5b4 = NULL;
    result = WM_End(callback);
    if (result == WM_ERRCODE_OPERATING) {
        return 0;
    }
    return result;
}

int func_ov062_021646f0(WMCallbackFunc callback) {
    int result;

    if (callback == NULL) {
        return -1;
    }
    data_ov062_021cf5b4->scanParam.scanBuf = (WMBssDesc *)data_ov062_021cf5b4->scanBuf;
    data_ov062_021cf5b4->scanParam.scanBufSize = WDS_SCAN_BUF_SIZE;
    data_ov062_021cf5b4->scanParam.channelList = WM_GetAllowedChannel();
    data_ov062_021cf5b4->scanParam.maxChannelTime = WM_GetDispersionScanPeriod();
    data_ov062_021cf5b4->scanParam.scanType = WM_SCANTYPE_PASSIVE;
    MI_CpuFill8(data_ov062_021cf5b4->scanParam.bssid, 0xff, sizeof(data_ov062_021cf5b4->scanParam.bssid));
    data_ov062_021cf5b4->callback = callback;
    data_ov062_021cf5b4->state = WDS_STATE_SCANNING;
    result = WM_StartScanEx(func_ov062_02164320, &data_ov062_021cf5b4->scanParam);
    if (result == WM_ERRCODE_OPERATING) {
        return 0;
    }
    return result;
}

int func_ov062_021647b8(WMCallbackFunc callback) {
    int result;

    if (callback == NULL) {
        return -1;
    }
    data_ov062_021cf5b4->state = WDS_STATE_STOPPED;
    result = WM_EndScan(callback);
    if (result == WM_ERRCODE_OPERATING) {
        return 0;
    }
    return result;
}

int func_ov062_021647f0(int index, WDSBriefApInfo *info) {
    if (data_ov062_021cf5b4->state != WDS_STATE_STOPPED) {
        return -1;
    }
    if (index < 0 || index >= data_ov062_021cf5b4->apNum) {
        return -1;
    }
    MI_CpuClear8(info, sizeof(WDSBriefApInfo));
    info->isValid = TRUE;
    info->rssi = data_ov062_021cf5b4->rssi[index];
    MI_CpuCopy8(&data_ov062_021cf5b4->apInfo[index], &info->info, sizeof(WDSApInfo));
    return 0;
}

int func_ov062_0216488c(WDSBriefApInfo *info) {
    int i;

    if (data_ov062_021cf5b4->state != WDS_STATE_STOPPED) {
        return -1;
    }
    MI_CpuClear8(info, sizeof(WDSBriefApInfo) * WDS_AP_MAX);
    for (i = 0; i < WDS_AP_MAX; i++) {
        info[i].isValid = FALSE;
    }
    for (i = 0; i < data_ov062_021cf5b4->apNum; i++) {
        if (func_ov062_021647f0(i, &info[i]) == -1) {
            break;
        }
    }
    return 0;
}
