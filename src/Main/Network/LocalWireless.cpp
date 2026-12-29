#include "Network/Network.hpp"
#include "System/Memory.hpp"

static LocalWireless *sInstance;
static u16 *sSend;
static u16 *sReceive;

ATTRIBUTE_ALIGN(32) WMScanParam gScanParam;
static ATTRIBUTE_ALIGN(32) WMParentParam sParent;
ATTRIBUTE_ALIGN(32) u16 gUserGameInfo[42];
static ATTRIBUTE_ALIGN(32) WMBssDesc sScanResult;
ATTRIBUTE_ALIGN(32) WMBssDesc gParents[3];
ATTRIBUTE_ALIGN(32) WMDataSharingInfo gSharing;
static ATTRIBUTE_ALIGN(32) u8 sWork[WM_SYSTEM_BUF_SIZE];
ATTRIBUTE_ALIGN(32) WMDataSet gDataSet;

static const u32 GameId = 0x401088;

static void OnInit(void *arg);
static void OnReset(void *arg);
static void OnMeasure(void *arg);
static void OnSetParent(void *arg);
static void OnStartParent(void *arg);
static void OnStartParentMP(void *arg);
static void OnGameInfo(void *arg);
static void OnEntry(void *arg);
static void OnDisconnectChildren(void *arg);
static void OnEndParentMP(void *arg);
static void OnEndParent(void *arg);
static void OnScan(void *arg);
static void OnEndScan(void *arg);
static void OnConnect(void *arg);
static void OnStartChildMP(void *arg);
static void OnEndChildMP(void *arg);
static void OnDisconnect(void *arg);
static void OnEnd(void *arg);

LocalWireless::LocalWireless() :
    mUnk_00(),
    mClosing(),
    mMode(),
    mState(),
    mPending(),
    mStopRequested(),
    mTgid(),
    mParent(),
    mChannel(),
    mEntry(),
    mUnk_17(),
    mChannels(),
    mBusyRatio(100),
    mScanTimeout(),
    mFound(),
    mParentIndex(),
    mSsid(),
    mAid(),
    mCharacter(0xffff),
    mAidBitmap(),
    mReceived(),
    mUnk_44() {
    sReceive = NULL;
    sSend    = NULL;
}

LocalWireless::~LocalWireless() {
    if (sSend) {
        delete[] sSend;
        sSend = NULL;
    }
    if (sReceive) {
        delete[] sReceive;
        sReceive = NULL;
    }
}

void LocalWireless::SetInstance(LocalWireless *instance) {
    sInstance = instance;
}

void LocalWireless::ClearInstance() {
    sInstance = NULL;
}

LocalWireless *LocalWireless::GetInstance() {
    return sInstance;
}

void LocalWireless::Initialize() {
    SetPending(InitRequest, true);
    WMErrCode result = WM_Initialize(sWork, OnInit, 2);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(29);
        SetPending(InitRequest, false);
    }
}

void LocalWireless::ResetChannels() {
    SetPending(ResetRequest, true);
    WMErrCode result = WM_Reset(OnReset);
    if (result == WM_ERRCODE_OPERATING) {
        mChannels = WM_GetAllowedChannel();
        mTgid     = WM_GetNextTgid();
        WM_SetLifeTime(NULL, 0xffff, 40, 5, 40);
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(29);
        SetPending(ResetRequest, false);
    }
}

void LocalWireless::MeasureChannel() {
    MI_CpuClear8(gParents, sizeof(gParents));
    u8 channel    = 0;
    mFound        = 0;
    u16 available = mChannels;
    if (!available) {
        SetState(5);
        return;
    }
    u8 i = 0;
    do {
        if (available & (1 << i)) {
            channel = i + 1;
            mChannels &= ~(1 << i);
            break;
        }
    } while (++i < 14);
    SetPending(MeasureRequest, true);
    WMErrCode result = WM_MeasureChannel(OnMeasure, 0, 0, channel, 30);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(29);
        SetPending(MeasureRequest, false);
    }
}

void LocalWireless::SetParentParameters() {
    sParent.userGameInfo       = gUserGameInfo;
    sParent.userGameInfoLength = 42;
    sParent.ggid               = GameId;
    sParent.tgid               = mTgid;
    sParent.entryFlag          = TRUE;
    sParent.maxEntry           = 2;
    sParent.multiBootFlag      = FALSE;
    sParent.KS_Flag            = FALSE;
    sParent.CS_Flag            = FALSE;
    sParent.beaconPeriod       = WM_GetDispersionBeaconPeriod();
    sParent.channel            = mChannel;
    sParent.parentMaxSize      = WM_DS_DATA_SIZE;
    sParent.childMaxSize       = 168;
    SetPending(SetParentRequest, true);
    WMErrCode result = WM_SetParentParameter(OnSetParent, &sParent);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(29);
        SetPending(SetParentRequest, false);
    }
}

