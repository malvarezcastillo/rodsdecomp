#pragma once

#include "types.h"

class SoundManager {
public:
    void Init();
    void Shutdown();
    void Update();
    bool PlaySound(s32 id, s32 channel = -1);
    bool StopSound(s32 fade, s32 channel);
    bool PlayBgm(s32 id, bool restart);
    bool StopBgm(s32 fade);
    s32 PlaySound(s32 id, s32 channel);
};

extern SoundManager *data_020ddbd8;
