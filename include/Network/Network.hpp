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
    enum PacketType {
        PACKET_PLAYER = 1,
        PACKET_FLOOR_VOTE,
        PACKET_APPEARANCE,
        PACKET_STATS,
        PACKET_ABILITIES,
        PACKET_EQUIPMENT_FIRST_HALF,
        PACKET_EQUIPMENT_SECOND_HALF,
        PACKET_DUNGEON_LAYOUT,
        PACKET_FIRST_ENEMY_BLOCK,
        PACKET_SECOND_ENEMY_BLOCK,
        PACKET_EXCHANGE_TOKEN,
        PACKET_LOTIN_ITEMS,
        PACKET_MENU_TIME_LEFT,
        PACKET_LOTIN_ROLL,
        PACKET_VOTE,
        PACKET_COUNTDOWN,
        PACKET_HP_SP,
        PACKET_POSITION,
        PACKET_GIMMICK_FLAGS,
        PACKET_GIMMICK_DATA,
        PACKET_LAST_MAP_CHANGE,
        PACKET_MESSAGE_COUNTERS,
        PACKET_IDLE,
        PACKET_MOVE,
        PACKET_WALK,
        PACKET_MAP_CHANGE,
        PACKET_DUNGEON_REQUEST,
        PACKET_INTERACT,
        PACKET_ATTACK,
        PACKET_EVENT,
        PACKET_REGEN,
        PACKET_SPAWN,
        PACKET_SUMMON,
        PACKET_COMMAND,
        PACKET_TARGET_SKILL,
        PACKET_TARGET_SKILL_NO_CHARGE,
        PACKET_POSITION_SKILL,
        PACKET_POSITION_SKILL_NO_CHARGE,
        PACKET_LINE_SKILL,
        PACKET_POINTS_SKILL,
        PACKET_CIRCLE_SKILL,
        PACKET_ITEM_USE,
        PACKET_MESSAGE,
        PACKET_GAME_OVER_TIME_LEFT,
        PACKET_TYPE_COUNT
    };

    /* 000 */ u8 mPerPeer; // Multiplayer::Mode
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
    /* 22C */ u8 mSent;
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
    void FillSendBuffer();
    void UpdateSequence(u32 peers);
    u32 FindPacket(u32 sender, u32 type, u32 *index);
    u32 FindPacket(u32 sender, u32 type) {
        return this->FindPacket(sender, type, NULL);
    }
    bool FindSkillPacket(u32 sender, u32 *offset, u32 *type, bool *flag);
    void SetLocalId(u16 id);
    u32 GetSendSize();
    void SetSent(u8 sent);
    u32 GetFreeWords();
    void WriteWord(u32 index, u16 value);
    void WriteBytes(u32 index, const void *data, u32 size);
    void WriteString(u32 index, const char *text, u32 size);
    void CommitPacket(u32 words);
    u16 *GetPeerBuffer(u16 id);
    u8 WasSent();
    u16 MakeHeader(u16 sender, u16 type);
    u16 GetSender(u16 header);
    u16 GetPacketType(u16 header);

    bool SendHpSp(u16 sender, s8 dungeonNo, u16 slot, u32 hp, u32 sp);
    bool ReadHpSp(u32 offset, s8 *dungeonNo, u16 *slot, u32 *hp, u32 *sp);

    bool SendPosition(u16 sender, s8 dungeonNo, u16 slot, cVecFx32 position);
    bool ReadPosition(u32 offset, s8 *dungeonNo, u16 *slot, cVecFx32 *position);

    bool SendGimmickFlags(u16 sender, s8 dungeonNo, u16 flags);
    bool ReadGimmickFlags(u32 offset, s8 *dungeonNo, u16 *flags);

    bool SendGimmickData(u16 sender, s8 dungeonNo, u16 index, u32 value);
    bool ReadGimmickData(u32 offset, s8 *dungeonNo, u16 *index, u32 *value);

    bool SendLastMapChange(u16 sender, s8 dungeonNo, u16 mapCount, s8 number, s8 position);
    bool ReadLastMapChange(u32 offset, s8 *dungeonNo, u16 *mapCount, s8 *number, s8 *position);

    bool SendMessageCounters(u16 sender, const u16 *counters);
    u16 ReadMessageCounter(u32 offset, u16 index);

    bool SendIdle(u16 sender, fx32 duration);
    fx32 ReadIdleDuration(u32 offset);

    bool SendMove(u16 sender, cVecFx32 pos);
    cVecFx32 ReadMove(u32 offset);

    bool SendWalk(u16 sender, u16 angle, fx32 duration);
    u16 ReadWalkAngle(u32 offset);
    fx32 ReadWalkDuration(u32 offset);

    bool SendMapChange(u16 sender, u16 floor, u16 number, u16 position);
    u16 ReadMapChangeFloor(u32 offset);
    u16 ReadMapChangeNumber(u32 offset);
    u16 ReadMapChangePosition(u32 offset);

    bool SendDungeonRequest(u16 sender);

    bool SendInteract(u16 sender, u16 target);
    u16 ReadInteractTarget(u32 offset);

    bool SendAttack(u16 sender, u16 target);
    u16 ReadAttackTarget(u32 offset);

    bool SendEvent(u8 sequence, u16 source, u16 target, s32 type, s32 flags, s16 amount, u16 direction, u16 distance,
                   s16 condition, s16 duration, s16 hp, s16 sp);
    u8 ReadEventSequence(u32 offset);
    u16 ReadEventTarget(u32 offset);
    u16 ReadEventType(u32 offset);
    u16 ReadEventFlags(u32 offset);
    s16 ReadEventAmount(u32 offset);
    u16 ReadEventDirection(u32 offset);
    u16 ReadEventDistance(u32 offset);
    s16 ReadEventCondition(u32 offset);
    s16 ReadEventDuration(u32 offset);
    s16 ReadEventHp(u32 offset);
    s16 ReadEventSp(u32 offset);

    bool SendRegen(u16 sender, u32 hp, u32 sp);
    u32 ReadRegenHp(u32 offset);
    u32 ReadRegenSp(u32 offset);

    bool SendSpawn(u16 sender, u16 position, u16 enemy);
    u16 ReadSpawnPosition(u32 offset);
    u16 ReadSpawnEnemy(u32 offset);

    bool SendSummon(u16 sender, u16 position, u16 enemy);
    u16 ReadSummonPosition(u32 offset);
    u16 ReadSummonEnemy(u32 offset);

    bool SendCommand(u16 sender, u16 type, u16 target, u16 skill, u16 level, fx32 duration);
    u16 ReadCommandType(u32 offset);
    u16 ReadCommandTarget(u32 offset);
    u16 ReadCommandSkill(u32 offset);
    u16 ReadCommandLevel(u32 offset);
    fx32 ReadCommandDuration(u32 offset);

    bool SendTargetSkill(u16 sequence, u16 sender, bool flag, u16 skill, u16 level, u16 tier, u16 target, u16 charge);

    bool SendPositionSkill(u16 sequence, u16 sender, bool flag, u16 skill, u16 level, u16 tier, cVecFx32 pos, u16 charge);

    bool SendLineSkill(u16 sequence, u16 sender, bool flag, u16 skill, u16 level, u16 tier, cVecFx32 first, cVecFx32 second,
                       cVecFx32 third);

    bool SendPointsSkill(u16 sequence, u16 sender, bool flag, u16 skill, u16 level, u16 tier, u16 count,
                         const cVecFx32 *positions);

    bool SendCircleSkill(u16 sequence, u16 sender, bool flag, u16 skill, u16 level, u16 tier, cVecFx32 center, fx32 radius);
    u16 ReadSkillSequence(u32 offset);
    bool func_0207e578(u32 offset);
    u16 ReadSkillId(u32 offset);
    u16 ReadSkillLevel(u32 offset);
    u16 ReadSkillTier(u32 offset);
    u16 ReadSkillTarget(u32 offset);
    cVecFx32 ReadSkillPosition(u32 offset);
    u16 ReadSkillCharge(u32 offset);
    cVecFx32 ReadSkillLinePoint(u32 offset, u16 index);
    u16 ReadSkillPointCount(u32 offset);
    cVecFx32 ReadSkillPoint(u32 offset, u16 index);
    cVecFx32 ReadSkillCenter(u32 offset);
    fx32 ReadSkillRadius(u32 offset);

    bool SendItemUse(u16 sender, u16 target, u16 item, u16 rate);
    u16 ReadItemUseTarget(u32 offset);
    u16 ReadItemUseItem(u32 offset);
    u16 ReadItemUseRate(u32 offset);

    bool SendMessage(u16 sender, bool immediate, u16 counter, const char *text);
    void ReadMessage(u32 offset, bool *immediate, u16 *counter, char *text);

    bool SendGameOverTimeLeft(u16 sender, u16 time);
    u16 ReadGameOverTimeLeft(u32 offset);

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

    bool SendPlayer(u16 sender, const char *name, u16 aidBitmap, u16 startRequested);
    bool ReadPlayerName(u32 offset, char *name);
    u16 ReadStartRequested(u32 offset);
    u16 ReadAidBitmap(u32 offset);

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

    bool SendMenuTimeLeft(u16 sender, u16 seconds);
    u16 ReadMenuTimeLeft(u32 offset);

    bool SendLotinRoll(u16 sender, u16 index, u16 roll, u16 ready);
    u16 ReadLotinRollIndex(u32 offset);
    u16 ReadLotinRoll(u32 offset);
    u16 ReadLotinRollsReady(u32 offset);

    bool SendVote(u16 sender, u16 choice, u16 ready);
    u16 ReadVote(u32 offset);
    u16 ReadVoteReady(u32 offset);

    bool SendCountdown(u16 sender, u16 time);
    u16 ReadCountdown(u32 offset);

    bool SendAppearance(u16 sender, CharacterAppearance appearance, s32 job, bool option, const char *name, u16 ready);
    bool ReadAppearance(u32 offset, u16 id, CharacterAppearance *appearance);
    bool ReadAppearanceOption(u32 offset);
    bool ReadAppearanceName(u32 offset, char *name);
    u16 ReadAppearanceReady(u32 offset);

    bool SendStats(u16 sender, UnitStats stats, u16 ready);
    bool ReadStats(u32 offset, UnitStats *stats);
    u16 ReadStatsReady(u32 offset);

    bool SendAbilities(u16 sender, const s32 *ids, const u8 *levels, u16 count, u16 ready);
    u16 GetAbilityCount(u32 offset);
    bool ReadAbility(u32 offset, u16 index, s32 *id, u8 *level);
    u16 ReadAbilitiesReady(u32 offset);

    bool SendEquipmentFirstHalf(u16 sender, const Equipment *items, u16 ready);
    Equipment ReadEquipmentFirstHalf(u32 offset, s32 index);
    u16 ReadEquipmentFirstHalfReady(u32 offset);

    bool SendEquipmentSecondHalf(u16 sender, const Equipment *items, u16 ready);
    Equipment ReadEquipmentSecondHalf(u32 offset, s32 index);
    u16 ReadEquipmentSecondHalfReady(u32 offset);

    bool SendDungeonLayout(u16 sender, s8 floor, s8 type, s8 number, s8 gimmick, s8 start, s8 goal, const s8 *areas,
                           const u8 *routes, const u32 *gimmickData, u16 ready);
    bool ReadDungeonLayout(u32 offset, s8 *floor, s8 *type, s8 *number, s8 *gimmick, s8 *start, s8 *goal);
    s8 ReadDungeonArea(u32 offset, u32 index);
    u8 ReadDungeonRoutes(u32 offset, u32 index);
    u32 ReadDungeonGimmickData(u32 offset, u32 index);
    u16 ReadDungeonLayoutReady(u32 offset);

    bool SendFirstEnemyBlock(u16 sender, const s16 *enemies, u16 ready);
    s16 ReadFirstEnemyBlock(u32 offset, u32 row, u32 column);
    u16 ReadFirstEnemyBlockReady(u32 offset);

    bool SendSecondEnemyBlock(u16 sender, const s16 *enemies, u16 ready);
    s16 ReadSecondEnemyBlock(u32 offset, u32 row, u32 column);
    u16 ReadSecondEnemyBlockReady(u32 offset);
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
    /* 44 */ s32 mError;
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
    bool Stop(s32 force);
    void SetError(int error);
    void Reset();
    bool IsBusy() const;
    bool IsClosing() const;
    bool IsStopped() const;
    bool IsReady() const;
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
    /* ECA */ bool mIgnoreErrors;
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
    /* EF3 */ bool mLoggedIn;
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
    bool IsConnectError(int code) const;
    bool IsServiceBusyError(int code) const;
    bool IsRemovedIdError(int code) const;
    bool IsServiceEndedError(int code) const;
    bool IsAccessPointBusyError(int code) const;
    bool IsNoAccessPointError(int code) const;
    bool IsIncompatibleAccessPointError(int code) const;
    bool func_020a5ac0(int code) const;
    bool func_020a5ad8(int code) const;
    bool IsNoResponseError(int code) const;
    u8 GetErrorIndex(int code) const;
    void ConvertLoginName(const char *src, char *dst);

    bool Init();
    bool Connect(DWCUserData *user, DWCFriendData *friends, int count, u8 *buffer);
    bool StartMatching(int mode);
    bool Disconnect();
    bool Close();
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
    void UpdateTimeouts(u32 index, bool increment);
    bool HasTimedOut();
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
    /* 02 */ u8 source;
    /* 03 */ u8 target;
    /* 04 */ s32 type;
    /* 08 */ s32 flags;
    /* 0C */ s16 amount;
    /* 0E */ u16 direction;
    /* 10 */ u16 distance;
    /* 12 */ s16 condition;
    /* 14 */ s16 duration;
    /* 16 */ s16 hp;
    /* 18 */ s16 sp;
    /* 1C */
};

