#pragma once

#include "Graphics/cBase3DObject.hpp"

struct EffectParams {
    /* 00 */ u8 mType;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u16 mId;
    /* 04 */ u16 mColor;
    /* 06 */ u16 mRotationX;
    /* 08 */ u16 mRotationY;
    /* 0A */ u16 mRotationZ;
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
    /* 04 */ EffectParams mParams;
    /* 20 */ s32 mUnk_20;
    /* 24 */ cVecFx32 mScale;
    /* 34 */ u16 mRotationX;
    /* 36 */ u16 mRotationY;
    /* 38 */ bool mMirror;
    /* 39 */ u8 mAlpha;
    /* 3A */ u8 mSlot;
    /* 3C */ cVecFx32 mOffset;
    /* 4C */ u8 mCaster;
    /* 4D */ u8 mUnk_4D;
    /* 4E */ s16 mSkillId;
    /* 50 */ union {
        u8 mFlags;
        struct {
            u8 mFading : 1;
            u8 mFinished : 1;
            u8 mRemove : 1;
            u8 mPersistent : 1;
        };
    };
    /* 51 */ u8 mId;
    /* 54 */ fx32 mLifetime;
    /* 58 */ fx32 mTime;
    /* 5C */

    cEffect();
    virtual ~cEffect();
    virtual void vfunc_14(const cVecFx32 &position);
    virtual void SetScale(const cVecFx32 &scale);
    virtual cVecFx32 &GetScale();
    virtual cVecFx32 &vfunc_24();
    virtual bool Update(fx32 elapsed);
    virtual void SetAlpha(u8 alpha);
    virtual void Init(EffectParams *params, const VecFx32 &position, u16 rotationX, u16 rotationY, bool mirror, bool upload);
    virtual void Attach(EffectParams *params, u8 slot, const cVecFx32 &offset, u16 rotationX, u16 rotationY, bool mirror,
                        bool upload);
    virtual void Reset();
    virtual bool IsActive();
    virtual void Restart();
    virtual void Stop();
    virtual void TogglePause();
    virtual void vfunc_54(fx32 duration);
    virtual void vfunc_58();

    void ApplyAlpha();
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
