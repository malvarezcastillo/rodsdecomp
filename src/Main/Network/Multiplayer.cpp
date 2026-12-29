#include "Graphics/FadeManager.hpp"
#include "Network/Network.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CAdvScript.hpp"

static Multiplayer *sInstance;

Multiplayer::Multiplayer() :
    mMode(),
    mErrorReported(),
    mDuration(3100),
    mStartTime(),
    mDuration2(3100),
    mStartTime2(),
    mUnk_48(true),
    mUnk_49(),
    mReceive(),
    mSend(),
    mEventSequence(),
    mLastEvent(),
    mEventIndex(),
    mActionSequence(),
    mLastAction(),
    mActionIndex() {
    for (u32 i = 0; i < 3; i++) {
        mCounters[i] = 0;
    }
    ClearEvents();
    ClearActions();
}

Multiplayer::~Multiplayer() {}

void Multiplayer::SetInstances(LocalWireless *local, WifiConnection *wifi, Multiplayer *multiplayer) {
    if (local) {
        LocalWireless::SetInstance(local);
    } else if (wifi) {
        WifiConnection::SetInstance(wifi);
    }
    sInstance = multiplayer;
}

void Multiplayer::ClearInstances() {
    sInstance = NULL;
    LocalWireless::ClearInstance();
    WifiConnection::ClearInstance();
}

Multiplayer *Multiplayer::GetInstance() {
    return sInstance;
}

void Multiplayer::ClearBuffers(s32 mode) {
    if (mode == 1) {
        MI_CpuClear8(mReceive, sizeof(mReceive));
        MI_CpuClear8(mSend, sizeof(mSend));
    }
    func_020814d0();
}

void Multiplayer::Update() {
    if (LocalWireless::GetInstance()) {
        LocalWireless::GetInstance()->Update();
        CheckLocalError();
        for (u32 i = 0; i < 3; i++) {
            LocalWireless::GetInstance()->Receive(i, GetReceiveBuffer(i));
        }
    } else if (WifiConnection::GetInstance()) {
        WifiConnection::GetInstance()->Update();
        CheckWifiError();
    }
    Network::GetInstance()->UpdateSequence(GetAidBitmap());
}

void Multiplayer::CheckLocalError() {
    if (FadeManager::GetInstance()->IsFaded() || mErrorReported) {
        return;
    }
    if (mMode == MODE_NONE) {
        return;
    }
    if (LocalWireless::GetInstance()->GetError()) {
        CAdvManager::GetInstance()->mScript->Reset();
        CAdvManager::GetInstance()->mScript->Start("/script/event/multi_error.lbn");
        CAdvManager::GetInstance()->mScript->Update();
        StopLocal(0);
        mMode = MODE_NONE;
        Network::GetInstance()->Init(true, false, 0, NULL, NULL);
        mErrorReported = true;
    }
}

void Multiplayer::CheckWifiError() {
    if (mErrorReported) {
        return;
    }
    if (GetInstance()->GetWifi()->mError || GetInstance()->GetWifi()->HasTimedOut()) {
        if (!FadeManager::GetInstance()->IsFaded()) {
            CAdvManager::GetInstance()->mScript->Reset();
            CAdvManager::GetInstance()->mScript->Start("/script/event/multi_error.lbn");
            CAdvManager::GetInstance()->mScript->Update();
            mErrorReported = true;
        }
        if (WifiConnection::GetInstance()->mConnected) {
            DisconnectWifi();
        }
    }
}

void Multiplayer::UpdateLocal() {
    LocalWireless::GetInstance()->Update();
}

void Multiplayer::StepSharing() {
    if (LocalWireless::GetInstance()) {
        LocalWireless::GetInstance()->StepSharing(mSend);
    }
}

void Multiplayer::SendWifi() {
    WifiConnection *wifi = WifiConnection::GetInstance();
    Network *net         = Network::GetInstance();
    if (wifi) {
        net->SetSent(wifi->Send(mSend, net->GetSendSize()));
    }
}

u8 *Multiplayer::GetReceiveBuffer(u32 index) {
    return mReceive[index];
}
u8 *Multiplayer::GetSendBuffer() {
    return mSend;
}

u16 Multiplayer::GetLocalId() {
    u16 id = 0;
    if (LocalWireless::GetInstance()) {
        id = LocalWireless::GetInstance()->mAid;
    } else if (WifiConnection::GetInstance()) {
        id = WifiConnection::GetInstance()->mLocalId;
    }
    return id;
}

u16 Multiplayer::GetAidBitmap() {
    u16 value = 0;
    if (LocalWireless::GetInstance()) {
        value = LocalWireless::GetInstance()->GetAidBitmap();
    } else if (WifiConnection::GetInstance()) {
        value = WifiConnection::GetInstance()->GetAidBitmap();
    }
    return value;
}

