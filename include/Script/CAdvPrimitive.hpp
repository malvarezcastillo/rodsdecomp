#pragma once

#include "types.h"

class CAdvPrimitive {
public:
    /* 00 (vtable) */
    /* 04 */ s32 mUnk_04;
    /* 08 */

    CAdvPrimitive();
    virtual ~CAdvPrimitive();
    s32 Init();
    void Update();
};
