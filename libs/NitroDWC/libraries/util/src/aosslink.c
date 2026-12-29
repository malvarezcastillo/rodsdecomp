#include <util_private.h>

#include <nitroWiFi/wcm.h>

#pragma thumb on

#define AP_WORK_SIZE 0x5890
#define SCAN_OPTIONS (WCM_OPTION_CHANNEL_ALL | WCM_OPTION_SCANTYPE_ACTIVE)
#define NETWORK_MAX 64

typedef struct LinkRate {
    u16 mask;
    u8 value;
} LinkRate;

static LinkRate sRates[] = {{1, 2},   {2, 4},    {4, 11},   {8, 12},   {16, 18},   {32, 22},
                            {64, 24}, {128, 36}, {256, 48}, {512, 72}, {1024, 96}, {2048, 108}};

UtilAllocFunc gUtilAossAlloc;
static void *sWork;
void (*gUtilAossNotify)(int status);
UtilFreeFunc gUtilAossFree;
static OSMessage sMessages[4];
static OSMessageQueue sQueue;
static WMBssDesc sTarget;
static u8 sWep[0x60];

static void UtilAossLink_ConvertBssDesc(const WMBssDesc *desc, UtilAossNetwork *network);
static void UtilAossLink_SetTargetSsid(const UtilAossTarget *target, WMBssDesc *desc);
static void UtilAossLink_SetResult(UtilAossResult *result, const WMBssDesc *desc, BOOL connected);
static void UtilAossLink_ApCallback(int event, void *arg);
static void UtilAossLink_AlarmCallback(void *arg);

static void UtilAossLink_ConvertBssDesc(const WMBssDesc *desc, UtilAossNetwork *network) {
    int i, count;
    network->length = desc->ssidLength;
    MI_CpuCopy16(desc->ssid, network->ssid, WM_SIZE_SSID);
    network->channel = desc->channel;
    MI_CpuCopy16(desc->bssid, network->bssid, WM_SIZE_BSSID);
    count = 0;
    for (i = 0; i < 12; i++) {
        if (sRates[i].mask & desc->rateSet.support) {
            network->rates[count] = sRates[i].value;
            if (sRates[i].mask & desc->rateSet.basic) {
                network->rates[count] |= 0x80;
            }
            count++;
        }
    }
    network->rateCount = count;
    network->beaconPeriod = desc->beaconPeriod;
    if ((desc->capaInfo & 3) == 1) {
        network->type = 1;
    } else if ((desc->capaInfo & 3) == 2) {
        network->type = 2;
    } else {
        network->type = 0;
    }
}

static void UtilAossLink_SetTargetSsid(const UtilAossTarget *target, WMBssDesc *desc) {
    MI_CpuClear16(desc->ssid, WM_SIZE_SSID);
    desc->ssidLength = target->length;
    MI_CpuCopy8(target->ssid, desc->ssid, desc->ssidLength);
}

static void UtilAossLink_SetResult(UtilAossResult *result, const WMBssDesc *desc, BOOL connected) {
    result->connected = connected;
    UtilAossLink_ConvertBssDesc(desc, &result->network);
}

static void UtilAossLink_ApCallback(int event, void *arg) {
    OS_SendMessage(&sQueue, (OSMessage)event, OS_MESSAGE_NOBLOCK);
}

static void UtilAossLink_AlarmCallback(void *arg) {
    OS_SendMessage(&sQueue, arg, OS_MESSAGE_NOBLOCK);
}

int UtilAossLink_Init(UtilAllocFunc alloc, UtilFreeFunc free) {
    OSMessage event;
    OSIntrMode interrupts;
    BOOL waiting = TRUE;
    OS_InitMessageQueue(&sQueue, sMessages, 4);
    if (!alloc || !free) {
        return -1;
    }
    interrupts = OS_DisableInterrupts();
    gUtilAossAlloc = alloc;
    gUtilAossFree = free;
    OS_RestoreInterrupts(interrupts);
    sWork = gUtilAossAlloc(AP_WORK_SIZE);
    if (!sWork) {
        return -1;
    }
    if (!UtilApc_Init(UtilAossLink_ApCallback, sWork, AP_WORK_SIZE)) {
        waiting = FALSE;
    }
    while (waiting) {
        OS_ReceiveMessage(&sQueue, &event, OS_MESSAGE_BLOCK);
        switch ((int)event) {
            case 6:
                return 0;
            case 4:
            case 5:
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            default:
                waiting = FALSE;
                break;
        }
    }
    gUtilAossFree(sWork);
    return -1;
}

