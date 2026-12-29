#include "Sound/SoundManager.hpp"
#include "Sound/SoundPlayer.hpp"

#pragma thumb on

SoundManager *data_020ddbd8;

struct SoundInfo {
    /* 00 */ int id;
    /* 04 */ int group;
    /* 08 */
};

static const SoundInfo sBgm[] = {{1, 0},   {1, 0},   {2, 1},   {3, 2},   {4, 3},   {5, 4},   {6, 5},   {7, 6},
                                 {8, 7},   {9, 8},   {10, 9},  {11, 10}, {12, 11}, {13, 12}, {14, 13}, {15, 14},
                                 {16, 15}, {17, 16}, {18, 17}, {19, 18}, {20, 19}, {21, 20}, {22, 21}, {23, 22},
                                 {24, 23}, {25, 24}, {26, 25}, {27, 26}, {28, 27}};

#define EFFECT(n) {(n), (n) - 77}
#define TEN_EFFECTS(n)                                                                                                  \
    EFFECT(n), EFFECT(n + 1), EFFECT(n + 2), EFFECT(n + 3), EFFECT(n + 4), EFFECT(n + 5), EFFECT(n + 6), EFFECT(n + 7), \
        EFFECT(n + 8), EFFECT(n + 9)

static const SoundInfo sSounds[] = {
    {100, 28},        {101, 28},        {102, 28},        {103, 28},        {104, 28},        {105, 28},
    {106, 28},        TEN_EFFECTS(107), TEN_EFFECTS(117), TEN_EFFECTS(127), TEN_EFFECTS(137), TEN_EFFECTS(147),
    TEN_EFFECTS(157), TEN_EFFECTS(167), TEN_EFFECTS(177), TEN_EFFECTS(187), TEN_EFFECTS(197), TEN_EFFECTS(207),
    TEN_EFFECTS(217), TEN_EFFECTS(227), TEN_EFFECTS(237), TEN_EFFECTS(247), TEN_EFFECTS(257), TEN_EFFECTS(267),
    TEN_EFFECTS(277), TEN_EFFECTS(287), TEN_EFFECTS(297), TEN_EFFECTS(307), TEN_EFFECTS(317), TEN_EFFECTS(327),
    TEN_EFFECTS(337), TEN_EFFECTS(347), TEN_EFFECTS(357), TEN_EFFECTS(367), TEN_EFFECTS(377), TEN_EFFECTS(387),
    TEN_EFFECTS(397), TEN_EFFECTS(407), TEN_EFFECTS(417), TEN_EFFECTS(427), TEN_EFFECTS(437), TEN_EFFECTS(447),
    TEN_EFFECTS(457), TEN_EFFECTS(467), TEN_EFFECTS(477), TEN_EFFECTS(487), TEN_EFFECTS(497), TEN_EFFECTS(507),
    TEN_EFFECTS(517), TEN_EFFECTS(527), TEN_EFFECTS(537), TEN_EFFECTS(547), TEN_EFFECTS(557), TEN_EFFECTS(567),
    TEN_EFFECTS(577), TEN_EFFECTS(587), TEN_EFFECTS(597), TEN_EFFECTS(607), TEN_EFFECTS(617), TEN_EFFECTS(627),
    TEN_EFFECTS(637), TEN_EFFECTS(647), TEN_EFFECTS(657), EFFECT(667),      EFFECT(668)};

#undef TEN_EFFECTS
#undef EFFECT

static void GetBgmInfo(int id, int *seq, int *group);
static void GetSoundInfo(int id, int *seq, int *group);

bool SoundManager::LoadBgmGroup(s32 group) {
    bool loaded = true;
    if (group != -1) {
        NNS_SndHeapLoadState(SoundPlayer::GetHeap(), mStates[mChannel]);
        if (SoundPlayer::LoadGroup(group) == TRUE) {
            mEffectState = NNS_SndHeapSaveState(SoundPlayer::GetHeap());
        } else {
            loaded = false;
        }
    }
    return loaded;
}

bool SoundManager::LoadEffectGroup(s32 group) {
    bool loaded = true;
    if (!SoundPlayer::LoadGroup(group)) {
        ResetEffects();
        if (SoundPlayer::LoadGroup(group) != TRUE) {
            loaded = false;
        }
    }
    return loaded;
}

