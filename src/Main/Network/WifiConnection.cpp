#include "Network/Network.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"

#include <nitro/std/unicode.h>
#include <string.h>

static WifiConnection *sInstance;

// Keep the title-specific login strings in the original data section.
extern const char gDwcGameName[];
extern const char gDwcGameSecret[];

static void *AllocateDwc(DWCAllocType name, u32 size, int align);
static void FreeDwc(DWCAllocType name, void *data, u32 size);
static void LoginCallback(DWCError error, int profile, void *param);
static void ServersCallback(DWCError error, BOOL changed, void *param);
static void StatusCallback(int index, u8 status, const char *text, void *param);
static void DeleteFriendCallback(int index, int src, void *param);
static void BuddyCallback(int index, void *param);
static void MatchedCallback(DWCError error, BOOL cancel, void *param);
static void TimeoutCallback(u8 aid);
static void SendCallback(int size, u8 aid);
static void ReceiveCallback(u8 aid, u8 *data, int size);
static void ClosedCallback(DWCError error, BOOL local, BOOL server, u8 aid, int index, void *param);

WifiConnection::WifiConnection() :
    mState(),
    mApType(DWC_APINFO_TYPE_UNKNOWN),
    mMatchMode(2),
    mUser(),
    mFriends(),
    mFriendCount(),
    mClosing(),
    mDisconnecting(),
    mIgnoreErrors(),
    mInitResult(DWC_INIT_RESULT_LAST),
    mInetStatus(),
    mUnk_ED4(),
    mNameCheck(),
    mError(),
    mErrorCode(),
    mErrorIndex(),
    mSendCount(),
    mUnk_EF0(),
    mChanged(),
    mLoggedIn(),
    mConnected(),
    mTimeouts(),
    mTimedOut(),
    mLocalId(),
    mCharacter(0xffff),
    mReceiveBuffer(),
    mAidBitmap(),
    mUnk_F07(),
    mUnk_F08() {
    for (u32 i = 0; i < 3; i++) {
        mTimeouts[i] = 0;
        mUnk_F08[i]  = 0;
    }
}
WifiConnection::~WifiConnection() {}

void WifiConnection::SetInstance(WifiConnection *instance) {
    sInstance = instance;
}
void WifiConnection::ClearInstance() {
    sInstance = NULL;
}
WifiConnection *WifiConnection::GetInstance() {
    return sInstance;
}

bool WifiConnection::SetState(int state) {
    bool changed = false;
    if (mState != state) {
        changed = true;
        mState  = state;
    }
    return changed;
}

int WifiConnection::GetState() const {
    return mState;
}
bool WifiConnection::IsState(int state) const {
    return mState == state;
}
void WifiConnection::SetMatchMode(int mode) {
    mMatchMode = mode;
}
void WifiConnection::SetInitResult(int result) {
    mInitResult = result;
}
void WifiConnection::SetInetStatus(DWCInetResult status) {
    mInetStatus = status;
}
void WifiConnection::SetNameCheck(DWCIngamesnCheckResult result) {
    mNameCheck = result;
}
void WifiConnection::SetErrorCode(int code) {
    mErrorCode = -code;
}

void WifiConnection::SetErrorIndex(int code) {
    if (IsConnectError(code)) {
        mErrorIndex = 0;
    } else if (IsServiceBusyError(code)) {
        mErrorIndex = 1;
    } else if (IsRemovedIdError(code)) {
        mErrorIndex = 2;
    } else if (IsServiceEndedError(code)) {
        mErrorIndex = 3;
    } else if (IsAccessPointBusyError(code)) {
        mErrorIndex = 4;
    } else if (IsNoAccessPointError(code)) {
        mErrorIndex = 5;
    } else if (IsIncompatibleAccessPointError(code)) {
        mErrorIndex = 6;
    } else if (func_020a5ac0(code)) {
        mErrorIndex = 7;
    } else if (func_020a5ad8(code)) {
        mErrorIndex = 8;
    } else if (IsNoResponseError(code)) {
        mErrorIndex = 9;
    } else {
        mErrorIndex = GetErrorIndex(code);
    }
}

void WifiConnection::func_020a50b8(bool value) {
    mUnk_EF0 = value;
}
void WifiConnection::SetChanged(bool value) {
    mChanged = value;
}
void WifiConnection::SetLoggedIn(bool value) {
    mLoggedIn = value;
}
void WifiConnection::SetConnected(bool value) {
    mConnected = value;
}
bool WifiConnection::IsDisconnecting() const {
    return mDisconnecting;
}

