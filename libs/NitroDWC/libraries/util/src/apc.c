#include <util_private.h>

#include <nitroWiFi/wcm.h>

#pragma thumb on

enum { AP_OFF, AP_INITIALIZED, AP_CLEANUP, AP_IDLE, AP_WAIT_IDLE, AP_SEARCHING, AP_SEARCH, AP_CONNECTED, AP_CONNECT };

typedef struct ApControl {
    u32 searchOptions;
    WCMConfig *config;
    u32 connectOptions;
    void *bssid;
    void *ssid;
    int state;
    UtilApCallback callback;
    WMBssDesc *target;
    void *wep;
} ApControl;

static void *sWork;
static ApControl sAp;
static u8 sBssid[WCM_BSSID_SIZE];
static u8 sSsid[WCM_ESSID_SIZE];

static inline void Notify(int event) {
    if (sAp.callback) {
        sAp.callback(event, NULL);
    }
}

static void func_ov062_0217b6b0(WCMNotice *notice);
static BOOL func_ov062_0217b968(void);

static void func_ov062_0217b6b0(WCMNotice *notice) {
    if (notice == NULL) {
        return;
    }
    switch (notice->notify) {
        case WCM_NOTIFY_STARTUP:
            if (notice->result == WCM_RESULT_SUCCESS) {
                if (sAp.state == AP_WAIT_IDLE) {
                    sAp.state = AP_IDLE;
                    Notify(6);
                } else if (sAp.state == AP_SEARCH) {
                    if (WCM_SearchAsync(sAp.bssid, sAp.ssid, sAp.searchOptions) != WCM_RESULT_ACCEPT) {
                        sAp.state = AP_IDLE;
                        Notify(2);
                    }
                }

                else if (sAp.state == AP_CONNECT) {
                    if (WCM_ConnectAsync(sAp.target, sAp.wep, sAp.connectOptions) != WCM_RESULT_ACCEPT) {
                        sAp.state = AP_IDLE;
                        Notify(2);
                    }
                }

            } else {
                sAp.state = AP_INITIALIZED;
                Notify(2);
            }
            break;
        case WCM_NOTIFY_BEGIN_SEARCH:
            if (notice->result == WCM_RESULT_SUCCESS) {
                if (sAp.state == AP_SEARCH) {
                    sAp.state = AP_SEARCHING;
                    Notify(8);
                }
            } else {
                sAp.state = AP_IDLE;
                Notify(9);
            }
            break;
        case WCM_NOTIFY_CONNECT:
            if (notice->result == WCM_RESULT_SUCCESS) {
                if (sAp.state == AP_CONNECT) {
                    sAp.state = AP_CONNECTED;
                    Notify(12);
                }
            } else {
                sAp.state = AP_IDLE;
                Notify(13);
            }
            break;
        case WCM_NOTIFY_END_SEARCH:
            if (notice->result == WCM_RESULT_SUCCESS) {
                if (sAp.state == AP_WAIT_IDLE) {
                    sAp.state = AP_IDLE;
                    Notify(10);
                } else if (sAp.state == AP_SEARCH) {
                    if (WCM_SearchAsync(sAp.bssid, sAp.ssid, sAp.searchOptions) != WCM_RESULT_ACCEPT) {
                        sAp.state = AP_IDLE;
                        Notify(2);
                    }
                } else if (sAp.state == AP_CLEANUP) {
                    if (WCM_CleanupAsync() != WCM_RESULT_ACCEPT) {
                        sAp.state = AP_IDLE;
                        Notify(2);
                    }
                } else if (sAp.state == AP_CONNECT) {
                    if (WCM_ConnectAsync(sAp.target, sAp.wep, sAp.connectOptions) != WCM_RESULT_ACCEPT) {
                        sAp.state = AP_IDLE;
                        Notify(2);
                    }
                }

            } else {
                sAp.state = AP_IDLE;
                Notify(11);
            }
            break;
        case WCM_NOTIFY_DISCONNECT:
            if (notice->result == WCM_RESULT_SUCCESS) {
                if (sAp.state == AP_WAIT_IDLE) {
                    sAp.state = AP_IDLE;
                    Notify(14);
                } else if (sAp.state == AP_SEARCH) {
                    if (WCM_SearchAsync(sAp.bssid, sAp.ssid, sAp.searchOptions) != WCM_RESULT_ACCEPT) {
                        sAp.state = AP_IDLE;
                        Notify(2);
                    }
                } else if (sAp.state == AP_CLEANUP) {
                    if (WCM_CleanupAsync() != WCM_RESULT_ACCEPT) {
                        sAp.state = AP_IDLE;
                        Notify(2);
                    }
                } else if (sAp.state == AP_CONNECT) {
                    if (WCM_ConnectAsync(sAp.target, sAp.wep, sAp.connectOptions) != WCM_RESULT_ACCEPT) {
                        sAp.state = AP_IDLE;
                        Notify(2);
                    }
                } else {
                    sAp.state = AP_IDLE;
                }
            } else {
                sAp.state = AP_IDLE;
                Notify(15);
            }
            break;
        case WCM_NOTIFY_CLEANUP:
            if (notice->result == WCM_RESULT_SUCCESS) {
                if (sAp.state == AP_CLEANUP) {
                    WCM_Finish();
                    sAp.state = AP_OFF;
                    Notify(20);
                }
            } else {
                sAp.state = AP_IDLE;
                Notify(2);
            }
            break;
        case WCM_NOTIFY_FOUND_AP:
            if (sAp.state == AP_SEARCHING) {
                Notify(5);
            }
            break;
        case WCM_NOTIFY_COMMON:
        default:
            Notify(1);
            break;
    }
}

