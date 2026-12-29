#pragma once

#include "types.h"

class SoundManager {
public:
    void Init();
    void Shutdown();
    bool PlayBgm(s32 id, bool restart);
    bool StopBgm(s32 fade);
};

extern SoundManager *data_020ddbd8;
