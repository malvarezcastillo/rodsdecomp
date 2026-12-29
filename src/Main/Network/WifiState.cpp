#include "Network/Network.hpp"

bool WifiConnection::Init() {
    bool result = false;
    if (IsState(0)) {
        SetState(1);
        SetInitResult(DWC_INIT_RESULT_LAST);
        result = true;
    }
    return result;
}

bool WifiConnection::func_020a5edc(DWCUserData *user, DWCFriendData *friends, int count, u8 *buffer) {
    SetState(3);
    mUser          = user;
    mFriends       = friends;
    mFriendCount   = count;
    mReceiveBuffer = buffer;
    mClosing       = false;
    return true;
}

bool WifiConnection::func_020a5f1c(int mode) {
    bool result = false;
    if (mUnk_EF3) {
        switch (mode) {
            case 0:
                SetMatchMode(0);
                SetState(9);
                result = true;
                break;
            case 1:
                SetMatchMode(1);
                SetState(10);
                result = true;
                break;
        }
    }
    return result;
}

bool WifiConnection::func_020a5f84() {
    switch (GetState()) {
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 23:
            SetState(15);
            SetDisconnecting(true);
            break;
    }
    return false;
}

bool WifiConnection::func_020a5ffc() {
    switch (GetState()) {
        case 0:
        case 1:
            break;
        case 2:
            SetState(21);
            break;
        case 3:
        case 4:
            SetState(21);
            break;
        case 5:
        case 6:
        case 7:
        case 8:
            SetState(17);
            break;
        case 9:
        case 10:
            SetState(15);
            break;
        case 11:
        case 12:
        case 13:
            if (!(mAidBitmap & ~(1 << mLocalId))) {
                SetState(17);
            } else {
                SetState(15);
            }
            break;
        case 23:
            if (mConnected) {
                SetState(15);
            } else if (mUnk_EF3) {
                SetState(17);
            } else {
                SetState(21);
            }
            break;
        case 24:
            break;
    }
    mClosing = true;
    return false;
}

void WifiConnection::Update() {
    switch (GetState()) {
        case 0:
            break;
        case 1:
            Initialize();
            break;
        case 3:
            ConnectInet();
            break;
        case 4:
            ProcessInet();
            break;
        case 5:
            Login();
            break;
        case 6:
            ProcessLogin();
            break;
        case 7:
            UpdateServers();
            break;
        case 8:
            ProcessServers();
            break;
        case 9:
            ConnectToAnybody();
            break;
        case 10:
            ConnectToFriends();
            break;
        case 11:
            ProcessMatching();
            break;
        case 12:
            SetBuffers();
            break;
        case 13:
            ProcessConnection();
            break;
        case 14:
            CloseConnection();
            break;
        case 15:
            CancelMatching();
            break;
        case 17:
            ShutdownFriendsMatch();
            break;
        case 20:
            func_020a57f0();
            break;
        case 21:
            CleanupInet();
            break;
        case 22:
            break;
    }
    CheckError();
    if (mError != DWC_ERROR_NONE) {
        SetState(23);
    }
}

bool WifiConnection::Send(const u8 *data, u32 size) {
    bool sent = false;
    if (mConnected) {
        u16 bitmap = 0;
        if (GetHostCount()) {
            if (!(mSendCount & 1)) {
                bitmap = mAidBitmap;
            }
        } else {
            bitmap = mAidBitmap;
        }
        if (bitmap) {
            DWC_SendUnreliableBitmap(bitmap, data, size);
            sent = true;
        }
        ++mSendCount;
    }
    return sent;
}

void WifiConnection::ClearError() {
    ResetError();
}
void WifiConnection::SetDisconnecting(bool value) {
    mDisconnecting = value;
}
u16 WifiConnection::GetAidBitmap() const {
    return mAidBitmap;
}
bool WifiConnection::IsConnected(u32 aid) const {
    return (GetAidBitmap() & (u16) (1 << aid)) != 0;
}
u8 WifiConnection::GetHostCount() const {
    return mHostCount;
}
int WifiConnection::GetLinkLevel() const {
    return DWC_GetLinkLevel();
}
int WifiConnection::GetNumConnectionHost() {
    return DWC_GetNumConnectionHost();
}

