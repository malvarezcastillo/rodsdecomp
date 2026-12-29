#pragma once

#include "Graphics/cVecFx32.hpp"
#include "Item/cItemBase.hpp"

// Include the C++ standard headers before NitroDWC opens its C linkage block.
#include <time.h>
#include <wchar.h>
#define _NITRO
#include <base/dwc_core.h>
#undef _NITRO
#undef sscanf
#undef snprintf
#undef sprintf

struct CharacterAppearance;
struct UnitStats;
struct Equipment;
class cVecFx32;

class Network {
public:
    /* 000 */ u8 mPerPeer; // 0 single player, 1 local wireless, 2 Wi-Fi
    /* 002 */ u16 mLocalId;
    /* 004 */ u16 *mSend;
    /* 008 */ u16 *mData;
    /* 00C */ u16 *mSingleData;
    /* 010 */ u16 *mLocalData;
    /* 014 */ u16 mSequence[3];
    /* 01C */ u32 mSendWords;
    /* 020 */ u16 mQueue[256];
    /* 220 */ u32 mRead;
    /* 224 */ u32 mWrite;
    /* 228 */ u32 mPacketCount;
    /* 22C */ u8 mUnk_22C;
    /* 22D */ bool mRepeated;
    /* 22E */ bool mSkipped;
    /* 230 */ u16 mReceivedSequence[3];
    /* 238 */ u32 mOffset;
    /* 23C */ u32 mPeer;
    /* 240 */ u32 mPackets[32];
    /* 2C0 */

    Network();
    static void Create();
    static Network *GetInstance();
    void Update();
    void Init(bool single, bool local, u16 id, u8 *send, u8 *receive);
    void func_0207c958();
    void UpdateSequence(u32 peers);
    u32 FindPacket(u32 sender, u32 type, u32 *index);
    u32 FindPacket(u32 sender, u32 type) {
        return this->FindPacket(sender, type, NULL);
    }
    bool func_0207cd3c(u32 sender, u32 *offset, u32 *type, bool *flag);
    void SetLocalId(u16 id);
    u32 GetSendSize();
    void func_0207ceec(u8 value);
    u32 GetFreeWords();
    void WriteWord(u32 index, u16 value);
    void WriteBytes(u32 index, const void *data, u32 size);
    void WriteString(u32 index, const char *text, u32 size);
    void CommitPacket(u32 words);
    u16 *GetPeerBuffer(u16 id);
    u8 func_0207cef4();
    u16 MakeHeader(u16 sender, u16 type);
    u16 GetSender(u16 header);
    u16 GetPacketType(u16 header);

    bool func_0207cefc(u16 sender, s8 id, u16 arg, u32 first, u32 second);
    bool func_0207cf60(u32 offset, s8 *id, u16 *arg, u32 *first, u32 *second);

    bool func_0207d018(u16 sender, s8 id, u16 arg, cVecFx32 position);
    bool func_0207d070(u32 offset, s8 *id, u16 *arg, cVecFx32 *position);

    bool func_0207d10c(u16 sender, s8 id, u16 arg);
    bool func_0207d158(u32 offset, s8 *id, u16 *arg);

    bool func_0207d1c4(u16 sender, s8 id, u16 arg, u32 value);
    bool func_0207d21c(u32 offset, s8 *id, u16 *arg, u32 *value);

    bool func_0207d2b0(u16 sender, s8 id, u16 arg, s8 x, s8 y);
    bool func_0207d318(u32 offset, s8 *id, u16 *arg, s8 *x, s8 *y);

    bool func_0207d3b8(u16 sender, const u16 *values);
    u16 func_0207d410(u32 offset, u16 index);

    bool func_0207d454(u16 sender, fx32 value);
    fx32 func_0207d494(u32 offset);

    bool SendMove(u16 sender, cVecFx32 pos);
    cVecFx32 ReadMove(u32 offset);

    bool func_0207d5d8(u16 sender, u16 arg, fx32 value);
    u16 func_0207d624(u32 offset);
    fx32 func_0207d65c(u32 offset);