void WifiConnection::CheckError() {
    if (!mIgnoreErrors) {
        mError = DWC_GetLastErrorEx(&mErrorCode, &mErrorType);
        SetErrorCode(mErrorCode);
        SetErrorIndex(mErrorCode);
    } else {
        mError     = DWC_ERROR_NONE;
        mErrorType = DWC_ETYPE_NO_ERROR;
        mErrorCode = 0;
    }
}

void WifiConnection::ResetError() {
    DWC_ClearError();
    mError     = DWC_ERROR_NONE;
    mErrorType = DWC_ETYPE_NO_ERROR;
    mErrorCode = 0;
}

void WifiConnection::Initialize() {
    u8 *work = (u8 *) Memory::AllocAligned(0x700, 0, 32, NULL, 0);
    SetInitResult(DWC_Init(work));
    if (work) {
        delete[] work;
    }
    DWC_SetMemFunc(AllocateDwc, FreeDwc);
    if (mUnk_EF0) {
        SetState(3);
        func_020a50b8(false);
    } else {
        SetState(2);
    }
}

void WifiConnection::ConnectInet() {
    SetInetStatus(DWC_CONNECTINET_STATE_IDLE);
    SetChanged(false);
    DWC_InitInetEx(&mInet, 2, 1, 20);
    DWC_SetAuthServer(DWC_CONNECTINET_AUTH_RELEASE);
    if (mApType != DWC_APINFO_TYPE_UNKNOWN) {
        mApType = DWC_APINFO_TYPE_UNKNOWN;
    }
    DWC_ConnectInetAsync();
    SetState(4);
}

void WifiConnection::ProcessInet() {
    DWC_ProcessInet();
    if (DWC_CheckInet()) {
        SetInetStatus(DWC_GetInetStatus());
        CheckError();
        switch (mInetStatus) {
            case DWC_CONNECTINET_STATE_NOT_INITIALIZED:
                break;
            case DWC_CONNECTINET_STATE_OPERATED:
                SetState(5);
                break;
            case DWC_CONNECTINET_STATE_CONNECTED:
                SetState(5);
                break;
            case DWC_CONNECTINET_STATE_FATAL_ERROR:
                SetState(23);
                break;
        }
    }
}

void WifiConnection::Login() {
    SetNameCheck(DWC_INGAMESN_NOT_CHECKED);
    DWC_InitFriendsMatch(&mMatch, mUser, 0x2f6f, gDwcGameName, gDwcGameSecret, 0, 0, mFriends, mFriendCount);
    u16 name[64]   = {0};
    char sjis[128] = {0};
    if (data_020ddb30->mLanguage == 1) {
        STD_ConvertStringSjisToUnicode(name, NULL, data_020ddb30->mLoginName, NULL, NULL);
        if (DWC_LoginAsync(name, NULL, LoginCallback, NULL)) {
            SetState(6);
        }
    } else {
        ConvertLoginName(data_020ddb30->mLoginName, sjis);
        STD_ConvertStringSjisToUnicode(name, NULL, sjis, NULL, NULL);
        if (DWC_LoginAsync(name, NULL, LoginCallback, NULL)) {
            SetState(6);
        }
    }
}

void WifiConnection::ProcessLogin() {
    DWC_ProcessFriendsMatch();
}
void WifiConnection::UpdateServers() {
    DWC_SetBuddyFriendCallback(BuddyCallback, NULL);
    if (DWC_UpdateServersAsync(NULL, ServersCallback, NULL, StatusCallback, NULL, DeleteFriendCallback, NULL)) {
        SetState(8);
    }
}
void WifiConnection::ProcessServers() {
    DWC_ProcessFriendsMatch();
}