void LocalWireless::StartParent() {
    SetPending(StartParentRequest, true);
    WMErrCode result = WM_StartParent(OnStartParent);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(29);
        SetPending(StartParentRequest, false);
    }
}

void LocalWireless::StartParentMP() {
    int receiveSize = WM_GetMPReceiveBufferSize();
    int sendSize    = WM_GetMPSendBufferSize();
    if (!sReceive) {
        sReceive = (u16 *) Memory::AllocAligned(receiveSize, 0, 32, NULL, 0);
    }
    if (!sSend) {
        sSend = (u16 *) Memory::AllocAligned(sendSize, 0, 32, NULL, 0);
    }
    SetPending(StartMPRequest, true);
    WMErrCode result = WM_StartMP(OnStartParentMP, sReceive, receiveSize, sSend, sendSize, 1);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(29);
        SetPending(StartMPRequest, false);
    }
}

void LocalWireless::StartParentSharing() {
    if (WM_StartDataSharing(&gSharing, 12, 7, 168, TRUE) == WM_ERRCODE_SUCCESS) {
        SetState(10);
    }
}

void LocalWireless::SetGameInfo() {
    SetPending(GameInfoRequest, true);
    WMErrCode result = WM_SetGameInfo(OnGameInfo, gUserGameInfo, 42, GameId, mTgid, mEntry);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(29);
        SetPending(GameInfoRequest, false);
    }
}

void LocalWireless::SetEntry(bool enabled) {
    SetPending(EntryRequest, true);
    WM_SetEntry(OnEntry, enabled);
}

void LocalWireless::EndParentSharing() {
    WM_EndDataSharing(&gSharing);
}

void LocalWireless::DisconnectChildren() {
    SetPending(DisconnectChildrenRequest, true);
    WMErrCode result = WM_DisconnectChildren(OnDisconnectChildren, GetAidBitmap());
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(29);
        SetPending(DisconnectChildrenRequest, false);
    } else if (result == WM_ERRCODE_NO_CHILD) {
        SetState(2);
        SetPending(DisconnectChildrenRequest, false);
    }
}

void LocalWireless::EndParentMP() {
    SetPending(EndMPRequest, true);
    WMErrCode result = WM_EndMP(OnEndParentMP);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(2);
        SetPending(EndMPRequest, false);
    } else if (result == WM_ERRCODE_NO_CHILD) {
        SetState(29);
        SetPending(EndMPRequest, false);
    }
}

void LocalWireless::EndParent() {
    SetPending(EndParentRequest, true);
    WMErrCode result = WM_EndParent(OnEndParent);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(29);
        SetPending(EndParentRequest, false);
    }
}

void LocalWireless::StartScan() {
    u8 channel = 0;
    MI_CpuClear8(gParents, sizeof(gParents));
    MI_CpuClear8(mScanTimeout, sizeof(mScanTimeout));
    MI_CpuClear8(mSsid, sizeof(mSsid));
    mFound = 0;
    if (!mChannels || mChannels == 0x8000) {
        mChannels = WM_GetAllowedChannel();
    }
    for (u8 i = 0; i < 14; i++) {
        if (mChannels & (1 << i)) {
            channel = i + 1;
            mChannels &= ~(1 << i);
            break;
        }
    }
    gScanParam.scanBuf        = &sScanResult;
    gScanParam.channel        = channel;
    gScanParam.maxChannelTime = WM_GetDispersionScanPeriod();
    gScanParam.bssid[0]       = 0xff;
    gScanParam.bssid[1]       = 0xff;
    gScanParam.bssid[2]       = 0xff;
    gScanParam.bssid[3]       = 0xff;
    gScanParam.bssid[4]       = 0xff;
    gScanParam.bssid[5]       = 0xff;
    SetPending(ScanRequest, true);
    WMErrCode result = WM_StartScan(OnScan, &gScanParam);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(29);
    } else if (result == WM_ERRCODE_INVALID_PARAM) {
        SetState(29);
    }
}