    bool func_0207d6b8(u16 sender, u16 a, u16 b, u16 c);
    u16 func_0207d710(u32 offset);
    u16 func_0207d748(u32 offset);
    u16 func_0207d780(u32 offset);

    bool func_0207d7b8(u16 sender);

    bool func_0207d7ec(u16 sender, u16 a);
    u16 func_0207d82c(u32 offset);

    bool func_0207d864(u16 sender, u16 a);
    u16 func_0207d8a4(u32 offset);

    bool func_0207d8dc(u8 id, u16 sender, u16 a, s32 b, s32 c, s16 d, u16 e, u16 f, s16 g, s16 h, s16 i, s16 j);
    u8 func_0207d998(u32 offset);
    u16 func_0207d9d4(u32 offset);
    u16 func_0207da0c(u32 offset);
    u16 func_0207da44(u32 offset);
    s16 func_0207da7c(u32 offset);
    u16 func_0207dab4(u32 offset);
    u16 func_0207daec(u32 offset);
    s16 func_0207db24(u32 offset);
    s16 func_0207db5c(u32 offset);
    s16 func_0207db94(u32 offset);
    s16 func_0207dbcc(u32 offset);

    bool func_0207dc04(u16 sender, u32 first, u32 second);
    u32 func_0207dc58(u32 offset);
    u32 func_0207dca0(u32 offset);

    bool func_0207dce8(u16 sender, u16 a, u16 b);
    u16 func_0207dd34(u32 offset);
    u16 func_0207dd70(u32 offset);

    bool func_0207ddac(u16 sender, u16 a, u16 b);
    u16 func_0207ddf8(u32 offset);
    u16 func_0207de34(u32 offset);

    bool func_0207de70(u16 sender, u16 a, u16 b, u16 c, u16 d, fx32 value);
    u16 func_0207dee0(u32 offset);
    u16 func_0207df18(u32 offset);
    u16 func_0207df50(u32 offset);
    u16 func_0207df88(u32 offset);
    fx32 func_0207dfc0(u32 offset);

    bool func_0207e01c(u16 id, u16 sender, bool flag, u16 a, u16 b, u16 c, u16 d, u16 e);

    bool func_0207e0a4(u16 id, u16 sender, bool flag, u16 a, u16 b, u16 c, cVecFx32 pos, u16 arg);

    bool func_0207e17c(u16 id, u16 sender, bool flag, u16 a, u16 b, u16 c, cVecFx32 first, cVecFx32 second, cVecFx32 third);

    bool func_0207e30c(u16 id, u16 sender, bool flag, u16 a, u16 b, u16 c, u16 count, const cVecFx32 *positions);

    bool func_0207e424(u16 id, u16 sender, bool flag, u16 a, u16 b, u16 c, cVecFx32 pos, fx32 value);
    u16 func_0207e500(u32 offset);
    bool func_0207e578(u32 offset);
    u16 func_0207e630(u32 offset);
    u16 func_0207e6a8(u32 offset);
    u16 func_0207e720(u32 offset);
    u16 func_0207e798(u32 offset);
    cVecFx32 func_0207e7d8(u32 offset);
    u16 func_0207e85c(u32 offset);
    cVecFx32 func_0207e89c(u32 offset, u16 index);
    u16 func_0207e92c(u32 offset);
    cVecFx32 func_0207e964(u32 offset, u16 index);
    cVecFx32 func_0207e9e4(u32 offset);
    fx32 func_0207ea44(u32 offset);

    bool func_0207eaa0(u16 sender, u16 a, u16 b, u16 c);
    u16 func_0207eaf8(u32 offset);
    u16 func_0207eb30(u32 offset);
    u16 func_0207eb68(u32 offset);

    bool func_0207eba0(u16 sender, bool flag, u16 id, const char *text);
    void func_0207ebf8(u32 offset, bool *flag, u16 *id, char *text);

    bool func_0207ec80(u16 sender, u16 a);
    u16 func_0207ecc0(u32 offset);

