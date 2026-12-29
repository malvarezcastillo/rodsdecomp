#pragma once

#include "types.h"

class FadeManager {
public:
    /* 00 */ u8 mUnk_00[0x58];
    /* 58 */ bool mFading;
    /* 5C */

    static FadeManager *GetInstance();
    void FadeOut(bool main, bool sub, bool white, u16 frames);
};