void SoundManager::Init() {
    mChannel = 0;
    for (u32 i = 0; i < 2; ++i) {
        mBgmIds[i]  = -1;
        mStates[i]  = -1;
        mStopped[i] = false;
        mVolumes[i] = 127;
    }
    if (SoundPlayer::Init() == TRUE) {
        SetOutputMode(0);
    }
    SoundPlayer::LoadGroup(28);
    mStates[mChannel] = NNS_SndHeapSaveState(SoundPlayer::GetHeap());
    mEffectState      = mStates[mChannel];
    mEnabled          = true;
    ResetEffects();
}

void SoundManager::Shutdown() {
    SoundPlayer::Shutdown();
    mChannel = 0;
    for (u32 i = 0; i < 2; ++i) {
        mBgmIds[i]  = -1;
        mStates[i]  = -1;
        mStopped[i] = false;
        mVolumes[i] = 127;
    }
}

void SoundManager::Update() {
    SoundPlayer::Update();
}

void SoundManager::SetOutputMode(s32 mode) {
    switch (mode) {
        case 0:
            SND_ResetMasterPan();
            break;
        case 1:
            SND_SetMasterPan(64);
            break;
    }
    mOutputMode = mode;
}

bool SoundManager::PlayBgm(s32 id, bool restart) {
    if (id != -1 && (id != mBgmIds[mChannel] || restart == true)) {
        ResetEffects();
        int seq, group;
        GetBgmInfo(id, &seq, &group);
        if (seq == -1) {
            StopBgm(0);
        } else {
            StopBgm(0);
            if (LoadBgmGroup(group) == true) {
                SoundPlayer::PlayBgm(seq, mChannel);
            }
        }
        mBgmIds[mChannel]  = id;
        mStopped[mChannel] = false;
        mVolumes[mChannel] = SoundPlayer::GetBgmVolume(mChannel);
        return true;
    }
    return false;
}

bool SoundManager::StopBgm(s32 fade) {
    if (mBgmIds[mChannel] != -1) {
        SoundPlayer::StopBgm(fade, mChannel);
        mBgmIds[mChannel]  = -1;
        mStopped[mChannel] = true;
        mVolumes[mChannel] = 127;
        return true;
    }
    return false;
}

void SoundManager::SetBgmVolume(s32 volume, s32 frames) {
    if (!frames) {
        SoundPlayer::SetBgmVolume(volume, mChannel, 0);
    } else {
        SoundPlayer::SetBgmVolume(volume, mChannel, frames);
    }
}

s32 SoundManager::GetBgmId(s32 channel) {
    return mBgmIds[channel];
}

BOOL SoundManager::IsBgmPlaying() {
    return SoundPlayer::IsBgmPlaying(mChannel);
}

s32 SoundManager::PlaySound(s32 id, s32 channel) {
    if (!mEnabled) {
        return 0;
    }
    int seq, group;
    GetSoundInfo(id, &seq, &group);
    if (group != 28 && group != -1) {
        LoadEffectGroup(group);
    }
    if (channel == -1) {
        for (int i = 0; i < 14; ++i) {
            if (!SoundPlayer::GetTick(i + 2) && !SoundPlayer::IsPlaying(i + 2)) {
                channel = i;
                break;
            }
        }
        if (channel == -1) {
            return -1;
        }
    }
    SoundPlayer::PlayEffect(seq, channel);
    return channel;
}

bool SoundManager::StopSound(s32 fade, s32 channel) {
    if (channel == -1) {
        for (int i = 0; i < 14; ++i) {
            SoundPlayer::StopEffect(fade, i);
        }
        return true;
    } else {
        SoundPlayer::StopEffect(fade, channel);
    }
    return true;
}

bool SoundManager::SetSoundVolume(s32 volume, s32 channel) {
    if (channel == -1) {
        return true;
    }
    SoundPlayer::SetEffectVolume(volume, channel, 0);
    return true;
}

void SoundManager::ResetEffects() {
    StopSound(0, 0);
    StopSound(0, 1);
    NNS_SndHeapLoadState(SoundPlayer::GetHeap(), mEffectState);
}

void SoundManager::ResetChannel() {
    mChannel = 0;
}

static void GetBgmInfo(int id, int *seq, int *group) {
    *seq   = sBgm[id].id;
    *group = sBgm[id].group;
}

static void GetSoundInfo(int id, int *seq, int *group) {
    *seq   = sSounds[id].id;
    *group = sSounds[id].group;
}