    u16 ReadWord(u32 offset, u16 packet, u32 field) {
        u16 result = 0;
        u16 *data  = mData;
        if (mPerPeer) {
            data = GetPeerBuffer(mPeer);
        }
        if (GetPacketType(data[offset]) == packet) {
            result = (data + offset)[field];
        }
        return result;
    }

    bool func_020a1658(u16 sender, const char *text, u16 a, u16 b);
    bool func_020a16b0(u32 offset, char *text);
    u16 func_020a1700(u32 offset);
    u16 func_020a1738(u32 offset);

    bool SendFloorVote(u16 sender, u16 lastFloorOption, u16 vote, u16 ready);
    u16 ReadFloorVote(u32 offset);
    u16 ReadFloorReady(u32 offset);

    bool SendExchangeToken(u16 sender, DWCFriendData token, u16 ready);
    DWCFriendData ReadExchangeToken(u32 offset);
    u16 ReadExchangeReady(u32 offset);

    bool WriteLotinItem(u32 index, u16 type, u16 id);

    bool SendLotinItems(u16 sender, u16 count, u16 ready);
    u16 ReadLotinCount(u32 offset);
    bool ReadLotinItem(u32 offset, u32 index, ItemType *type, u8 *id);
    u16 ReadLotinItemsReady(u32 offset);

    bool func_020a1ac8(u16 sender, u16 a);
    u16 func_020a1b08(u32 offset);

    bool SendLotinRoll(u16 sender, u16 index, u16 roll, u16 ready);
    u16 ReadLotinRollIndex(u32 offset);
    u16 ReadLotinRoll(u32 offset);
    u16 ReadLotinRollsReady(u32 offset);

    bool func_020a1c40(u16 sender, u16 a, u16 b);
    u16 func_020a1c8c(u32 offset);
    u16 func_020a1cc4(u32 offset);

    bool func_020a1cfc(u16 sender, u16 a);
    u16 func_020a1d48(u32 offset);

    bool SendAppearance(u16 sender, CharacterAppearance appearance, s32 arg, bool flag, const char *text, u16 value);
    bool ReadAppearance(u32 offset, u16 id, CharacterAppearance *appearance);
    bool func_020a1ea4(u32 offset);
    bool func_020a1ee4(u32 offset, char *text);
    u16 func_020a1f34(u32 offset);

    bool SendStats(u16 sender, UnitStats stats, u16 value);
    bool ReadStats(u32 offset, UnitStats *stats);
    u16 func_020a2158(u32 offset);

    bool SendAbilities(u16 sender, const s32 *ids, const u8 *levels, u16 count, u16 arg);
    u16 GetAbilityCount(u32 offset);
    bool ReadAbility(u32 offset, u16 index, s32 *id, u8 *level);
    u16 func_020a22d0(u32 offset);

    bool SendEquipmentFirstHalf(u16 sender, const Equipment *items, u16 arg);
    Equipment ReadEquipmentFirstHalf(u32 offset, s32 index);
    u16 func_020a2430(u32 offset);

    bool SendEquipmentSecondHalf(u16 sender, const Equipment *items, u16 arg);
    Equipment ReadEquipmentSecondHalf(u32 offset, s32 index);
    u16 func_020a2594(u32 offset);

    bool func_020a25cc(u16 sender, s8 value0, s8 value1, s8 value2, s8 value3, s8 value4, s8 value5, const s8 *first,
                       const u8 *second, const u32 *values, u16 arg);
    bool func_020a2774(u32 offset, s8 *value0, s8 *value1, s8 *value2, s8 *value3, s8 *value4, s8 *value5);
    s8 func_020a2854(u32 offset, u32 index);
    u8 func_020a28a8(u32 offset, u32 index);
    u32 func_020a2900(u32 offset, u32 index);
    u16 func_020a2948(u32 offset);

    bool func_020a2980(u16 sender, const s16 *values, u16 arg);
    s16 func_020a29fc(u32 offset, u32 row, u32 column);
    u16 func_020a2a48(u32 offset);

