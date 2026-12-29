#include <nitro.h>
#include <nitroWiFi.h>
#include <ac/dwc_ac_private.h>

static const u32 sAcChannelOptions[] = {
    WCM_OPTION_CHANNEL_1,  WCM_OPTION_CHANNEL_2,  WCM_OPTION_CHANNEL_3,  WCM_OPTION_CHANNEL_4, WCM_OPTION_CHANNEL_5,
    WCM_OPTION_CHANNEL_6,  WCM_OPTION_CHANNEL_7,  WCM_OPTION_CHANNEL_8,  WCM_OPTION_CHANNEL_9, WCM_OPTION_CHANNEL_10,
    WCM_OPTION_CHANNEL_11, WCM_OPTION_CHANNEL_12, WCM_OPTION_CHANNEL_13,
};

static s8 DWCi_AC_GetSearchChannel(u8 number);
static u8 DWCi_AC_StartBeaconSearch(DWCACWork *work);
static u8 DWCi_AC_UpdateBeaconSearch(DWCACWork *work);
static u8 DWCi_AC_RestartBeaconSearch(DWCACWork *work);
static u8 DWCi_AC_UpdateFoundSearch(DWCACWork *work);
static u8 DWCi_AC_UpdateListSearch(DWCACWork *work);
static u8 DWCi_AC_StartNextSearch(DWCACWork *work, u8 phase);
static u8 DWCi_AC_SelectFoundAp(DWCACWork *work, u8 phase);
static u8 DWCi_AC_StartListSearch(DWCACWork *work);
static void DWCi_AC_SearchChannel(const void *bssid, const void *essid, int channel, u32 option);

u8 DWCi_AC_ProcessSearch(void) {
    DWCACWork *work = DWCi_AC_GetWork(DWC_AC_WORK_MAIN);
    u8 phase = DWCi_AC_GetPhase();
    s32 wcmPhase = WCM_GetPhase();

    if (phase == DWC_AC_PHASE_SEARCH_START && wcmPhase == WCM_PHASE_IDLE) {
        phase = DWCi_AC_StartBeaconSearch(work);
    } else if (phase == DWC_AC_PHASE_SEARCH_END) {
        phase = DWCi_AC_SelectFoundAp(work, phase);
    } else if (wcmPhase == WCM_PHASE_IDLE || wcmPhase == WCM_PHASE_SEARCH) {
        phase = DWCi_AC_SelectFoundAp(work, phase);
        if (phase != DWC_AC_PHASE_CONNECT_START) {
            if (phase == DWC_AC_PHASE_SEARCH_BEACON) {
                phase = DWCi_AC_UpdateBeaconSearch(work);
            } else if (phase == DWC_AC_PHASE_SEARCH_FOUND) {
                phase = DWCi_AC_UpdateFoundSearch(work);
            } else if (phase == DWC_AC_PHASE_SEARCH_LIST) {
                phase = DWCi_AC_UpdateListSearch(work);
            }
        }
    }
    return phase;
}

void DWCi_AC_AddSearchChannel(u16 channel) {
    DWCACWork *work = DWCi_AC_GetWork(DWC_AC_WORK_MAIN);

    if (channel > 13) {
        channel = 13;
    }
    work->channelBits |= 1 << (channel - 1);
}

static s8 DWCi_AC_GetSearchChannel(u8 number) {
    DWCACWork *work = DWCi_AC_GetWork(DWC_AC_WORK_MAIN);
    u8 i;
    u8 count;

    if (work->channelBits == 0) {
        return -1;
    }
    for (i = 0, count = 0; i < 13; i++) {
        if (work->channelBits & (1 << i)) {
            if (count == number) {
                return i;
            }
            count++;
        }
    }
    return -1;
}

static inline void SearchAll(DWCACWork *work) {
    work->tick = OS_GetTick();
    DWCi_AC_SearchChannel(WCM_BSSID_ANY, WCM_ESSID_ANY, work->channel, WCM_OPTION_SCANTYPE_PASSIVE);
}

static inline void SearchFound(DWCACWork *work) {
    work->tick = OS_GetTick();
    DWCi_AC_SearchChannel(work->bss[work->searchIndex].bssid, work->bss[work->searchIndex].ssid,
                          work->bss[work->searchIndex].channel - 1, WCM_OPTION_SCANTYPE_ACTIVE);
}

static inline void SearchList(DWCACWork *work) {
    work->tick = OS_GetTick();
    DWCi_AC_SearchChannel(WCM_BSSID_ANY, work->search[work->searchIndex].ssid, work->channel,
                          WCM_OPTION_SCANTYPE_ACTIVE);
}

void DWCi_AC_StartSearch(u8 phase) {
    DWCACWork *work = DWCi_AC_GetWork(DWC_AC_WORK_MAIN);

    switch (phase) {
        case DWC_AC_PHASE_SEARCH_BEACON:
            SearchAll(work);
            break;
        case DWC_AC_PHASE_SEARCH_FOUND:
            SearchFound(work);
            break;
        case DWC_AC_PHASE_SEARCH_LIST:
            SearchList(work);
            break;
    }
}

static u8 DWCi_AC_StartBeaconSearch(DWCACWork *work) {
    work->tick = OS_GetTick();
    work->channel = 0;
    SearchAll(work);
    return DWC_AC_PHASE_SEARCH_BEACON;
}

