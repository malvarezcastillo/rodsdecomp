#include "Network/Network.hpp"

bool LocalWireless::Init() {
    bool result = false;
    if (IsMode(0) && IsState(0)) {
        SetMode(1);
        SetState(1);
        func_020a462c(0);
        mClosing = false;
        result   = true;
    }
    return result;
}

bool LocalWireless::Start(bool parent, const u16 *info) {
    bool result = false;
    if (IsState(3)) {
        MI_CpuClear8(gUserGameInfo, sizeof(gUserGameInfo));
        if (info) {
            MI_CpuCopy16(info, gUserGameInfo, sizeof(gUserGameInfo));
        }
        if (parent) {
            SetState(4);
            mParent = true;
            mEntry  = 1;
            mUnk_17 = true;
        } else {
            SetState(16);
            mParent = false;
            mUnk_17 = true;
        }
        result = true;
    }
    return result;
}

bool LocalWireless::func_020a403c(s32 arg) {
    bool result = false;
    if (mClosing) {
        return result;
    }
    if (mPending && arg == 0) {
        result         = true;
        mStopRequested = true;
    } else {
        if (mStopRequested) {
            mStopRequested = false;
        }
        if (mParent) {
            switch (GetState()) {
                case 0:
                    break;
                case 1:
                    SetState(31);
                    mClosing = true;
                    result   = true;
                    break;
                case 2:
                    SetState(30);
                    mClosing = true;
                    result   = true;
                    break;
                case 8:
                    SetState(15);
                    mClosing = true;
                    result   = true;
                    break;
                case 11:
                    if (GetAidBitmap() == (1 << mAid)) {
                        SetState(14);
                    } else {
                        SetState(13);
                    }
                    mClosing = true;
                    result   = true;
                    break;
                default:
                    SetState(2);
                    mClosing = true;
                    result   = true;
                    break;
            }
        } else {
            switch (GetState()) {
                case 0:
                    break;
                case 1:
                    SetState(31);
                    mClosing = true;
                    result   = true;
                    break;
                case 2:
                    SetState(30);
                    mClosing = true;
                    result   = true;
                    break;
                case 16:
                case 17:
                    ClearPending(ScanRequest);
                    SetState(18);
                    mClosing = true;
                    result   = true;
                    break;
                case 20:
                    SetState(28);
                    mClosing = true;
                    result   = true;
                    break;
                case 21:
                    SetState(27);
                    mClosing = true;
                    result   = true;
                    break;
                case 24:
                    if (GetAidBitmap() == (1 << mAid)) {
                        SetState(2);
                    } else {
                        SetState(27);
                    }
                    mClosing = true;
                    result   = true;
                    break;
                case 28:
                    mClosing = true;
                    result   = true;
                    break;
                default:
                    SetState(2);
                    mClosing = true;
                    result   = true;
                    break;
            }
        }
    }
    return result;
}

bool LocalWireless::ConnectToParent(u32 index, const u8 *ssid) {
    bool result = false;
    if (ssid) {
        MI_CpuCopy8(ssid, mSsid, sizeof(mSsid));
    }
    if ((mFound & (1 << index)) && (IsState(16) || IsState(17))) {
        SetState(19);
        mParentIndex = index;
        result       = true;
    }
    return result;
}

bool LocalWireless::ChangeEntry(bool enabled) {
    bool result = false;
    if (mParent) {
        if (enabled == true && mEntry == 0) {
            mEntry = 1;
            SetGameInfo();
            SetEntry(enabled);
            result = true;
        } else if (enabled == false && mEntry == 1) {
            mEntry = 0;
            SetGameInfo();
            SetEntry(enabled);
            result = true;
        }
    }
    return result;
}

void LocalWireless::func_020a43d4(bool enabled) {
    mUnk_17 = enabled;
}