bool Multiplayer::IsConnected(u32 aid) {
    bool value = false;
    if (LocalWireless::GetInstance()) {
        value = LocalWireless::GetInstance()->IsConnected(aid);
    } else if (WifiConnection::GetInstance()) {
        value = WifiConnection::GetInstance()->IsConnected(aid);
    }
    return value;
}

int Multiplayer::GetLinkLevel() {
    int value = 0;
    if (LocalWireless::GetInstance()) {
        if (LocalWireless::GetInstance()->IsSharing()) {
            value = LocalWireless::GetInstance()->GetLinkLevel();
        }
    } else if (WifiConnection::GetInstance()) {
        value = WifiConnection::GetInstance()->GetLinkLevel();
    }
    return value;
}

void Multiplayer::SetCounter(u32 index, u16 value) {
    if (index < 3) {
        mCounters[index] = value;
    }
}
u16 Multiplayer::GetCounter(u32 index) {
    u16 value = 0;
    if (index < 3) {
        value = mCounters[index];
    }
    return value;
}
u16 Multiplayer::IncrementCounter() {
    u16 id = GetLocalId();
    mCounters[id]++;
    return mCounters[id];
}

u16 *Multiplayer::GetCounters() {
    return mCounters;
}

void Multiplayer::SetMessage(const char *text) {
    MI_CpuClear8(mMessage, sizeof(mMessage));
    if (text) {
        STD_CopyString(mMessage, text);
    }
}

char *Multiplayer::GetMessage() {
    return mMessage;
}

void Multiplayer::ResetTimers() {
    mDuration   = 3100;
    mStartTime  = 0;
    mDuration2  = 3100;
    mStartTime2 = 0;
}

bool Multiplayer::StartTimer(int timer) {
    bool result   = false;
    u32 *duration = &mDuration;
    OSTick *start = &mStartTime;
    if (timer == 1) {
        duration = &mDuration2;
        start    = &mStartTime2;
    }
    if (*duration == 3100) {
        *duration = 3000;
        *start    = OS_GetTick();
        result    = true;
    }
    return result;
}

void Multiplayer::SetTimer(int timer, u32 duration) {
    u32 *time     = &mDuration;
    OSTick *start = &mStartTime;
    if (timer == 1) {
        time  = &mDuration2;
        start = &mStartTime2;
    }
    *time  = duration;
    *start = OS_GetTick();
}

u16 Multiplayer::GetTimeLeft(int timer) {
    u16 time;
    OSTick *start = &mStartTime;
    if (timer == 1) {
        start = &mStartTime2;
    }
    // Original bug: this ignores the duration that SetTimer stores, so a player who received a time sends on a longer one.
    time           = 3000;
    OSTick elapsed = OS_TicksToMilliSeconds(OS_GetTick() - *start);
    if (elapsed <= time) {
        time = time - elapsed;
    }
    return time;
}

bool Multiplayer::IsTimerActive(int timer) {
    u32 *duration = &mDuration;
    if (timer == 1) {
        duration = &mDuration2;
    }
    return *duration < 3100;
}

bool Multiplayer::CheckTimeout(int timer) {
    bool result   = false;
    u32 *duration = &mDuration;
    OSTick *start = &mStartTime;
    if (timer == 1) {
        duration = &mDuration2;
        start    = &mStartTime2;
    }
    if (IsTimerActive(timer)) {
        if (*duration < OS_TicksToMilliSeconds(OS_GetTick() - *start)) {
            *duration = 3100;
            *start    = 0;
            result    = true;
        }
    }
    return result;
}

void Multiplayer::CreateExchangeToken(const DWCUserData *user, DWCFriendData *token) {
    if (LocalWireless::GetInstance()) {
        LocalWireless::GetInstance()->CreateExchangeToken(user, token);
    } else if (WifiConnection::GetInstance()) {
        WifiConnection::GetInstance()->CreateExchangeToken(user, token);
    }
}

void Multiplayer::CreateFriendToken(const DWCUserData *user, DWCFriendData *token, u64 key) {
    if (LocalWireless::GetInstance()) {
        LocalWireless::GetInstance()->CreateFriendToken(user, token);
    } else if (WifiConnection::GetInstance()) {
        WifiConnection::GetInstance()->CreateFriendToken(user, token, key);
    }
}

bool Multiplayer::IsEqualFriendData(const DWCFriendData *first, const DWCFriendData *second) {
    bool result = false;
    if (LocalWireless::GetInstance()) {
        result = LocalWireless::GetInstance()->IsEqualFriendData(first, second);
    } else if (WifiConnection::GetInstance()) {
        result = WifiConnection::GetInstance()->IsEqualFriendData(first, second);
    }
    return result;
}