static u8 DWCi_AC_UpdateBeaconSearch(DWCACWork *work) {
    if (OS_TicksToMilliSeconds(OS_GetTick() - work->tick) >= 300) {
        work->channel += 2;
        if (work->channel >= 13) {
            return DWCi_AC_StartNextSearch(work, DWC_AC_PHASE_SEARCH_BEACON);
        }
        SearchAll(work);
    }
    return DWC_AC_PHASE_SEARCH_BEACON;
}

static u8 DWCi_AC_RestartBeaconSearch(DWCACWork *work) {
    work->retryCount = 0;
    work->searchCount++;
    DWCi_AC_MakeSearchList(0);
    work->channel = 1;
    return DWC_AC_PHASE_SEARCH_BEACON;
}

static u8 DWCi_AC_UpdateFoundSearch(DWCACWork *work) {
    if (OS_TicksToMilliSeconds(OS_GetTick() - work->tick) >= 150 || work->found[work->searchIndex].searched == TRUE) {
        work->found[work->searchIndex].searched = TRUE;
        for (; work->searchIndex < work->foundNum; work->searchIndex++) {
            if (!work->found[work->searchIndex].searched) {
                break;
            }
        }
        if (work->foundNum <= work->searchIndex) {
            work->searchIndex = 0;
            return DWCi_AC_StartNextSearch(work, DWC_AC_PHASE_SEARCH_FOUND);
        }
        SearchFound(work);
    }
    return DWC_AC_PHASE_SEARCH_FOUND;
}

static u8 DWCi_AC_UpdateListSearch(DWCACWork *work) {
    if (OS_TicksToMilliSeconds(OS_GetTick() - work->tick) >= 150 || work->search[work->searchIndex].found == TRUE) {
        work->search[work->searchIndex].found = FALSE;
        work->searchIndex++;
        if (work->searchNum <= work->searchIndex) {
            work->retryCount++;
            work->searchIndex = 0;
            work->channel = DWCi_AC_GetSearchChannel(work->retryCount);
        }
        if (work->channel < 0) {
            work->retryCount = 0;
            return DWCi_AC_StartNextSearch(work, DWC_AC_PHASE_SEARCH_LIST);
        }
        SearchList(work);
    }
    return DWC_AC_PHASE_SEARCH_LIST;
}

static u8 DWCi_AC_StartNextSearch(DWCACWork *work, u8 phase) {
    switch (phase) {
        case DWC_AC_PHASE_SEARCH_BEACON:
            if (work->foundNum != 0 || work->channelBits != 0) {
                if (DWCi_AC_MakeSearchList(1)) {
                    phase = DWC_AC_PHASE_SEARCH_FOUND;
                } else {
                    phase = DWCi_AC_StartListSearch(work);
                }
            } else if (work->searchCount >= 1) {
                phase = DWC_AC_PHASE_SEARCH_END;
            } else {
                phase = DWCi_AC_RestartBeaconSearch(work);
            }
            break;
        case DWC_AC_PHASE_SEARCH_FOUND:
            phase = DWCi_AC_StartListSearch(work);
            break;
        case DWC_AC_PHASE_SEARCH_LIST:
            if (work->searchCount >= 1) {
                phase = DWC_AC_PHASE_SEARCH_END;
            } else {
                phase = DWCi_AC_RestartBeaconSearch(work);
            }
            break;
    }
    DWCi_AC_StartSearch(phase);
    return phase;
}

static u8 DWCi_AC_SelectFoundAp(DWCACWork *work, u8 phase) {
    u8 i;

    if (phase == DWC_AC_PHASE_CLOSE) {
        return phase;
    }
    for (i = 0; i < work->foundNum; i++) {
        if (work->found[i].result == DWC_AC_FOUND_NONE) {
            break;
        }
    }
    if (phase == DWC_AC_PHASE_SEARCH_END) {
        if (work->foundNum == i) {
            if (i == 0) {
                DWCi_AC_SetError(5);
            } else {
                DWCi_AC_SetError(6);
            }
            return DWC_AC_PHASE_CLOSE;
        }
    } else {
        if (work->foundNum == 0) {
            return phase;
        }
        if (work->foundNum == i) {
            return phase;
        }
        if (work->found[i].rssi < 20) {
            return phase;
        }
    }
    work->foundIndex = i;
    if (WCM_EndSearchAsync() != WCM_RESULT_FAILURE) {
        work->searchPhase = phase;
        phase = DWC_AC_PHASE_CONNECT_START;
    }
    return phase;
}

static u8 DWCi_AC_StartListSearch(DWCACWork *work) {
    if (work->channelBits != 0) {
        if (DWCi_AC_MakeSearchList(2)) {
            work->channel = DWCi_AC_GetSearchChannel(0);
            return DWC_AC_PHASE_SEARCH_LIST;
        }
    }
    if (work->searchCount >= 1) {
        return DWC_AC_PHASE_SEARCH_END;
    }
    return DWCi_AC_RestartBeaconSearch(work);
}

static void DWCi_AC_SearchChannel(const void *bssid, const void *essid, int channel, u32 option) {
    if (channel > 12) {
        channel = 12;
    }
    WCM_SearchAsync((void *)bssid, (void *)essid, option | sAcChannelOptions[channel]);
}