void WifiConnection::ConnectToAnybody() {
    DWCMatchOptMinComplete opt;
    opt.valid    = 1;
    opt.minEntry = 2;
    opt.pad[0]   = 0;
    opt.pad[1]   = 0;
    opt.timeout  = 90000;
    DWC_SetMatchingOption(DWC_MATCH_OPTION_MIN_COMPLETE, &opt, sizeof(opt));
    if (DWC_ConnectToAnybodyAsync(3, NULL, MatchedCallback, NULL, NULL, NULL)) {
        SetState(11);
    }
}
void WifiConnection::ConnectToFriends() {
    DWCMatchOptMinComplete opt;
    opt.valid    = 1;
    opt.minEntry = 2;
    opt.pad[0]   = 0;
    opt.pad[1]   = 0;
    opt.timeout  = 90000;
    DWC_SetMatchingOption(DWC_MATCH_OPTION_MIN_COMPLETE, &opt, sizeof(opt));
    if (DWC_ConnectToFriendsAsync(NULL, 20, 3, TRUE, MatchedCallback, NULL, NULL, NULL)) {
        SetState(11);
    }
}
void WifiConnection::ProcessMatching() {
    DWC_ProcessFriendsMatch();
}

void WifiConnection::SetBuffers() {
    DWC_ProcessFriendsMatch();
    for (u32 i = 0; i < 3; ++i) {
        if (i != mLocalId && (mAidBitmap & (1 << i))) {
            DWC_SetRecvBuffer(i, mReceiveBuffer + 168 * i, 168);
            DWC_SetRecvTimeoutTime(i, 1000);
        }
    }
    DWC_SetUserRecvTimeoutCallback(TimeoutCallback);
    DWC_SetUserSendCallback(SendCallback);
    DWC_SetUserRecvCallback(ReceiveCallback);
    DWC_SetConnectionClosedCallback(ClosedCallback, NULL);
    SetState(13);
}

void WifiConnection::ProcessConnection() {
    DWC_ProcessFriendsMatch();
}

void WifiConnection::CloseConnection() {
    u32 bitmap = mAidBitmap;
    switch (DWC_CloseConnectionHardBitmap(&bitmap)) {
        case 0:
            SetState(17);
            break;
        case -1:
            SetState(17);
            break;
        case -2:
            SetState(17);
            break;
    }
}

void WifiConnection::CancelMatching() {
    if (DWC_IsValidCancelMatching()) {
        if (!DWC_CancelMatching()) {
            CheckError();
        }
        SetState(6);
        return;
    } else {
        int state = 6;
        if (mClosing) {
            state = 17;
        }
        u16 id     = mLocalId;
        u16 bitmap = GetAidBitmap();
        if (bitmap & ~(1 << id)) {
            switch (DWC_CloseAllConnectionsHard()) {
                case -1:
                    CheckError();
                    break;
                case 0:
                case 1:
                    break;
            }
        }
        SetState(state);
    }
    SetConnected(false);
    mAidBitmap = 0;
}

void WifiConnection::ShutdownFriendsMatch() {
    DWC_ShutdownFriendsMatch();
    SetState(20);
}
void WifiConnection::func_020a57f0() {
    DWC_GetInetStatus();
    SetState(21);
}

void WifiConnection::CleanupInet() {
    if (DWC_CleanupInetAsync()) {
        SetLoggedIn(false);
        if (mClosing) {
            SetState(0);
        } else {
            SetState(2);
        }
        SetMatchMode(2);
        mUser          = NULL;
        mFriends       = NULL;
        mFriendCount   = 0;
        mClosing       = false;
        mDisconnecting = false;
        mNameCheck     = DWC_INGAMESN_NOT_CHECKED;
        mInitResult    = DWC_INIT_RESULT_LAST;
        mLoggedIn      = false;
        mConnected     = false;
        mIgnoreErrors  = false;
        mLocalId       = 0;
        mReceiveBuffer = NULL;
        mAidBitmap     = 0;
        ResetError();
    }
}

bool WifiConnection::IsConnectError(int code) const {
    bool result  = false;
    int lower    = code % 100;
    int thousand = code / 1000 * 1000;
    int hundred  = code / 100 * 100;
    if (thousand == 20000) {
        if (code != 20101 && code != 20108 && code != 20110) {
            result = true;
        }
    } else if (hundred == 52000 || hundred == 52100 || hundred == 52200) {
        if (lower > 3) {
            result = true;
        }
    } else if (hundred == 52300 || hundred == 53000 || hundred == 53100 || hundred == 53200) {
        result = true;
    }
    return result;
}