void LocalWireless::ContinueScan() {
    u8 channel = 0;
    for (u32 i = 0; i < 3; i++) {
        if (mScanTimeout[i]) {
            --mScanTimeout[i];
            if (!mScanTimeout[i]) {
                MI_CpuClear8(&gParents[i], sizeof(gParents[i]));
                mFound &= (u16) ~(1 << i);
            }
        }
    }
    if (!mChannels || mChannels == 0x8000) {
        mChannels = WM_GetAllowedChannel();
    }
    for (u8 i = 0; i < 14; i++) {
        if (mChannels & (1 << i)) {
            channel = i + 1;
            mChannels &= ~(1 << i);
            break;
        }
    }
    gScanParam.scanBuf        = &sScanResult;
    gScanParam.channel        = channel;
    gScanParam.maxChannelTime = WM_GetDispersionScanPeriod();
    gScanParam.bssid[0]       = 0xff;
    gScanParam.bssid[1]       = 0xff;
    gScanParam.bssid[2]       = 0xff;
    gScanParam.bssid[3]       = 0xff;
    gScanParam.bssid[4]       = 0xff;
    gScanParam.bssid[5]       = 0xff;
    SetPending(ScanRequest, true);
    WMErrCode result = WM_StartScan(OnScan, &gScanParam);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(29);
    }
}

void LocalWireless::EndScan() {
    SetPending(EndScanRequest, true);
    WMErrCode result = WM_EndScan(OnEndScan);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        if (mClosing) {
            SetPending(EndScanRequest, false);
            SetState(28);
        } else {
            SetState(29);
        }
    }
}

void LocalWireless::StopScan() {
    SetPending(EndScanRequest, true);
    WMErrCode result = WM_EndScan(OnEndScan);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(29);
    }
}

void LocalWireless::Connect() {
    SetPending(ConnectRequest, true);
    WMErrCode result = WM_StartConnectEx(OnConnect, &gParents[mParentIndex], mSsid, TRUE, WM_AUTHMODE_OPEN_SYSTEM);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(29);
    }
}

void LocalWireless::StartChildMP() {
    int receiveSize = WM_GetMPReceiveBufferSize();
    int sendSize    = WM_GetMPSendBufferSize();
    if (!sReceive) {
        sReceive = (u16 *) Memory::AllocAligned(receiveSize, 0, 32, NULL, 0);
    }
    if (!sSend) {
        sSend = (u16 *) Memory::AllocAligned(sendSize, 0, 32, NULL, 0);
    }
    SetPending(StartMPRequest, true);
    WMErrCode result = WM_StartMP(OnStartChildMP, sReceive, receiveSize, sSend, sendSize, 1);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(29);
        SetPending(StartMPRequest, false);
    }
}

void LocalWireless::StartChildSharing() {
    if (WM_StartDataSharing(&gSharing, 12, 7, 168, TRUE) == WM_ERRCODE_SUCCESS) {
        SetState(23);
    }
}

void LocalWireless::CheckSharing() {
    if (gSharing.aidBitmap) {
        SetState(24);
    }
}

void LocalWireless::EndChildSharing() {
    if (WM_EndDataSharing(&gSharing) == WM_ERRCODE_SUCCESS) {
        SetState(26);
    }
}

void LocalWireless::EndChildMP() {
    SetPending(EndMPRequest, true);
    WMErrCode result = WM_EndMP(OnEndChildMP);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(29);
        SetPending(EndMPRequest, false);
    }
}

void LocalWireless::Disconnect() {
    SetPending(DisconnectRequest, true);
    WMErrCode result = WM_Disconnect(OnDisconnect, 0);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(28);
        SetPending(DisconnectRequest, false);
    }
}

void LocalWireless::ResetWireless() {
    SetPending(ResetRequest, true);
    WMErrCode result = WM_Reset(OnReset);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(29);
        SetPending(ResetRequest, false);
    }
}

void LocalWireless::End() {
    SetPending(EndRequest, true);
    WMErrCode result = WM_End(OnEnd);
    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_ILLEGAL_STATE) {
        SetState(29);
        SetPending(EndRequest, false);
    }
}

void LocalWireless::Shutdown() {
    FreeBuffers();
    Clear();
    SetMode(0);
    SetState(0);
}

void LocalWireless::FreeBuffers() {
    if (sSend) {
        delete[] sSend;
        sSend = NULL;
    }
    if (sReceive) {
        delete[] sReceive;
        sReceive = NULL;
    }
}

void LocalWireless::Clear() {
    mUnk_00      = false;
    mPending     = 0;
    mTgid        = 0;
    mParent      = false;
    mChannel     = 0;
    mChannels    = 0;
    mBusyRatio   = 100;
    mFound       = 0;
    mParentIndex = 0xff;
    mAid         = 0;
    mAidBitmap   = 0;
    mReceived    = false;
    MI_CpuClear8(&gSharing, sizeof(gSharing));
    MI_CpuClear8(&sParent, sizeof(sParent));
    MI_CpuClear8(&sScanResult, sizeof(sScanResult));
    MI_CpuClear8(&gScanParam, sizeof(gScanParam));
}