    bool func_020a2a80(u16 sender, const s16 *values, u16 arg);
    s16 func_020a2afc(u32 offset, u32 row, u32 column);
    u16 func_020a2b48(u32 offset);
};

class LocalWireless {
public:
    enum Request {
        InitRequest               = 1,
        ResetRequest              = 2,
        MeasureRequest            = 4,
        SetParentRequest          = 8,
        StartParentRequest        = 0x10,
        StartMPRequest            = 0x20,
        GameInfoRequest           = 0x40,
        EntryRequest              = 0x80,
        DisconnectChildrenRequest = 0x100,
        EndMPRequest              = 0x200,
        EndParentRequest          = 0x400,
        ScanRequest               = 0x800,
        EndScanRequest            = 0x1000,
        ConnectRequest            = 0x2000,
        DisconnectRequest         = 0x4000,
        EndRequest                = 0x8000
    };

    /* 00 */ bool mUnk_00;
    /* 01 */ bool mClosing;
    /* 04 */ s32 mMode;
    /* 08 */ s32 mState;
    /* 0C */ u32 mPending;
    /* 10 */ bool mStopRequested;
    /* 12 */ u16 mTgid;
    /* 14 */ bool mParent;
    /* 15 */ u8 mChannel;
    /* 16 */ u8 mEntry;
    /* 17 */ bool mUnk_17;
    /* 18 */ u16 mChannels;
    /* 1A */ u8 mBusyRatio;
    /* 1B */ u8 mScanTimeout[3];
    /* 1E */ u16 mFound;
    /* 20 */ u8 mParentIndex;
    /* 21 */ u8 mSsid[WM_SIZE_CHILD_SSID];
    /* 3A */ u16 mAid;
    /* 3C */ u16 mCharacter;
    /* 3E */ u16 mAidBitmap;
    /* 40 */ bool mReceived;
    /* 44 */ s32 mUnk_44;
    /* 48 */

    LocalWireless();
    ~LocalWireless();
    static void SetInstance(LocalWireless *instance);
    static void ClearInstance();
    static LocalWireless *GetInstance();
    void Initialize();
    void ResetChannels();
    void MeasureChannel();
    void SetParentParameters();
    void StartParent();
    void StartParentMP();
    void StartParentSharing();
    void SetGameInfo();
    void SetEntry(bool enabled);
    void EndParentSharing();
    void DisconnectChildren();
    void EndParentMP();
    void EndParent();
    void StartScan();
    void ContinueScan();
    void EndScan();
    void StopScan();
    void Connect();
    void StartChildMP();
    void StartChildSharing();
    void CheckSharing();
    void EndChildSharing();
    void EndChildMP();
    void Disconnect();
    void ResetWireless();
    void End();
    void Shutdown();
    void FreeBuffers();
    void Clear();
    bool SetMode(s32 mode);
    bool IsMode(s32 mode) const;
    bool SetState(s32 state);
    s32 GetState() const;
    bool IsState(s32 state) const;
    void SetPending(u32 request, bool enabled);

    bool Init();
    bool Start(bool parent, const u16 *info);
    bool ConnectToParent(u32 index, const u8 *ssid);
    bool ChangeEntry(bool enabled);
    void func_020a43d4(bool enabled);
    void Update();
    void StepSharing(u8 *data);
    int GetError() const;
    bool Receive(u16 aid, u8 *buffer);
    bool IsSharing() const;
    bool IsConnected(u32 aid) const;
    int GetLinkLevel() const;
    void CreateExchangeToken(const DWCUserData *user, DWCFriendData *token);
    void CreateFriendToken(const DWCUserData *user, DWCFriendData *token);
    bool IsEqualFriendData(const DWCFriendData *first, const DWCFriendData *second);
    bool IsValidFriendData(const DWCFriendData *data);
    bool func_020a403c(s32 arg);
    void func_020a462c(int value);
    void Reset();
    bool func_020a464c() const;
    bool IsClosing() const;
    bool func_020a47c0() const;
    bool func_020a47d0() const;
    bool IsParentFound(u32 index) const;
    WMBssDesc *GetParent(u32 index);
    void SetAidBitmap(u16 bitmap);
    u16 GetAidBitmap() const;
    void AdvanceState(s32 state);
    void ClearPending(u32 request);
    void ClearAllPending();
    void SelectChannel(u8 channel, u8 busyRatio);
    void UpdateParentList(bool found, bool entry);
    void UpdateChild(u16 aid, const u8 *mac, const u8 *ssid, bool connected);
    void SetConnected(u16 aid, bool connected);
};

