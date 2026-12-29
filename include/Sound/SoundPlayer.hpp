#pragma once

#include "System/Nitro.hpp"

#include <nnsys/snd.h>

namespace SoundPlayer {
    NNSSndHeapHandle GetHeap();
    BOOL Init();
    void Shutdown();
    void Update();
    BOOL LoadGroup(int group);
    BOOL PlayBgm(int id, int channel);
    BOOL PlayEffect(int id, int channel);
    void StopBgm(int fade, int channel);
    void StopEffect(int fade, int channel);
    void SetBgmVolume(int volume, int channel, int frames);
    void SetEffectVolume(int volume, int channel, int frames);
    int GetBgmVolume(int channel);
    BOOL IsPlaying(int channel);
    BOOL IsBgmPlaying(int channel);
    u32 GetTick(int channel);
} // namespace SoundPlayer