bool WifiConnection::IsServiceBusyError(int code) const {
    bool result  = false;
    int thousand = code / 1000 * 1000;
    if (code == 20101) {
        result = true;
    } else if (thousand == 23000) {
        result = true;
    }
    return result;
}
bool WifiConnection::IsRemovedIdError(int code) const {
    bool result = false;
    if (code == 20108) {
        result = true;
    }
    return result;
}
bool WifiConnection::IsServiceEndedError(int code) const {
    bool result = false;
    if (code == 20110) {
        result = true;
    }
    return result;
}
bool WifiConnection::IsAccessPointBusyError(int code) const {
    bool result = false;
    if (code / 100 * 100 == 51200) {
        result = true;
    }
    return result;
}
bool WifiConnection::IsNoAccessPointError(int code) const {
    bool result = false;
    if (code / 100 * 100 == 50000) {
        result = true;
    }
    return result;
}
bool WifiConnection::IsIncompatibleAccessPointError(int code) const {
    bool result = false;
    int hundred = code / 100 * 100;
    if (hundred == 51000) {
        result = true;
    } else if (hundred == 51100 && code != 51103) {
        result = true;
    } else if (hundred == 51300) {
        result = true;
    }
    return result;
}
bool WifiConnection::func_020a5ac0(int code) const {
    bool result = false;
    if (code == 51103) {
        result = true;
    }
    return result;
}
bool WifiConnection::func_020a5ad8(int code) const {
    bool result = false;
    if ((code >= 52000 && code <= 52003) || (code >= 52100 && code <= 52103) || (code >= 52200 && code <= 52203)) {
        result = true;
    }
    return result;
}
bool WifiConnection::IsNoResponseError(int code) const {
    bool result = false;
    if (code == 80430) {
        result = true;
    }
    return result;
}

u8 WifiConnection::GetErrorIndex(int code) const {
    switch (mErrorType) {
        case DWC_ETYPE_NO_ERROR:
        case DWC_ETYPE_LIGHT:
        case DWC_ETYPE_SHOW_ERROR:
            return 11;
        case DWC_ETYPE_SHUTDOWN_FM:
        case DWC_ETYPE_SHUTDOWN_GHTTP:
        case DWC_ETYPE_SHUTDOWN_ND:
        case DWC_ETYPE_DISCONNECT:
            return 11;
        case DWC_ETYPE_FATAL:
        default:
            return 12;
    }
}

// Maps the last byte of a three-byte UTF-8 character to Shift JIS.
struct LoginChar {
    /* 00 */ u8 last;
    /* 01 */ char sjis[3];
    /* 04 */
};
static LoginChar sYen[] = {
    {0xa5, "\x81\x8f"},
};

static LoginChar sPunctuation[] = {
    {0x99, "\x81\x66"}, {0x9d, "\x81\x68"}, {0x80, "\x81\x40"}, {0x81, "\x81\x41"},
    {0x82, "\x81\x42"}, {0x8c, "\x81\x75"}, {0x8d, "\x81\x76"},
};

static LoginChar sLowercase[] = {
    {0x81, "\x82\x81"}, {0x82, "\x82\x82"}, {0x83, "\x82\x83"}, {0x84, "\x82\x84"}, {0x85, "\x82\x85"}, {0x86, "\x82\x86"},
    {0x87, "\x82\x87"}, {0x88, "\x82\x88"}, {0x89, "\x82\x89"}, {0x8a, "\x82\x8a"}, {0x8b, "\x82\x8b"}, {0x8c, "\x82\x8c"},
    {0x8d, "\x82\x8d"}, {0x8e, "\x82\x8e"}, {0x8f, "\x82\x8f"}, {0x90, "\x82\x90"}, {0x91, "\x82\x91"}, {0x92, "\x82\x92"},
    {0x93, "\x82\x93"}, {0x94, "\x82\x94"}, {0x95, "\x82\x95"}, {0x96, "\x82\x96"}, {0x97, "\x82\x97"}, {0x98, "\x82\x98"},
    {0x99, "\x82\x99"}, {0x9a, "\x82\x9a"}, {0x9b, "\x81\x6f"}, {0x9d, "\x81\x70"},
};