struct MultiplayerAction {
    /* 00 */ u8 sequence;
    /* 01 */ u8 type;
    /* 02 */ u8 caster;
    /* 03 */ u8 target;
    /* 04 */ u16 skill;
    /* 06 */ u16 level;
    /* 08 */ u16 tier;
    /* 0A */ u16 charge;
    /* 0C */ u8 count;
    /* 10 */ fx32 radius;
    /* 14 */ cVecFx32 positions[3];
    /* 44 */
};

class Multiplayer {
public:
    enum Mode {
        MODE_NONE,
        MODE_LOCAL,
        MODE_WIFI
    };

    /* 000 */ s32 mMode;
    /* 004 */ bool mErrorReported;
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
            if (GetInstance()->mMode != MODE_LOCAL && GetInstance()->mMode != MODE_WIFI) {
                active = false;
            }
        }
        return active;
    }

    void ClearBuffers(s32 mode);
    void Update();
    void CheckLocalError();
    void CheckWifiError();
    void UpdateLocal();
    void StepSharing();
    void SendWifi();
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
    void StopLocal(int force);
    bool ConnectLocal(u32 parent, const u8 *ssid);
    bool SetLocalEntry(bool enabled);
    void SetLocalError(int error);
    s32 GetLocalError();
    bool InitWifi();
    bool ConnectWifi(DWCUserData *user, DWCFriendData *friends, int count);
    bool StartWifiMatching(int mode);
    void DisconnectWifi();
    void CloseWifi();

    void AddEvent(u8 source, u8 target, s32 type, s32 flags, s16 amount, u16 direction, u16 distance, s16 condition,
                  s16 duration, s16 hp, s16 sp);
    MultiplayerEvent *GetLastEvent();
    u8 GetEventSequence();
    bool RecordEvent(u32 sender, u16 sequence);
    void ClearEvents();
    void AddTargetAction(u8 caster, u16 skill, u16 level, u16 tier, u16 target, u16 charge);
    void AddPositionAction(u8 caster, u16 skill, u16 level, u16 tier, const cVecFx32 &position, u16 charge);
    void AddPointsAction(u8 caster, u16 skill, u16 level, u16 tier, u8 count, const cVecFx32 *positions);
    void AddLineAction(u8 caster, u16 skill, u16 level, u16 tier, const cVecFx32 &first, const cVecFx32 &second,
                       const cVecFx32 &third);
    void AddCircleAction(u8 caster, u16 skill, u16 level, u16 tier, const cVecFx32 &center, fx32 radius);
    MultiplayerAction *GetLastAction();
    u8 GetActionSequence();
    bool RecordAction(u32 sender, u8 sequence);
    void ClearActions();
    void func_020814d0();
};