void LocalWireless::Update() {
    if (IsMode(0) == true || mPending) {
        return;
    }
    if (mStopRequested) {
        func_020a403c(0);
    }
    switch (GetState()) {
        case 0:
            break;
        case 1:
            Initialize();
            break;
        case 2:
            ResetChannels();
            break;
        case 4:
            MeasureChannel();
            break;
        case 5:
            SetParentParameters();
            break;
        case 6:
            StartParent();
            break;
        case 10:
            SetGameInfo();
            break;
        case 7:
            StartParentMP();
            break;
        case 9:
            StartParentSharing();
            break;
        case 12:
            EndParentSharing();
            break;
        case 13:
            DisconnectChildren();
            break;
        case 14:
            EndParentMP();
            break;
        case 15:
            EndParent();
            break;
        case 16:
            StartScan();
            break;
        case 17:
            ContinueScan();
            break;
        case 18:
            EndScan();
            break;
        case 19:
            StopScan();
            break;
        case 20:
            Connect();
            break;
        case 21:
            StartChildMP();
            break;
        case 22:
            StartChildSharing();
            break;
        case 23:
            CheckSharing();
            break;
        case 25:
            EndChildSharing();
            break;
        case 26:
            EndChildMP();
            break;
        case 27:
            Disconnect();
            break;
        case 28:
            ResetWireless();
            break;
        case 30:
            End();
            break;
    }
}

void LocalWireless::StepSharing(u8 *data) {
    if (!IsSharing()) {
        return;
    }
    mReceived = false;
    if (mUnk_44 == 0) {
        WMErrCode result = WM_StepDataSharing(&gSharing, (u16 *) data, &gDataSet);
        if (result == WM_ERRCODE_SUCCESS) {
            mReceived = true;
        } else if (result == WM_ERRCODE_NO_DATASET) {
            return;
        }
    }
}

void LocalWireless::func_020a462c(int value) {
    mUnk_44 = value;
}
int LocalWireless::GetError() const {
    return mUnk_44;
}
void LocalWireless::Reset() {
    WM_Reset(NULL);
}

bool LocalWireless::func_020a464c() const {
    bool result = false;
    switch (mState) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
        case 10:
        case 12:
        case 13:
        case 14:
        case 15:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 25:
        case 26:
        case 27:
        case 28:
        case 30:
            result = true;
            break;
    }
    return result;
}

bool LocalWireless::IsClosing() const {
    return mClosing;
}

bool LocalWireless::Receive(u16 aid, u8 *buffer) {
    bool result = false;
    if (!IsSharing()) {
        return result;
    }
    if (buffer && IsConnected(aid) && mReceived) {
        u16 *data = WM_GetSharedDataAddress(&gSharing, &gDataSet, aid);
        if (data) {
            MI_CpuCopy8(data, buffer, 168);
            result = true;
        }
    }
    if (!result) {
        MI_CpuClear8(buffer, 168);
    }
    return result;
}

bool LocalWireless::IsSharing() const {
    if (IsState(11) || IsState(24)) {
        return true;
    }
    return false;
}

bool LocalWireless::func_020a47c0() const {
    return IsState(0);
}
bool LocalWireless::func_020a47d0() const {
    return IsState(3);
}
bool LocalWireless::IsParentFound(u32 index) const {
    return (mFound & (u16) (1 << index)) != 0;
}
WMBssDesc *LocalWireless::GetParent(u32 index) {
    return &gParents[index];
}
void LocalWireless::SetAidBitmap(u16 bitmap) {
    mAidBitmap = bitmap;
}
u16 LocalWireless::GetAidBitmap() const {
    return mAidBitmap;
}
bool LocalWireless::IsConnected(u32 aid) const {
    return (mAidBitmap & (u16) (1 << aid)) != 0;
}
int LocalWireless::GetLinkLevel() const {
    return WM_GetLinkLevel();
}
void LocalWireless::CreateExchangeToken(const DWCUserData *user, DWCFriendData *token) {
    DWC_CreateExchangeToken(user, token);
}
void LocalWireless::CreateFriendToken(const DWCUserData *user, DWCFriendData *token) {
    DWC_CreateExchangeToken(user, token);
}
bool LocalWireless::IsEqualFriendData(const DWCFriendData *first, const DWCFriendData *second) {
    return DWC_IsEqualFriendData(first, second) != 0;
}
bool LocalWireless::IsValidFriendData(const DWCFriendData *data) {
    return DWC_IsValidFriendData(data) != 0;
}