bool LocalWireless::SetMode(s32 mode) {
    bool changed = false;
    if (mMode != mode) {
        changed = true;
        mMode   = mode;
    }
    return changed;
}

bool LocalWireless::IsMode(s32 mode) const {
    return mMode == mode;
}

bool LocalWireless::SetState(s32 state) {
    bool changed = false;
    if (mState != state) {
        changed = true;
        mState  = state;
    }
    return changed;
}

s32 LocalWireless::GetState() const {
    return mState;
}

bool LocalWireless::IsState(s32 state) const {
    return mState == state;
}

void LocalWireless::SetPending(u32 request, bool enabled) {
    if (enabled == true) {
        mPending |= request;
    } else {
        mPending &= ~request;
    }
}

static void OnInit(void *arg) {
    WMCallback *callback = (WMCallback *) arg;
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        LocalWireless::GetInstance()->AdvanceState(2);
        LocalWireless::GetInstance()->ClearPending(LocalWireless::InitRequest);
    }
}

static void OnReset(void *arg) {
    WMCallback *callback = (WMCallback *) arg;
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        LocalWireless::GetInstance()->AdvanceState(3);
        LocalWireless::GetInstance()->ClearPending(LocalWireless::ResetRequest);
    }
}

static void OnMeasure(void *arg) {
    WMMeasureChannelCallback *callback = (WMMeasureChannelCallback *) arg;
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        LocalWireless::GetInstance()->SelectChannel(callback->channel, callback->ccaBusyRatio);
        LocalWireless::GetInstance()->ClearPending(LocalWireless::MeasureRequest);
    }
}

static void OnSetParent(void *arg) {
    WMCallback *callback = (WMCallback *) arg;
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        LocalWireless::GetInstance()->AdvanceState(6);
        LocalWireless::GetInstance()->ClearPending(LocalWireless::SetParentRequest);
    }
}

static void OnStartParent(void *arg) {
    WMStartParentCallback *callback = (WMStartParentCallback *) arg;
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        switch (callback->state) {
            case WM_STATECODE_PARENT_START:
                LocalWireless::GetInstance()->AdvanceState(8);
                LocalWireless::GetInstance()->ClearPending(LocalWireless::StartParentRequest);
                break;
            case WM_STATECODE_BEACON_SENT:
                break;
            case WM_STATECODE_CHILD_CONNECTED:
                LocalWireless::GetInstance()->UpdateChild(callback->aid, callback->macAddress, callback->ssid, true);
                break;
            case WM_STATECODE_DISCONNECTED:
                LocalWireless::GetInstance()->UpdateChild(callback->aid, callback->macAddress, callback->ssid, false);
                LocalWireless::GetInstance()->func_020a462c(2);
                break;
            case WM_STATECODE_DISCONNECTED_FROM_MYSELF:
                LocalWireless::GetInstance()->func_020a462c(2);
                break;
        }
    }
}

static void OnStartParentMP(void *arg) {
    WMStartMPCallback *callback = (WMStartMPCallback *) arg;
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        switch (callback->state) {
            case WM_STATECODE_MP_START:
                LocalWireless::GetInstance()->AdvanceState(9);
                LocalWireless::GetInstance()->ClearPending(LocalWireless::StartMPRequest);
                break;
            case WM_STATECODE_MPEND_IND:
                break;
            case WM_STATECODE_MP_IND:
                break;
            case WM_STATECODE_MPACK_IND:
                break;
        }
    }
}

static void OnGameInfo(void *arg) {
    WMCallback *callback = (WMCallback *) arg;
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        LocalWireless::GetInstance()->AdvanceState(11);
        LocalWireless::GetInstance()->ClearPending(LocalWireless::GameInfoRequest);
    }
}

static void OnEntry(void *arg) {
    WMCallback *callback = (WMCallback *) arg;
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        LocalWireless::GetInstance()->ClearPending(LocalWireless::EntryRequest);
    }
}

static void OnDisconnectChildren(void *arg) {
    WMCallback *callback = (WMCallback *) arg;
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        LocalWireless::GetInstance()->AdvanceState(2);
        LocalWireless::GetInstance()->ClearPending(LocalWireless::DisconnectChildrenRequest);
    }
}

static void OnEndParentMP(void *arg) {
    WMCallback *callback = (WMCallback *) arg;
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        LocalWireless::GetInstance()->AdvanceState(15);
        LocalWireless::GetInstance()->ClearPending(LocalWireless::EndMPRequest);
    }
}