int UtilAossLink_Destroy(void) {
    OSMessage event;
    OSIntrMode interrupts;
    BOOL waiting = TRUE;
    int result = -1;
    if (!gUtilAossFree) {
        return result;
    }
    if (!UtilApc_Destroy()) {
        return -1;
    }
    while (waiting) {
        OS_ReceiveMessage(&sQueue, &event, OS_MESSAGE_BLOCK);
        switch ((int)event) {
            case 20:
                waiting = FALSE;
                result = 0;
                gUtilAossFree(sWork);
                break;
            case 4:
            case 5:
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            default:
                waiting = FALSE;
                break;
        }
    }
    interrupts = OS_DisableInterrupts();
    gUtilAossAlloc = NULL;
    gUtilAossFree = NULL;
    OS_RestoreInterrupts(interrupts);
    return result;
}

int UtilAossLink_Disconnect(void) {
    OSMessage event;
    int result = -1;
    BOOL waiting = TRUE;
    if (UtilApc_Disconnect()) {
        do {
            OS_ReceiveMessage(&sQueue, &event, OS_MESSAGE_BLOCK);
            switch ((int)event) {
                case 14:
                    waiting = FALSE;
                    result = 0;
                    break;
                default:
                    waiting = FALSE;
                    break;
            }
        } while (waiting);
    }
    return result;
}

int UtilAossLink_Scan(UtilAossList **output) {
    OSAlarm alarm;
    OSMessage event;
    int result = -1;
    BOOL waiting = TRUE;
    WMBssDesc *current;
    int seen;
    BOOL stopping;
    int count;
    WMBssDesc *descs;
    UtilAossList *list;
    stopping = FALSE;
    count = 0;
    seen = 0;
    if (!gUtilAossAlloc || !gUtilAossFree) {
        return -1;
    }
    current = gUtilAossAlloc(NETWORK_MAX * sizeof(WMBssDesc));
    if (!current) {
        return -1;
    }
    descs = current;
    if (!UtilApc_StartSearch(NULL, NULL, 0, SCAN_OPTIONS)) {
        goto done;
    }
    OS_CreateAlarm(&alarm);
    OS_SetAlarm(&alarm, OS_SecondsToTicks(8), UtilAossLink_AlarmCallback, (void *)19);
    while (waiting) {
        OS_ReceiveMessage(&sQueue, &event, OS_MESSAGE_BLOCK);
        switch ((int)event) {
            case 19:
                if (!stopping) {
                    if (seen != 0) {
                        count = UtilApc_GetApList(current, NETWORK_MAX);
                    }
                    if (!UtilApc_StopSearch()) {
                        goto cancel;
                    }
                    stopping = TRUE;
                }
                break;
            case 5:
                if (stopping) {
                    break;
                }
                if (seen < 8) {
                    seen++;
                    break;
                }
                count = UtilApc_GetApList(current, NETWORK_MAX);
                if (!UtilApc_StopSearch()) {
                    goto cancel;
                }
                stopping = TRUE;
                break;
            case 10:
                waiting = FALSE;
                result = 0;
                break;
            case 4:
            case 8:
            case 18:
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 6:
            case 7:
            case 9:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            default:
                goto cancel;
        }
    }
    if (count != 0) {
        list = gUtilAossAlloc(sizeof(UtilAossList) + sizeof(UtilAossNetwork) * (count - 1));
        if (list) {
            goto populate;
        }
        goto cancel;
    }
    list = gUtilAossAlloc(sizeof(UtilAossList));
    if (!list) {
        goto cancel;
    }
populate:
    *output = list;
    list->count = count;
    for (seen = 0; seen < count; seen++) {
        UtilAossLink_ConvertBssDesc(current, &list->networks[seen]);
        current++;
    }
cancel:
    OS_CancelAlarm(&alarm);
    while (OS_ReceiveMessage(&sQueue, &event, OS_MESSAGE_NOBLOCK) == TRUE) {
    }
done:
    gUtilAossFree(descs);
    return result;
}

