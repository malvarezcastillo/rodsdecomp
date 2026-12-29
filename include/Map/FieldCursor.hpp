#pragma once

#include "Graphics/cG2DCellAnim.hpp"
#include "Graphics/cVecFx32.hpp"
#include "Menu/MenuOam.hpp"

class FieldCursor {
public:
    /* 00 */ cVecFx32 mPosition;
    /* 10 */ u8 mUnit;
    /* 14 */ s32 mSequence;
    /* 18 */ u16 mUnk_18;
    /* 1A */ u8 mUnk_1A;
    /* 1C */ cG2DCellAnim mAnimation;
    /* 88 */ bool mUnk_88;
    /* 89 */ u8 mUnk_89[3];
    /* 8C */ u8 mUnk_8C;
    /* 8D */ bool mTouchActive;
    /* 8E */ u8 mTouchX;
    /* 8F */ u8 mTouchY;
    /* 90 */ u8 mX;
    /* 91 */ u8 mY;
    /* 94 */

    FieldCursor();
    static FieldCursor *GetInstance();
    void Init();
    void InitAnimation(MenuCells *cells, MenuAnimations *animations);
    void SetPosition(const cVecFx32 &position, s32 sequence, bool start);
    void SetUnit(u8 slot, s32 sequence, bool start);
    void SetPosition(u8 x, u8 y, s32 sequence);
    void Reset();
    void SetTouch(u8 x, u8 y);
    void GetTouch(u8 *x, u8 *y);
    void ClearTouch();
};