static void OnEndParent(void *arg) {
    WMCallback *callback = (WMCallback *) arg;
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        LocalWireless::GetInstance()->AdvanceState(30);
        LocalWireless::GetInstance()->ClearPending(LocalWireless::EndParentRequest);
    }
}

static void OnScan(void *arg) {
    WMStartScanCallback *callback = (WMStartScanCallback *) arg;
    DC_StoreAll();
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        switch (callback->state) {
            case WM_STATECODE_PARENT_NOT_FOUND:
                break;
            case WM_STATECODE_PARENT_FOUND:
                LocalWireless::GetInstance()->UpdateParentList(true, (callback->gameInfo.attribute & WM_ATTR_FLAG_ENTRY) != 0);
                break;
        }
    }
    LocalWireless::GetInstance()->AdvanceState(17);
    LocalWireless::GetInstance()->ClearPending(LocalWireless::ScanRequest);
}

static void OnEndScan(void *arg) {
    WMCallback *callback = (WMCallback *) arg;
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        LocalWireless::GetInstance()->AdvanceState(30);
        LocalWireless::GetInstance()->ClearPending(LocalWireless::EndScanRequest);
    }
}

static void OnConnect(void *arg) {
    WMStartConnectCallback *callback = (WMStartConnectCallback *) arg;
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        switch (callback->state) {
            case WM_STATECODE_PARENT_START:
            case WM_STATECODE_BEACON_SENT:
            case WM_STATECODE_CONNECT_START:
                break;
            case WM_STATECODE_CONNECTED:
                if (!LocalWireless::GetInstance()->IsClosing()) {
                    LocalWireless::GetInstance()->AdvanceState(21);
                    LocalWireless::GetInstance()->SetConnected(callback->aid, true);
                }
                LocalWireless::GetInstance()->ClearPending(LocalWireless::ConnectRequest);
                break;
            case WM_STATECODE_DISCONNECTED:
                LocalWireless::GetInstance()->SetConnected(0, false);
                if (!LocalWireless::GetInstance()->IsClosing()) {
                    LocalWireless::GetInstance()->AdvanceState(28);
                    LocalWireless::GetInstance()->ClearAllPending();
                }
                LocalWireless::GetInstance()->func_020a462c(2);
                break;
            case WM_STATECODE_DISCONNECTED_FROM_MYSELF:
                LocalWireless::GetInstance()->func_020a462c(2);
                break;
        }
    } else if (callback->errcode == WM_ERRCODE_FAILED) {
        LocalWireless::GetInstance()->func_020a403c(0);
        LocalWireless::GetInstance()->ClearPending(LocalWireless::ConnectRequest);
        LocalWireless::GetInstance()->UpdateParentList(false, false);
        LocalWireless::GetInstance()->SetConnected(0, false);
    } else if (callback->errcode == WM_ERRCODE_OVER_MAX_ENTRY) {
        LocalWireless::GetInstance()->func_020a462c(1);
        LocalWireless::GetInstance()->func_020a403c(0);
        LocalWireless::GetInstance()->ClearPending(LocalWireless::ConnectRequest);
        LocalWireless::GetInstance()->UpdateParentList(false, false);
        LocalWireless::GetInstance()->SetConnected(0, false);
    }
}

static void OnStartChildMP(void *arg) {
    WMStartMPCallback *callback = (WMStartMPCallback *) arg;
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        switch (callback->state) {
            case WM_STATECODE_MP_START:
                LocalWireless::GetInstance()->AdvanceState(22);
                LocalWireless::GetInstance()->ClearPending(LocalWireless::StartMPRequest);
                break;
            case WM_STATECODE_MPEND_IND:
                break;
            case WM_STATECODE_MP_IND:
                break;
            case WM_STATECODE_MPACK_IND:
                break;
        }
    }
}

static void OnEndChildMP(void *arg) {
    WMCallback *callback = (WMCallback *) arg;
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        LocalWireless::GetInstance()->AdvanceState(30);
        LocalWireless::GetInstance()->ClearPending(LocalWireless::EndMPRequest);
    }
}

static void OnDisconnect(void *arg) {
    WMCallback *callback = (WMCallback *) arg;
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        LocalWireless::GetInstance()->AdvanceState(30);
        LocalWireless::GetInstance()->ClearPending(LocalWireless::DisconnectRequest);
    }
}

static void OnEnd(void *arg) {
    WMCallback *callback = (WMCallback *) arg;
    if (callback->errcode == WM_ERRCODE_SUCCESS) {
        LocalWireless::GetInstance()->AdvanceState(31);
        LocalWireless::GetInstance()->ClearPending(LocalWireless::EndRequest);
    }
}