// Fake match: the original keeps the key-slot calculation and the empty SSID loop.
#pragma push
#pragma optimization_level 2
#pragma opt_propagation off

int UtilAossLink_Connect(const UtilAossTarget *target, UtilAossResult *output) {
    OSAlarm alarm;
    OSMessage event;
    BOOL waiting = TRUE;
    int result = -1;
    BOOL connecting = FALSE;
    int retries;
    u32 options;
    int i;
    int keyId = 0;
    // The caller supplies either open or shared-key authentication.
    if (target->auth == 0) {
        options = WCM_OPTION_AUTH_OPENSYSTEM;
    } else if (target->auth == 1) {
        options = WCM_OPTION_AUTH_SHAREDKEY;
    }
    options |= WCM_OPTION_POWER_ACTIVE;
    MI_CpuClear8(sWep, sizeof(sWep));
    if (target->keyLength == 5) {
        sWep[0] = WCM_WEPMODE_40;
    } else if (target->keyLength == 13) {
        sWep[0] = WCM_WEPMODE_104;
    } else if (target->keyLength == 16) {
        sWep[0] = WCM_WEPMODE_128;
    } else {
        return -1;
    }
    sWep[1] = keyId;
    MI_CpuCopy8(target->key, &sWep[2 + 20 * keyId], target->keyLength);
    WCM_ClearApList();
    if (!UtilApc_StartSearch(NULL, target->ssid, target->length, SCAN_OPTIONS)) {
        goto done;
    }
    retries = 0;
    OS_CreateAlarm(&alarm);
    OS_SetAlarm(&alarm, OS_SecondsToTicks(8), UtilAossLink_AlarmCallback, (void *)18);
    while (waiting) {
        OS_ReceiveMessage(&sQueue, &event, OS_MESSAGE_BLOCK);
        switch ((int)event) {
            case 18:
                if (!connecting) {
                    waiting = FALSE;
                }
                break;
            case 19:
                // An old scan alarm can arrive while connecting.
                if (connecting) {
                    continue;
                }
                break;
            case 5:
                if (connecting) {
                    break;
                }
                OS_CancelAlarm(&alarm);
                if (UtilApc_GetApList(&sTarget, 1) != 1) {
                    waiting = FALSE;
                    break;
                }
                UtilAossLink_SetTargetSsid(target, &sTarget);
                for (i = 0; i < sTarget.ssidLength; i++) {
                }
                if (!UtilApc_Connect(&sTarget, sWep, options)) {
                    waiting = FALSE;
                    break;
                }
                connecting = TRUE;
                break;
            case 10:
                UtilAossLink_SetTargetSsid(target, &sTarget);
                if (!UtilApc_Connect(&sTarget, sWep, options)) {
                    waiting = FALSE;
                }
                break;
            case 12:
                waiting = FALSE;
                result = 0;
                break;
            case 13:
                retries++;
                if (retries < 3) {
                    if (!UtilApc_Connect(&sTarget, sWep, options)) {
                        waiting = FALSE;
                    }
                } else {
                    waiting = FALSE;
                }
                break;

            case 0:
            case 1:
            case 2:
            case 3:
            case 6:
            case 7:
            case 9:
            case 11:
            case 14:
            case 15:
            case 16:
            case 17:
            default:
                waiting = FALSE;
                break;
            case 4:
            case 8:
                break;
        }
    }
    OS_CancelAlarm(&alarm);
    while (OS_ReceiveMessage(&sQueue, &event, OS_MESSAGE_NOBLOCK) == TRUE) {
    }
done:
    UtilAossLink_SetResult(output, &sTarget, result == 0);
    return result;
}

#pragma pop

void UtilAossLink_Sleep(u32 ms) {
    OS_Sleep(ms);
}

int UtilAossLink_NotifyStatus(int status) {
    if (gUtilAossNotify) {
        gUtilAossNotify(status);
    }
    return 0;
}
