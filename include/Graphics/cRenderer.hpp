#pragma once

#include "System/Nitro.hpp"
#include "types.h"

class cRenderer {
public:
    /* 000 */ u8 mUnk_00[0x154];
    /* 154 */ fx32 mCameraDistance;
    /* 158 */ u8 mUnk_158[8];
    /* 160 */

    static cRenderer *GetInstance();
    void LookAt(const VecFx32 &target);
    void Draw();
};
