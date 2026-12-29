#pragma once

#include "Graphics/cBase3DObject.hpp"

struct EffectParams {
    /* 00 */ u8 mType;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u16 mId;
    /* 04 */ u16 mColor;
    /* 06 */ u16 mUnk_06[3];
    /* 0C */ fx32 mUnk_0C;
    /* 10 */ fx32 mUnk_10;
    /* 14 */ fx32 mUnk_14;
    /* 18 */ u8 mAlpha;
    /* 19 */ u8 mUnk_19;
    /* 1A */ u16 mFlags;
    /* 1C */

    EffectParams();
};

struct EffectSpawn {
    /* 00 */ cVecFx32 mPosition;
    /* 10 */ EffectParams mParams;
    /* 2C */
};

class EffectManager {
public:
    static EffectManager *GetInstance();
    cBase3DObject *GetEffect(u16 id);
    u8 CreateEffect(EffectParams *params, const VecFx32 &position, bool arg);
    void RemoveEffect(u16 id);
    void UpdateEffect(s32 id, fx32 step);
    void func_0205bd10(s32 arg);
};
