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

    void Init();
};

struct EffectSpawn {
    /* 00 */ cVecFx32 mPosition;
    /* 10 */ EffectParams mParams;
    /* 2C */
};

class cEffect : public cBase3DObject {
public:
    /* 04 */ u8 mUnk_04[0x35];
    /* 39 */ u8 mUnk_39;
    /* 3A */ u8 mUnk_3A[0x12];
    /* 4C */ u8 mCaster;
    /* 4E */ s16 mSkillId;
    /* 39 */ u8 mAlpha;
    /* 3A */ u8 mUnk_3A[0x16];
    /* 50 */ u8 mFlags;
    /* 54 */ fx32 mLifetime;
    /* 58 */ fx32 mTime;
    /* 5C ... */

    virtual void vfunc_34();
    virtual void vfunc_38();
    virtual void vfunc_3C();
    virtual void vfunc_40();
    virtual void vfunc_44();
    virtual void vfunc_48();
    virtual void vfunc_4C();
    virtual void vfunc_50();
    virtual void vfunc_54(fx32 duration);

    void SetLifetime(fx32 duration);
};

class EffectManager {
public:
    static EffectManager *GetInstance();
    cEffect *GetEffect(u16 id);
    u16 CreateEffect(EffectParams *params, const VecFx32 &position, bool arg);
    u16 func_0205b994(u16 id, EffectParams *params, u8 slot, const cVecFx32 &offset, s32 arg5, s32 arg6, s32 arg7, s32 arg8);
    u16 CreateEffect(EffectParams *params, const VecFx32 &position, bool arg, s32 type, u16 id);
    u16 func_0205bae0(EffectParams *params, u8 slot, const cVecFx32 &offset, bool flag, u8 type, u16 id);
    u16 func_0205bb4c(EffectParams *params, u8 slot, const cVecFx32 &offset, bool flag);
    void RemoveEffect(u16 id);
    void func_0205bc7c(u8 slot, u16 skill);
    void func_0205bcb8();
    void UpdateEffect(s32 id, fx32 step);
    void func_0205bd10(s32 arg);
    void func_0205bbdc();
};
