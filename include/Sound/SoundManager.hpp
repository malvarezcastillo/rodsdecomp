#pragma once

#include "types.h"

class SoundManager {
public:
    void Init();
    void Shutdown();
    void Update();
    void SetOutputMode(s32 mode);
    bool PlayBgm(s32 id, bool restart);
    bool StopBgm(s32 fade);
    void SetBgmVolume(s32 volume, s32 frames);
    s32 GetBgmId(s32 channel);
    BOOL IsBgmPlaying();
    s32 PlaySound(s32 id, s32 channel = -1);
    bool StopSound(s32 fade, s32 channel);
    bool SetSoundVolume(s32 volume, s32 channel);
    void ResetEffects();
    void ResetChannel();

private:
    bool LoadBgmGroup(s32 group);
    bool LoadEffectGroup(s32 group);

    /* 00 */ s32 mOutputMode;
    /* 04 */ u8 mUnk_04[4];
    /* 08 */ s32 mStates[2];
    /* 10 */ u8 mUnk_10[4];
    /* 14 */ s32 mEffectState;
    /* 18 */ s16 mBgmIds[2];
    /* 1C */ u8 mChannel;
    /* 1D */ u8 mVolumes[2];
    /* 1F */ bool mStopped[2];
    /* 21 */ bool mEnabled;
    /* 24 */
    s32 PlaySound(s32 id, s32 channel = -1);
    bool StopSound(s32 fade, s32 channel);
    bool PlayBgm(s32 id, bool restart);
    bool StopBgm(s32 fade);
    void SetBgmVolume(s32 volume, s32 frames);
    void SetSoundVolume(s32 volume, s32 channel);
};

extern SoundManager *data_020ddbd8;