static BOOL func_ov062_0217b968(void) {
    switch (sAp.state) {
        case AP_SEARCHING:
            if (WCM_SearchAsync(NULL, NULL, 0) != WCM_RESULT_ACCEPT) {
                return FALSE;
            }
            break;
        case AP_CONNECTED:
            if (WCM_DisconnectAsync() != WCM_RESULT_ACCEPT) {
                return FALSE;
            }
            break;
        case AP_INITIALIZED:
            if (WCM_StartupAsync(sAp.config, func_ov062_0217b6b0) != WCM_RESULT_ACCEPT) {
                return FALSE;
            }
            break;
        case AP_OFF:
        case AP_CLEANUP:
        case AP_IDLE:
        case AP_WAIT_IDLE:
        case AP_SEARCH:
        case AP_CONNECT:
        default:
            return FALSE;
    }
    return TRUE;
}

int func_ov062_0217b9d0(WMBssDesc *list, int capacity) {
    int i, count;
    WCM_LockApList(WCM_APLIST_LOCK);
    count = WCM_CountApList();
    if (count > 0) {
        for (i = 0; i < count; i++) {
            if (i >= capacity) {
                break;
            }
            MI_CpuCopy32(WCM_PointApList((u16)i), &list[i], sizeof(WMBssDesc));
        }
    }
    WCM_LockApList(WCM_APLIST_UNLOCK);
    return count;
}

BOOL func_ov062_0217ba14(const u8 *bssid, const u8 *ssid, int length, u32 options) {
    int i;
    OSIntrMode interrupts = OS_DisableInterrupts();
    sAp.searchOptions = options;
    if (bssid) {
        for (i = 0; i < WCM_BSSID_SIZE; i++) {
            sBssid[i] = *bssid++;
        }
        sAp.bssid = sBssid;
    } else {
        MI_CpuFill8(sBssid, 0xff, sizeof(sBssid));
        sAp.bssid = WCM_BSSID_ANY;
    }
    if (ssid && length > 0 && length <= WCM_ESSID_SIZE) {
        for (i = 0; i < length; i++) {
            sSsid[i] = *ssid++;
        }
        for (; i < WCM_ESSID_SIZE; i++) {
            sSsid[i] = 0;
        }
        sAp.ssid = sSsid;
    } else {
        MI_CpuFill8(sSsid, 0xff, sizeof(sSsid));
        sAp.ssid = WCM_ESSID_ANY;
    }
    if (sAp.state == AP_IDLE) {
        if (WCM_SearchAsync(sAp.bssid, sAp.ssid, sAp.searchOptions) == WCM_RESULT_ACCEPT) {
            sAp.state = AP_SEARCH;
            OS_RestoreInterrupts(interrupts);
            return TRUE;
        }
    } else if (func_ov062_0217b968() == TRUE) {
        sAp.state = AP_SEARCH;
        OS_RestoreInterrupts(interrupts);
        return TRUE;
    }
    OS_RestoreInterrupts(interrupts);
    return FALSE;
}