bool Multiplayer::IsValidFriendData(const DWCFriendData *data) {
    bool result = false;
    if (LocalWireless::GetInstance()) {
        result = LocalWireless::GetInstance()->IsValidFriendData(data);
    } else if (WifiConnection::GetInstance()) {
        result = WifiConnection::GetInstance()->IsValidFriendData(data);
    }
    return result;
}

int Multiplayer::GetProfileId(const DWCUserData *user, const DWCFriendData *data) {
    int result = 0;
    if (WifiConnection::GetInstance()) {
        result = WifiConnection::GetInstance()->GetProfileId(user, data);
    }
    return result;
}

bool Multiplayer::InitLocal() {
    return LocalWireless::GetInstance()->Init();
}
bool Multiplayer::StartLocal(bool parent, const u16 *info) {
    return LocalWireless::GetInstance()->Start(parent, info);
}
void Multiplayer::StopLocal(int force) {
    LocalWireless::GetInstance()->Stop(force);
}
bool Multiplayer::ConnectLocal(u32 parent, const u8 *ssid) {
    return LocalWireless::GetInstance()->ConnectToParent(parent, ssid);
}

bool Multiplayer::SetLocalEntry(bool enabled) {
    bool result = false;
    LocalWireless::GetInstance()->func_020a43d4(enabled);
    if (GetLocalId() == 0) {
        LocalWireless::GetInstance()->ChangeEntry(enabled);
        result = true;
    }
    return result;
}

void Multiplayer::SetLocalError(int error) {
    LocalWireless::GetInstance()->SetError(error);
}
s32 Multiplayer::GetLocalError() {
    return LocalWireless::GetInstance()->GetError();
}
bool Multiplayer::InitWifi() {
    return WifiConnection::GetInstance()->Init();
}
bool Multiplayer::ConnectWifi(DWCUserData *user, DWCFriendData *friends, int count) {
    return WifiConnection::GetInstance()->Connect(user, friends, count, GetReceiveBuffer(0));
}
bool Multiplayer::StartWifiMatching(int mode) {
    return WifiConnection::GetInstance()->StartMatching(mode);
}
void Multiplayer::DisconnectWifi() {
    WifiConnection::GetInstance()->Disconnect();
}
void Multiplayer::CloseWifi() {
    WifiConnection::GetInstance()->Close();
}

void Multiplayer::AddEvent(u8 source, u8 target, s32 type, s32 flags, s16 amount, u16 direction, u16 distance, s16 condition,
                           s16 duration, s16 hp, s16 sp) {
    u16 index                = mEventSequence % 32;
    mLastEvent               = index;
    mEvents[index].sequence  = mEventSequence;
    mEvents[index].source    = source;
    mEvents[index].target    = target;
    mEvents[index].type      = type;
    mEvents[index].flags     = flags;
    mEvents[index].amount    = amount;
    mEvents[index].direction = direction;
    mEvents[index].distance  = distance;
    mEvents[index].condition = condition;
    mEvents[index].duration  = duration;
    mEvents[index].hp        = hp;
    mEvents[index].sp        = sp;
    if (++mEventSequence == 224) {
        mEventSequence = 0;
    }
}

MultiplayerEvent *Multiplayer::GetLastEvent() {
    MultiplayerEvent *event = NULL;
    if (mEvents[mLastEvent].sequence != 255) {
        event = &mEvents[mLastEvent];
    }
    return event;
}

u8 Multiplayer::GetEventSequence() {
    return mEventSequence;
}

bool Multiplayer::RecordEvent(u32 sender, u16 sequence) {
    if (sender >= 3) {
        sender = 0;
    }
    for (int i = 0; i < 32; ++i) {
        if (mSeenEvents[sender][i] == sequence) {
            return false;
        }
    }
    u16 index                  = mEventIndex % 32;
    mSeenEvents[sender][index] = sequence;
    ++mEventIndex;
    return true;
}

void Multiplayer::ClearEvents() {
    for (u32 i = 0; i < 3; i++) {
        for (int j = 0; j < 32; j++) {
            if (!i) {
                mEvents[j].sequence = 255;
            }
            mSeenEvents[i][j] = 255;
        }
    }
}

void Multiplayer::AddTargetAction(u8 caster, u16 skill, u16 level, u16 tier, u16 target, u16 charge) {
    u8 index                 = mActionSequence % 4;
    mLastAction              = index;
    mActions[index].sequence = mActionSequence;
    mActions[index].type     = 0;
    mActions[index].caster   = caster;
    mActions[index].target   = target;
    mActions[index].skill    = skill;
    mActions[index].level    = level;
    mActions[index].tier     = tier;
    mActions[index].charge   = charge;
    mActions[index].count    = 0;
    mActions[index].radius   = 0;
    mActions[index].positions[0].Set(0, 0, 0);
    mActions[index].positions[1].Set(0, 0, 0);
    mActions[index].positions[2].Set(0, 0, 0);
    if (++mActionSequence == 252) {
        mActionSequence = 0;
    }
}