static LoginChar sKana[] = {
    {0x80, "\x82\xde"}, {0x81, "\x82\xdf"}, {0x82, "\x82\xe0"}, {0x83, "\x82\xe1"}, {0x84, "\x82\xe2"}, {0x85, "\x82\xe3"},
    {0x86, "\x82\xe4"}, {0x87, "\x82\xe5"}, {0x88, "\x82\xe6"}, {0x89, "\x82\xe7"}, {0x8a, "\x82\xe8"}, {0x8b, "\x82\xe9"},
    {0x8c, "\x82\xea"}, {0x8d, "\x82\xeb"}, {0x8e, "\x82\xec"}, {0x8f, "\x82\xed"}, {0x92, "\x82\xf0"}, {0x93, "\x82\xf1"},
    {0xa1, "\x83\x40"}, {0xa2, "\x83\x41"}, {0xa3, "\x83\x42"}, {0xa4, "\x83\x43"}, {0xa5, "\x83\x44"}, {0xa6, "\x83\x45"},
    {0xa7, "\x83\x46"}, {0xa8, "\x83\x47"}, {0xa9, "\x83\x48"}, {0xaa, "\x83\x49"}, {0xab, "\x83\x4a"}, {0xac, "\x83\x4b"},
    {0xad, "\x83\x4c"}, {0xae, "\x83\x4d"}, {0xaf, "\x83\x4e"}, {0xb0, "\x83\x4f"}, {0xb1, "\x83\x50"}, {0xb2, "\x83\x51"},
    {0xb3, "\x83\x52"}, {0xb4, "\x83\x53"}, {0xb5, "\x83\x54"}, {0xb6, "\x83\x55"}, {0xb7, "\x83\x56"}, {0xb8, "\x83\x57"},
    {0xb9, "\x83\x58"}, {0xba, "\x83\x59"}, {0xbb, "\x83\x5a"}, {0xbc, "\x83\x5b"}, {0xbd, "\x83\x5c"}, {0xbe, "\x83\x5d"},
    {0xbf, "\x83\x5e"},
};

static LoginChar sKatakana[] = {
    {0x80, "\x83\x5f"}, {0x81, "\x83\x60"}, {0x82, "\x83\x61"}, {0x83, "\x83\x62"}, {0x84, "\x83\x63"}, {0x85, "\x83\x64"},
    {0x86, "\x83\x65"}, {0x87, "\x83\x66"}, {0x88, "\x83\x67"}, {0x89, "\x83\x68"}, {0x8a, "\x83\x69"}, {0x8b, "\x83\x6a"},
    {0x8c, "\x83\x6b"}, {0x8d, "\x83\x6c"}, {0x8e, "\x83\x6d"}, {0x8f, "\x83\x6e"}, {0x90, "\x83\x6f"}, {0x91, "\x83\x70"},
    {0x92, "\x83\x71"}, {0x93, "\x83\x72"}, {0x94, "\x83\x73"}, {0x95, "\x83\x74"}, {0x96, "\x83\x75"}, {0x97, "\x83\x76"},
    {0x98, "\x83\x77"}, {0x99, "\x83\x78"}, {0x9a, "\x83\x79"}, {0x9b, "\x83\x7a"}, {0x9c, "\x83\x7b"}, {0x9d, "\x83\x7c"},
    {0x9e, "\x83\x7d"}, {0x9f, "\x83\x7e"}, {0xa0, "\x83\x80"}, {0xa1, "\x83\x81"}, {0xa2, "\x83\x82"}, {0xa3, "\x83\x83"},
    {0xa4, "\x83\x84"}, {0xa5, "\x83\x85"}, {0xa6, "\x83\x86"}, {0xa7, "\x83\x87"}, {0xa8, "\x83\x88"}, {0xa9, "\x83\x89"},
    {0xaa, "\x83\x8a"}, {0xab, "\x83\x8b"}, {0xac, "\x83\x8c"}, {0xad, "\x83\x8d"}, {0xae, "\x83\x8e"}, {0xaf, "\x83\x8f"},
    {0xb2, "\x83\x92"}, {0xb3, "\x83\x93"}, {0xb4, "\x83\x94"}, {0xbb, "\x81\x45"}, {0xbc, "\x81\x5b"},
};