extern WMScanParam gScanParam;
extern u16 gUserGameInfo[42];
extern WMBssDesc gParents[3];
extern WMDataSharingInfo gSharing;
extern WMDataSet gDataSet;

class WifiConnection {
public:
    /* 000 */ s32 mState;
    /* 004 */ DWCInetControl mInet;
    /* 068 */ DWCFriendsMatchControl mMatch;
    /* E78 */ DWCApInfo mAp;
    /* EB4 */ s32 mApType;
    /* EB8 */ s32 mMatchMode;
    /* EBC */ DWCUserData *mUser;
    /* EC0 */ DWCFriendData *mFriends;
    /* EC4 */ int mFriendCount;
    /* EC8 */ bool mClosing;
    /* EC9 */ bool mDisconnecting;
    /* ECA */ bool mUnk_ECA;
    /* ECC */ s32 mInitResult;
    /* ED0 */ DWCInetResult mInetStatus;
    /* ED4 */ s32 mUnk_ED4;
    /* ED8 */ DWCIngamesnCheckResult mNameCheck;
    /* EDC */ DWCError mError;
    /* EE0 */ DWCErrorType mErrorType;
    /* EE4 */ s32 mErrorCode;
    /* EE8 */ u8 mErrorIndex;
    /* EEC */ u32 mSendCount;
    /* EF0 */ bool mUnk_EF0;
    /* EF1 */ bool mChanged;
    /* EF2 */ u8 mUnk_EF2;
    /* EF3 */ bool mUnk_EF3;
    /* EF4 */ bool mConnected;
    /* EF5 */ u8 mTimeouts[3];
    /* EF8 */ bool mTimedOut;
    /* EFA */ u16 mLocalId;
    /* EFC */ u16 mCharacter;
    /* F00 */ u8 *mReceiveBuffer;
    /* F04 */ u16 mAidBitmap;
    /* F06 */ u8 mHostCount;
    /* F07 */ bool mUnk_F07;
    /* F08 */ u32 mUnk_F08[3];
    /* F14 */

    WifiConnection();
    ~WifiConnection();
    static void SetInstance(WifiConnection *instance);
    static void ClearInstance();
    static WifiConnection *GetInstance();
    bool SetState(int state);
    int GetState() const;
    bool IsState(int state) const;
    void SetMatchMode(int mode);
    void SetInitResult(int result);
    void SetInetStatus(DWCInetResult status);
    void SetNameCheck(DWCIngamesnCheckResult result);
    void SetErrorCode(int code);
    void SetErrorIndex(int code);
    void func_020a50b8(bool value);
    void SetChanged(bool value);
    void SetLoggedIn(bool value);
    void SetConnected(bool value);
    bool IsDisconnecting() const;
    void CheckError();
    void ResetError();
    void Initialize();
    void ConnectInet();
    void ProcessInet();
    void Login();
    void ProcessLogin();
    void UpdateServers();
    void ProcessServers();
    void ConnectToAnybody();
    void ConnectToFriends();
    void ProcessMatching();
    void SetBuffers();
    void ProcessConnection();
    void CloseConnection();
    void CancelMatching();
    void ShutdownFriendsMatch();
    void func_020a57f0();
    void CleanupInet();
    bool func_020a58ac(int code) const;
    bool func_020a5980(int code) const;
    bool func_020a59c8(int code) const;
    bool func_020a59e0(int code) const;
    bool func_020a59f8(int code) const;
    bool func_020a5a24(int code) const;
    bool func_020a5a58(int code) const;
    bool func_020a5ac0(int code) const;
    bool func_020a5ad8(int code) const;
    bool func_020a5b38(int code) const;
    u8 GetErrorIndex(int code) const;
    void ConvertLoginName(const char *src, char *dst);