void LocalWireless::AdvanceState(s32 state) {
    switch (state) {
        case 3:
            if (IsState(28) || mClosing == true) {
                state = 30;
            }
            break;
        case 2:
            mUnk_00 = true;
            break;
        case 17:
            if (IsState(18)) {
                state = 18;
            } else if (IsState(19)) {
                state = 19;
            }
            break;
        case 16:
            mChannels = WM_GetAllowedChannel();
            mTgid     = OS_GetVBlankCount();
            break;
        case 0:
            SetMode(0);
            break;
        case 15:
            if (!mClosing) {
                return;
            }
            break;
        case 28:
            if (mClosing) {
                return;
            }
            break;
        case 30:
            if (IsState(19)) {
                state = 20;
            }
            break;
        case 31:
            Shutdown();
            return;
    }
    SetState(state);
}

void LocalWireless::ClearPending(u32 request) {
    mPending &= ~request;
}
void LocalWireless::ClearAllPending() {
    if (mPending) {
        mPending = 0;
    }
}
void LocalWireless::SelectChannel(u8 channel, u8 busyRatio) {
    if (busyRatio < mBusyRatio) {
        mBusyRatio = busyRatio;
        mChannel   = channel;
    }
}

// Fake match: with these optimizations, the compiler drops the first loop test and combines the comparisons of the six BSSID
// bytes.
#pragma push
#pragma opt_rotateloops off
#pragma opt_common_subs off
#pragma opt_rebuildlogicals off
void LocalWireless::UpdateParentList(bool found, bool entry) {
    if (found) {
        WMBssDesc *scan = gScanParam.scanBuf;
        if (scan->gameInfo.ggid != 0x401088) {
            return;
        }
        u32 remove = 3;
        for (u32 i = 0; i < 3; i++) {
            if (mFound & (1 << i)) {
                s32 parent = i;
                bool same  = scan->bssid[0] == gParents[parent].bssid[0] && scan->bssid[1] == gParents[parent].bssid[1] &&
                            scan->bssid[2] == gParents[parent].bssid[2] && scan->bssid[3] == gParents[parent].bssid[3] &&
                            scan->bssid[4] == gParents[parent].bssid[4] && scan->bssid[5] == gParents[parent].bssid[5];
                if (same) {
                    if (!entry) {
                        remove = i;
                    } else {
                        mScanTimeout[i] = 100;
                        entry           = false;
                    }
                    break;
                }
            }
        }
        if (entry) {
            for (u32 i = 0; i < 3; i++) {
                if (!(mFound & (1 << i))) {
                    MI_CpuCopy8(gScanParam.scanBuf, &gParents[i], sizeof(WMBssDesc));
                    mFound |= (u16) (1 << i);
                    mScanTimeout[i] = 100;
                    break;
                }
            }
        }
        if (remove < 3) {
            MI_CpuClear8(&gParents[remove], sizeof(WMBssDesc));
            mFound &= ~(u16) (1 << remove);
        }
    } else {
        MI_CpuClear8(&gParents[mParentIndex], sizeof(WMBssDesc));
        mFound &= ~(u16) (1 << mParentIndex);
    }
}
#pragma pop

void LocalWireless::UpdateChild(u16 aid, const u8 *mac, const u8 *ssid, bool connected) {
    if (connected) {
        MI_CpuCopy8(mac, gParents[aid].bssid, WM_SIZE_BSSID);
        MI_CpuCopy8(ssid, gParents[(s32) aid].ssid + 6, WM_SIZE_CHILD_SSID);
        MI_CpuCopy8(ssid, &gUserGameInfo[aid * 14], 14);
        if (!IsState(11) && !IsState(10)) {
            SetState(7);
        } else {
            SetState(10);
        }
        mFound |= (u16) (1 << aid);
        mAidBitmap |= (u16) (1 << aid) | 1;
        ChangeEntry(mAidBitmap != 7);
    } else {
        if (mClosing) {
            return;
        }
        MI_CpuClear8(&gParents[aid], sizeof(WMBssDesc));
        mFound &= ~(u16) (1 << aid);
        MI_CpuClear8(&gUserGameInfo[aid * 14], 14);
        mAidBitmap &= (u16) ~(1u << aid);
    }
}

void LocalWireless::SetConnected(u16 aid, bool connected) {
    if (connected) {
        mAid       = aid;
        mAidBitmap = (1 << aid) | 1;
    } else {
        mAidBitmap &= (u16) ~(1u << aid);
    }
}