static LoginChar sUppercase[] = {
    {0x81, "\x81\x49"}, {0x83, "\x81\x94"}, {0x84, "\x81\x90"}, {0x85, "\x81\x93"}, {0x86, "\x81\x95"}, {0x88, "\x81\x69"},
    {0x89, "\x81\x6a"}, {0x8a, "\x81\x96"}, {0x8b, "\x81\x7b"}, {0x8c, "\x81\x43"}, {0x8d, "\x81\x7c"}, {0x8e, "\x81\x44"},
    {0x8f, "\x81\x5e"}, {0x90, "\x82\x4f"}, {0x91, "\x82\x50"}, {0x92, "\x82\x51"}, {0x93, "\x82\x52"}, {0x94, "\x82\x53"},
    {0x95, "\x82\x54"}, {0x96, "\x82\x55"}, {0x97, "\x82\x56"}, {0x98, "\x82\x57"}, {0x99, "\x82\x58"}, {0x9a, "\x81\x46"},
    {0x9b, "\x81\x47"}, {0x9c, "\x81\x83"}, {0x9d, "\x81\x81"}, {0x9e, "\x81\x84"}, {0x9f, "\x81\x48"}, {0xa0, "\x81\x97"},
    {0xa1, "\x82\x60"}, {0xa2, "\x82\x61"}, {0xa3, "\x82\x62"}, {0xa4, "\x82\x63"}, {0xa5, "\x82\x64"}, {0xa6, "\x82\x65"},
    {0xa7, "\x82\x66"}, {0xa8, "\x82\x67"}, {0xa9, "\x82\x68"}, {0xaa, "\x82\x69"}, {0xab, "\x82\x6a"}, {0xac, "\x82\x6b"},
    {0xad, "\x82\x6c"}, {0xae, "\x82\x6d"}, {0xaf, "\x82\x6e"}, {0xb0, "\x82\x6f"}, {0xb1, "\x82\x70"}, {0xb2, "\x82\x71"},
    {0xb3, "\x82\x72"}, {0xb4, "\x82\x73"}, {0xb5, "\x82\x74"}, {0xb6, "\x82\x75"}, {0xb7, "\x82\x76"}, {0xb8, "\x82\x77"},
    {0xb9, "\x82\x78"}, {0xba, "\x82\x79"},
};

static LoginChar sHiragana[] = {
    {0x81, "\x82\x9f"}, {0x82, "\x82\xa0"}, {0x83, "\x82\xa1"}, {0x84, "\x82\xa2"}, {0x85, "\x82\xa3"}, {0x86, "\x82\xa4"},
    {0x87, "\x82\xa5"}, {0x88, "\x82\xa6"}, {0x89, "\x82\xa7"}, {0x8a, "\x82\xa8"}, {0x8b, "\x82\xa9"}, {0x8c, "\x82\xaa"},
    {0x8d, "\x82\xab"}, {0x8e, "\x82\xac"}, {0x8f, "\x82\xad"}, {0x90, "\x82\xae"}, {0x91, "\x82\xaf"}, {0x92, "\x82\xb0"},
    {0x93, "\x82\xb1"}, {0x94, "\x82\xb2"}, {0x95, "\x82\xb3"}, {0x96, "\x82\xb4"}, {0x97, "\x82\xb5"}, {0x98, "\x82\xb6"},
    {0x99, "\x82\xb7"}, {0x9a, "\x82\xb8"}, {0x9b, "\x82\xb9"}, {0x9c, "\x82\xba"}, {0x9d, "\x82\xbb"}, {0x9e, "\x82\xbc"},
    {0x9f, "\x82\xbd"}, {0xa0, "\x82\xbe"}, {0xa1, "\x82\xbf"}, {0xa2, "\x82\xc0"}, {0xa3, "\x82\xc1"}, {0xa4, "\x82\xc2"},
    {0xa5, "\x82\xc3"}, {0xa6, "\x82\xc4"}, {0xa7, "\x82\xc5"}, {0xa8, "\x82\xc6"}, {0xa9, "\x82\xc7"}, {0xaa, "\x82\xc8"},
    {0xab, "\x82\xc9"}, {0xac, "\x82\xca"}, {0xad, "\x82\xcb"}, {0xae, "\x82\xcc"}, {0xaf, "\x82\xcd"}, {0xb0, "\x82\xce"},
    {0xb1, "\x82\xcf"}, {0xb2, "\x82\xd0"}, {0xb3, "\x82\xd1"}, {0xb4, "\x82\xd2"}, {0xb5, "\x82\xd3"}, {0xb6, "\x82\xd4"},
    {0xb7, "\x82\xd5"}, {0xb8, "\x82\xd6"}, {0xb9, "\x82\xd7"}, {0xba, "\x82\xd8"}, {0xbb, "\x82\xd9"}, {0xbc, "\x82\xda"},
    {0xbd, "\x82\xdb"}, {0xbe, "\x82\xdc"}, {0xbf, "\x82\xdd"},
};