    bool Init();
    bool func_020a5edc(DWCUserData *user, DWCFriendData *friends, int count, u8 *buffer);
    bool func_020a5f1c(int mode);
    bool func_020a5f84();
    bool func_020a5ffc();
    void Update();
    bool Send(const u8 *data, u32 size);
    void ClearError();
    void SetDisconnecting(bool value);
    u16 GetAidBitmap() const;
    bool IsConnected(u32 aid) const;
    u8 GetHostCount() const;
    int GetLinkLevel() const;
    int GetNumConnectionHost();
    void ResetTimeout(u32 index);
    void func_020a63a4(u32 index, bool increment);
    bool func_020a6400();
    bool HasFatalError();
    void CreateUserData(DWCUserData *user);
    bool CheckUserData(const DWCUserData *user);
    bool HasProfile(const DWCUserData *user);
    bool CheckValidConsole(const DWCUserData *user);
    bool IsDirty(const DWCUserData *user);
    void ClearDirtyFlag(DWCUserData *user);
    void ReportUserData(const DWCUserData *user);
    void CreateExchangeToken(const DWCUserData *user, DWCFriendData *token);
    u64 CreateFriendKey(const DWCUserData *user);
    void CreateFriendToken(const DWCUserData *user, DWCFriendData *token, u64 key);
    u64 GetFriendKey(const DWCFriendData *data);
    bool CheckFriendKey(const DWCUserData *user, u64 key);
    bool IsEqualFriendData(const DWCFriendData *first, const DWCFriendData *second);
    bool IsValidFriendData(const DWCFriendData *data);
    int GetFriendDataType(const DWCFriendData *data);
    int GetProfileId(const DWCUserData *user, const DWCFriendData *data);
    void ClearBuddyFlag(DWCFriendData *data);
    void OnLogin();
    void SetFriendsChanged(bool changed);
    void OnUpdateServers(bool loggedIn);
    void OnMatched(bool connected);
    void OnClosed();
};

struct MultiplayerEvent {
    /* 00 */ u16 sequence;
    /* 02 */ u8 sender;
    /* 03 */ u8 id;
    /* 04 */ s32 value1;
    /* 08 */ s32 value2;
    /* 0C */ s16 arg1;
    /* 0E */ u16 arg2;
    /* 10 */ u16 arg3;
    /* 12 */ s16 arg4;
    /* 14 */ s16 arg5;
    /* 16 */ s16 arg6;
    /* 18 */ s16 arg7;
    /* 1C */
};

struct MultiplayerAction {
    /* 00 */ u8 sequence;
    /* 01 */ u8 type;
    /* 02 */ u8 caster;
    /* 03 */ u8 id;
    /* 04 */ u16 arg1;
    /* 06 */ u16 arg2;
    /* 08 */ u16 arg3;
    /* 0A */ u16 arg4;
    /* 0C */ u8 count;
    /* 10 */ fx32 value;
    /* 14 */ cVecFx32 positions[3];
    /* 44 */
};

class Multiplayer {
public:
    /* 000 */ s32 mMode;
    /* 004 */ bool mUnk_04;
    /* 006 */ u16 mCounters[3];
    /* 00C */ char mMessage[36];
    /* 030 */ u32 mDuration;
    /* 034 */ OSTick mStartTime;
    /* 03C */ u32 mDuration2;
    /* 040 */ OSTick mStartTime2;
    /* 048 */ bool mUnk_48;
    /* 049 */ bool mUnk_49;
    /* 04A */ u8 mReceive[3][168];
    /* 242 */ u8 mSend[168];
    /* 2EC */ MultiplayerEvent mEvents[32];
    /* 66C */ u8 mEventSequence;
    /* 66E */ u16 mSeenEvents[3][32];
    /* 72E */ u8 mLastEvent;
    /* 72F */ u8 mEventIndex;
    /* 730 */ MultiplayerAction mActions[4];
    /* 840 */ u8 mActionSequence;
    /* 841 */ u8 mSeenActions[3][4];
    /* 84D */ u8 mLastAction;
    /* 84E */ u8 mActionIndex;
    /* 850 */