BOOL func_ov062_0217bb04(void) {
    OSIntrMode interrupts = OS_DisableInterrupts();
    if (sAp.state == AP_SEARCHING && WCM_SearchAsync(NULL, NULL, 0) == WCM_RESULT_ACCEPT) {
        sAp.state = AP_WAIT_IDLE;
        OS_RestoreInterrupts(interrupts);
        return TRUE;
    }
    OS_RestoreInterrupts(interrupts);
    return FALSE;
}

BOOL func_ov062_0217bb40(void) {
    OSIntrMode interrupts = OS_DisableInterrupts();
    if (sAp.state == AP_CONNECTED && WCM_DisconnectAsync() == WCM_RESULT_ACCEPT) {
        sAp.state = AP_WAIT_IDLE;
        OS_RestoreInterrupts(interrupts);
        return TRUE;
    }
    OS_RestoreInterrupts(interrupts);
    return FALSE;
}

BOOL func_ov062_0217bb78(void) {
    OSIntrMode interrupts = OS_DisableInterrupts();
    if (sAp.state == AP_IDLE) {
        if (WCM_CleanupAsync() != WCM_RESULT_ACCEPT) {
            OS_RestoreInterrupts(interrupts);
            return FALSE;
        }
        sAp.state = AP_CLEANUP;
        OS_RestoreInterrupts(interrupts);
        return TRUE;
    }
    if (func_ov062_0217b968() == TRUE) {
        sAp.state = AP_CLEANUP;
        OS_RestoreInterrupts(interrupts);
        return TRUE;
    }
    OS_RestoreInterrupts(interrupts);
    return FALSE;
}

BOOL func_ov062_0217bbd0(const WMBssDesc *target, const void *wep, u32 options) {
    OSIntrMode interrupts = OS_DisableInterrupts();
    sAp.connectOptions = options;
    if (wep) {
        MI_CpuCopy8(wep, sAp.wep, WCM_WEP_SIZE);
    } else {
        MI_CpuClear8(sAp.wep, WCM_WEP_SIZE);
    }
    MI_CpuCopy32(target, sAp.target, sizeof(WMBssDesc));
    if (func_ov062_0217b968() == TRUE) {
        sAp.state = AP_CONNECT;
        OS_RestoreInterrupts(interrupts);
        return TRUE;
    }
    if (sAp.state == AP_IDLE && WCM_ConnectAsync(sAp.target, sAp.wep, sAp.connectOptions) == WCM_RESULT_ACCEPT) {
        sAp.state = AP_CONNECT;
        OS_RestoreInterrupts(interrupts);
        return TRUE;
    }
    OS_RestoreInterrupts(interrupts);
    return FALSE;
}

BOOL func_ov062_0217bc54(UtilApCallback callback, void *buffer, u32 size) {
    OSIntrMode interrupts = OS_DisableInterrupts();
    u32 ptr;
    sAp.wep = buffer;
    ptr = ((u32)buffer + WCM_WEP_SIZE + 3) & ~3;
    sAp.config = (WCMConfig *)ptr;
    ptr = (ptr + sizeof(WCMConfig) + 31) & ~31;
    sWork = (void *)ptr;
    ptr = (ptr + WCM_WORK_SIZE + 31) & ~31;
    sAp.target = (WMBssDesc *)ptr;
    ptr = (ptr + sizeof(WMBssDesc) + 31) & ~31;
    sAp.config->pbdbuffer = (void *)ptr;
    sAp.config->nbdbuffer = (u32)buffer + size - (u32)sAp.config->pbdbuffer;
    sAp.config->nbdmode = WCM_APLIST_MODE_IGNORE;
    sAp.config->dmano = 3;
    sAp.callback = callback;
    if (sAp.state == AP_OFF) {
        if (WCM_Init(sWork, WCM_WORK_SIZE) != WCM_RESULT_SUCCESS) {
            OS_RestoreInterrupts(interrupts);
            return FALSE;
        }
        sAp.state = AP_INITIALIZED;
    }
    if (sAp.state == AP_INITIALIZED) {
        if (WCM_StartupAsync(sAp.config, func_ov062_0217b6b0) != WCM_RESULT_ACCEPT) {
            OS_RestoreInterrupts(interrupts);
            return FALSE;
        }
        sAp.state = AP_WAIT_IDLE;
        OS_RestoreInterrupts(interrupts);
        return TRUE;
    }
    OS_RestoreInterrupts(interrupts);
    return FALSE;
}