void WifiConnection::ConvertLoginName(const char *src, char *dst) {
    LoginChar *table;
    u8 i = 0;
    u8 j;
    u32 count;
    dst[0] = 0;
    if (data_020ddb30->mLanguage == 1) {
        return;
    }
    while (src[i * 3]) {
        const u8 *p = (const u8 *) src + i * 3;
        switch (p[1]) {
            case 0x80:
                table = sPunctuation;
                count = 7;
                break;
            case 0x81:
                table = sHiragana;
                count = 63;
                break;
            case 0x82:
                table = sKana;
                count = 49;
                break;
            case 0x83:
                table = sKatakana;
                count = 53;
                break;
            case 0xbc:
                table = sUppercase;
                count = 56;
                break;
            case 0xbd:
                table = sLowercase;
                count = 28;
                break;
            case 0xbf:
                table = sYen;
                count = 1;
                break;
        }
        for (j = 0; j < count; ++j) {
            if (p[2] == table[j].last) {
                strcat(dst, table[j].sjis);
                break;
            }
        }
        ++i;
    }
}

static void *AllocateDwc(DWCAllocType name, u32 size, int align) {
    return Memory::AllocAligned(size, 0, align, NULL, 0);
}

static void FreeDwc(DWCAllocType name, void *data, u32 size) {
    if (data) {
        ::operator delete(data);
    }
}

static void LoginCallback(DWCError error, int profile, void *param) {
    switch (error) {
        case DWC_ERROR_NONE:
            WifiConnection::GetInstance()->OnLogin();
            break;
        case DWC_ERROR_DS_MEMORY_ANY:
        case DWC_ERROR_AUTH_ANY:
        case DWC_ERROR_AUTH_OUT_OF_SERVICE:
        case DWC_ERROR_AUTH_STOP_SERVICE:
        case DWC_ERROR_AC_ANY:
        case DWC_ERROR_NETWORK:
        case DWC_ERROR_GHTTP_ANY:
        case DWC_ERROR_DISCONNECTED:
        case DWC_ERROR_FATAL:
        case DWC_ERROR_FRIENDS_SHORTAGE:
        case DWC_ERROR_NOT_FRIEND_SERVER:
        case DWC_ERROR_MO_SC_CONNECT_BLOCK:
        case DWC_ERROR_SERVER_FULL:
        case DWC_ERROR_ND_ANY:
        case DWC_ERROR_ND_HTTP:
        case DWC_ERROR_SVL_ANY:
        case DWC_ERROR_SVL_HTTP:
        case DWC_ERROR_PROF_ANY:
        case DWC_ERROR_PROF_HTTP:
        case DWC_ERROR_20:
            break;
    }
}

static void ServersCallback(DWCError error, BOOL changed, void *param) {
    if (error == DWC_ERROR_NONE) {
        WifiConnection::GetInstance()->OnUpdateServers(true);
        if (changed) {
            WifiConnection::GetInstance()->SetFriendsChanged(true);
        }
    }
}

static void StatusCallback(int index, u8 status, const char *text, void *param) {
    WifiConnection::GetInstance()->SetFriendsChanged(true);
}

static void DeleteFriendCallback(int index, int src, void *param) {
    WifiConnection::GetInstance()->SetFriendsChanged(true);
    data_020ddb30->ClearFriend(index);
}

static void BuddyCallback(int index, void *param) {
    WifiConnection::GetInstance()->SetFriendsChanged(true);
}

static void MatchedCallback(DWCError error, BOOL cancel, void *param) {
    if (error == DWC_ERROR_NONE && !cancel) {
        WifiConnection::GetInstance()->OnMatched(true);
    }
}

static void TimeoutCallback(u8 aid) {
    WifiConnection::GetInstance()->UpdateTimeouts(aid, true);
}
static void SendCallback(int size, u8 aid) {}
static void ReceiveCallback(u8 aid, u8 *data, int size) {
    WifiConnection::GetInstance()->ResetTimeout(aid);
    MI_CpuCopy8(data, Multiplayer::GetInstance()->GetReceiveBuffer(aid), size);
}
static void ClosedCallback(DWCError error, BOOL local, BOOL server, u8 aid, int index, void *param) {
    if (error == DWC_ERROR_NONE) {
        WifiConnection::GetInstance()->OnClosed();
    }
}
