#pragma once

#include "Graphics/cVecFx32.hpp"

class FieldCursor {
public:
    /* 00 */ cVecFx32 mPosition;
    /* 10 */ u8 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 ... */

    static FieldCursor *GetInstance();
    void Reset();
    void SetUnit(u8 slot, s32 sequence, bool start);
    void SetPosition(u8 x, u8 y, s32 sequence);
};