    Multiplayer();
    ~Multiplayer();

    LocalWireless *GetLocal() {
        return LocalWireless::GetInstance();
    }
    WifiConnection *GetWifi() {
        return WifiConnection::GetInstance();
    }
    static bool CreateLocal();
    static void DestroyLocal();
    static bool CreateWifi();
    static void DestroyWifi();
    static void SetInstances(LocalWireless *local, WifiConnection *wifi, Multiplayer *multiplayer);
    static void ClearInstances();
    static Multiplayer *GetInstance();

    static bool IsActive() {
        bool active = false;
        if (GetInstance()) {
            active = true;
            if (GetInstance()->mMode != 1 && GetInstance()->mMode != 2) {
                active = false;
            }
        }
        return active;
    }

    void func_02080458(s32 mode);
    void Update();
    void CheckLocalError();
    void CheckWifiError();
    void func_02080688();
    void func_02080698();
    void func_020806c0();
    u8 *GetReceiveBuffer(u32 index);
    u8 *GetSendBuffer();
    u16 GetLocalId();
    static u16 GetLocalPlayerId() {
        u16 id = 0;
        if (GetInstance()) {
            id = GetInstance()->GetLocalId();
        }
        return id;
    }
    u16 GetAidBitmap();
    bool IsConnected(u32 aid);
    int GetLinkLevel();
    void SetCounter(u32 index, u16 value);
    u16 GetCounter(u32 index);
    u16 IncrementCounter();
    u16 *GetCounters();
    void SetMessage(const char *text);
    char *GetMessage();
    void ResetTimers();
    bool StartTimer(int timer);
    void SetTimer(int timer, u32 duration);
    u16 GetTimeLeft(int timer);
    bool IsTimerActive(int timer);
    bool CheckTimeout(int timer);

    void CreateExchangeToken(const DWCUserData *user, DWCFriendData *token);
    void CreateFriendToken(const DWCUserData *user, DWCFriendData *token, u64 key);
    bool IsEqualFriendData(const DWCFriendData *first, const DWCFriendData *second);
    bool IsValidFriendData(const DWCFriendData *data);
    int GetProfileId(const DWCUserData *user, const DWCFriendData *data);
    bool InitLocal();
    bool StartLocal(bool parent, const u16 *info);
    void func_02080c60(int arg);
    bool ConnectLocal(u32 parent, const u8 *ssid);
    bool SetLocalEntry(bool enabled);
    void SetLocalError(int error);
    s32 func_02080cf4();
    bool InitWifi();
    bool func_02080d14(DWCUserData *user, DWCFriendData *friends, int count);
    bool func_02080d60(int mode);
    void func_02080d78();
    void func_02080d88();

    void AddEvent(u8 sender, u8 id, s32 value1, s32 value2, s16 a, u16 b, u16 c, s16 d, s16 e, s16 f, s16 g);
    MultiplayerEvent *GetLastEvent();
    u8 GetEventSequence();
    bool RecordEvent(u32 sender, u16 sequence);
    void ClearEvents();
    void func_02080f28(u8 caster, u16 a, u16 b, u16 c, u16 id, u16 d);
    void func_02081008(u8 caster, u16 a, u16 b, u16 c, const cVecFx32 &pos, u16 d);
    void func_020810e8(u8 caster, u16 a, u16 b, u16 c, u8 count, const cVecFx32 *positions);
    void func_0208120c(u8 caster, u16 a, u16 b, u16 c, const cVecFx32 &first, const cVecFx32 &second, const cVecFx32 &third);
    void func_020812e0(u8 caster, u16 a, u16 b, u16 c, const cVecFx32 &pos, fx32 value);
    MultiplayerAction *GetLastAction();
    u8 GetActionSequence();
    bool RecordAction(u32 sender, u8 sequence);
    void ClearActions();
    void func_020814d0();
};
