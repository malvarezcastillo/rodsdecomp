#pragma once

#include "types.h"

class cChrParam {
public:
    /* 00 (vtable) */
    /* 04 */ u8 mUnk_04[0x5C];
    /* 60 */ s16 mFameThresholds[17];
    /* 82 ... */

    cChrParam();
    virtual ~cChrParam();
    static cChrParam *GetInstance();
};