void WifiConnection::ResetTimeout(u32 index) {
    if (mTimeouts[index]) {
        mTimeouts[index] = 0;
    }
}

void WifiConnection::func_020a63a4(u32 index, bool increment) {
    if (increment) {
        if (mTimeouts[index] < 4) {
            ++mTimeouts[index];
            if (mTimeouts[index] == 4) {
                mTimedOut = true;
            }
        }
    } else {
        for (u32 i = 0; i < 3; i++) {
            mTimeouts[i] = 0;
        }
        mTimedOut = false;
    }
}

bool WifiConnection::func_020a6400() {
    return mTimedOut;
}
bool WifiConnection::HasFatalError() {
    return mErrorType == DWC_ETYPE_FATAL;
}

void WifiConnection::CreateUserData(DWCUserData *user) {
    DWC_CreateUserData(user, 'YRBE');
}
bool WifiConnection::CheckUserData(const DWCUserData *user) {
    return DWC_CheckUserData(user) != 0;
}
bool WifiConnection::HasProfile(const DWCUserData *user) {
    return DWC_CheckHasProfile(user) != 0;
}
bool WifiConnection::CheckValidConsole(const DWCUserData *user) {
    return DWC_CheckValidConsole(user) != 0;
}
bool WifiConnection::IsDirty(const DWCUserData *user) {
    return DWC_CheckDirtyFlag(user) != 0;
}
void WifiConnection::ClearDirtyFlag(DWCUserData *user) {
    DWC_ClearDirtyFlag(user);
}
void WifiConnection::ReportUserData(const DWCUserData *user) {
    DWC_ReportUserData(user);
}
void WifiConnection::CreateExchangeToken(const DWCUserData *user, DWCFriendData *token) {
    DWC_CreateExchangeToken(user, token);
}
u64 WifiConnection::CreateFriendKey(const DWCUserData *user) {
    return DWC_CreateFriendKey(user);
}
void WifiConnection::CreateFriendToken(const DWCUserData *user, DWCFriendData *token, u64 key) {
    if (!key) {
        key = DWC_CreateFriendKey(user);
    } else if (!DWC_CheckFriendKey(user, key)) {
        return;
    }
    DWC_CreateFriendKeyToken(token, key);
}
u64 WifiConnection::GetFriendKey(const DWCFriendData *data) {
    return DWC_GetFriendKey(data);
}
bool WifiConnection::CheckFriendKey(const DWCUserData *user, u64 key) {
    return DWC_CheckFriendKey(user, key) != 0;
}
bool WifiConnection::IsEqualFriendData(const DWCFriendData *first, const DWCFriendData *second) {
    return DWC_IsEqualFriendData(first, second) != 0;
}
bool WifiConnection::IsValidFriendData(const DWCFriendData *data) {
    return DWC_IsValidFriendData(data) != 0;
}
int WifiConnection::GetFriendDataType(const DWCFriendData *data) {
    return DWC_GetFriendDataType(data);
}
int WifiConnection::GetProfileId(const DWCUserData *user, const DWCFriendData *data) {
    return DWC_GetGsProfileId(user, data);
}
void WifiConnection::ClearBuddyFlag(DWCFriendData *data) {
    DWC_ClearBuddyFlagFriendData(data);
}

void WifiConnection::OnLogin() {
    SetState(7);
}
void WifiConnection::SetFriendsChanged(bool changed) {
    mChanged = changed;
}

void WifiConnection::OnUpdateServers(bool loggedIn) {
    SetLoggedIn(loggedIn);
    if (loggedIn) {
        DWC_GetApInfo(&mAp);
    }
    SetNameCheck(DWC_GetIngamesnCheckResult());
    if (IsDirty(mUser)) {
        SetChanged(true);
    }
}

void WifiConnection::OnMatched(bool connected) {
    SetState(12);
    mLocalId   = DWC_GetMyAID();
    mAidBitmap = DWC_GetAIDBitmap();
    mHostCount = DWC_GetNumConnectionHost();
    SetChanged(true);
    SetConnected(connected);
    if (connected) {
        SetDisconnecting(false);
    }
}

void WifiConnection::OnClosed() {
    mAidBitmap = DWC_GetAIDBitmap();
    if (!IsDisconnecting()) {
        mTimedOut = true;
    }
}