void Multiplayer::AddPositionAction(u8 caster, u16 skill, u16 level, u16 tier, const cVecFx32 &position, u16 charge) {
    u8 index                     = mActionSequence % 4;
    mLastAction                  = index;
    mActions[index].sequence     = mActionSequence;
    mActions[index].type         = 1;
    mActions[index].caster       = caster;
    mActions[index].target       = 255;
    mActions[index].skill        = skill;
    mActions[index].level        = level;
    mActions[index].tier         = tier;
    mActions[index].charge       = charge;
    mActions[index].count        = 0;
    mActions[index].radius       = 0;
    mActions[index].positions[0] = position;
    mActions[index].positions[1].Set(0, 0, 0);
    mActions[index].positions[2].Set(0, 0, 0);
    if (++mActionSequence == 252) {
        mActionSequence = 0;
    }
}

void Multiplayer::AddPointsAction(u8 caster, u16 skill, u16 level, u16 tier, u8 count, const cVecFx32 *positions) {
    u8 i;
    u8 index                 = mActionSequence % 4;
    mLastAction              = index;
    mActions[index].sequence = mActionSequence;
    mActions[index].type     = 2;
    mActions[index].caster   = caster;
    mActions[index].target   = 255;
    mActions[index].skill    = skill;
    mActions[index].level    = level;
    mActions[index].tier     = tier;
    mActions[index].charge   = 0;
    mActions[index].count    = count;
    mActions[index].radius   = 0;
    mActions[index].positions[0].Set(0, 0, 0);
    mActions[index].positions[1].Set(0, 0, 0);
    mActions[index].positions[2].Set(0, 0, 0);
    for (i = 0; i < count; ++i) {
        mActions[index].positions[i] = positions[i];
    }
    if (++mActionSequence == 252) {
        mActionSequence = 0;
    }
}

void Multiplayer::AddLineAction(u8 caster, u16 skill, u16 level, u16 tier, const cVecFx32 &first, const cVecFx32 &second,
                                const cVecFx32 &third) {
    u8 index                     = mActionSequence % 4;
    mLastAction                  = index;
    mActions[index].sequence     = mActionSequence;
    mActions[index].type         = 3;
    mActions[index].caster       = caster;
    mActions[index].target       = 255;
    mActions[index].skill        = skill;
    mActions[index].level        = level;
    mActions[index].tier         = tier;
    mActions[index].charge       = 0;
    mActions[index].count        = 0;
    mActions[index].radius       = 0;
    mActions[index].positions[0] = first;
    mActions[index].positions[1] = second;
    mActions[index].positions[2] = third;
    if (++mActionSequence == 252) {
        mActionSequence = 0;
    }
}

void Multiplayer::AddCircleAction(u8 caster, u16 skill, u16 level, u16 tier, const cVecFx32 &center, fx32 radius) {
    u8 index                     = mActionSequence % 4;
    mLastAction                  = index;
    mActions[index].sequence     = mActionSequence;
    mActions[index].type         = 4;
    mActions[index].caster       = caster;
    mActions[index].target       = 255;
    mActions[index].skill        = skill;
    mActions[index].level        = level;
    mActions[index].tier         = tier;
    mActions[index].charge       = 0;
    mActions[index].count        = 0;
    mActions[index].radius       = radius;
    mActions[index].positions[0] = center;
    mActions[index].positions[1].Set(0, 0, 0);
    mActions[index].positions[2].Set(0, 0, 0);
    if (++mActionSequence == 252) {
        mActionSequence = 0;
    }
}

MultiplayerAction *Multiplayer::GetLastAction() {
    MultiplayerAction *action = NULL;
    if (mActions[mLastAction].sequence != 255) {
        action = &mActions[mLastAction];
    }
    return action;
}

u8 Multiplayer::GetActionSequence() {
    return mActionSequence;
}

bool Multiplayer::RecordAction(u32 sender, u8 sequence) {
    if (sender >= 3) {
        sender = 0;
    }
    for (int i = 0; i < 4; i++) {
        if (mSeenActions[sender][i] == sequence) {
            return false;
        }
    }
    u8 index                    = mActionIndex % 4;
    mSeenActions[sender][index] = sequence;
    ++mActionIndex;
    for (u8 i = 0; i < 4; ++i) {
        if (mActions[i].sequence == sequence) {
            mActions[i].sequence = 255;
        }
    }
    return true;
}

void Multiplayer::ClearActions() {
    for (u32 i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (!i) {
                mActions[j].sequence = 255;
            }
            mSeenActions[i][j] = 255;
        }
    }
}

void Multiplayer::func_020814d0() {}
