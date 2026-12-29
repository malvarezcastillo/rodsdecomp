#pragma once

#include "types.h"

class cSoundManager {
public:
    void Init();
    void Shutdown();
    bool PlayBgm(s32 id, bool restart);
    bool StopBgm(s32 fade);
};

extern cSoundManager *data_020ddbd8;
