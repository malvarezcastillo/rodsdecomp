#pragma once

#include "Character/CharacterStats.hpp"
#include "Character/cCharacterManager.hpp"
#include "Graphics/cBase3DObject.hpp"
#include "Map/Collision.hpp"

class cCharacter : public cBase3DObject {
public:
    /* 004 */ CharacterStats mStats;
    /* 164 */ cChrAbility mAbilities;
    /* 180 */ CharacterAppearance mAppearance;
    /* 1A8 */ s32 mJob;
    /* 1AC */ s32 mPerson;
    /* 1B0 */ u8 mId;
    /* 1B1 */ u8 mUnk_1B1;
    /* 1B2 */ u16 mDirection;
    /* 1B4 */ u8 mUnk_1B4[4];
    /* 1B8 */ VecFx32 mKnockback;
    /* 1C4 */ u8 mUnk_1C4[4];
    /* 1C8 */ VecFx32 mOffset;
    /* 1D4 */ cVecFx32 mUnk_1D4;
    /* 1E4 */ u8 mUnk_1E4[0x108];
    /* 2EC */ fx32 mGroundHeight;
    /* 2F0 */ u8 mUnk_2F0[0x10];
    /* 300 */ fx32 mUnk_300;
    /* 304 */ u8 mUnk_304[4];
    /* 308 */ fx32 mUnk_308;
    /* 30C */ fx32 mEventMoveSpeedRate;
    /* 310 */ s32 mUnk_310;
    /* 314 */ u8 mEffectId;
    /* 315 */ u8 mUnk_315[0x8F];
    /* 3A4 */ s32 mUnk_3A4;
    /* 3A8 */ s32 mEventMoveState;
    /* 3AC */ s32 mUnk_3AC;
    /* 3B0 */ u8 mUnk_3B0[8];
    /* 3B8 */ fx32 mUnk_3B8;
    /* 3BC */ cVecFx32 mScale;
    /* 3CC */ u8 mTargetAlpha;
    /* 3CD */ u8 mStartAlpha;
    /* 3D0 */ fx32 mAlphaTime;
    /* 3D4 */ fx32 mAlphaDuration;
    /* 3D8 */ u8 mUnk_3D8[0x20];
    /* 3F8 */ fx32 mUnk_3F8;
    /* 3FC */ u8 mUnk_3FC[0x10];
    /* 40C */ union {
        u32 mFlags;
        struct {
            u32 mHidden : 1;
            u32 mShadowHidden : 1;
            u32 mUnk_02 : 3;
            u32 mUnk_05 : 1;
            u32 mUnk_06 : 1;
            u32 mUnk_07 : 7;
            u32 mFixMotion : 1;
            u32 : 1;
            u32 mUnk_16 : 1;
            u32 mStolen : 1;
            u32 mUnk_18 : 1;
        } mBits;
    };
    /* 410 */ u8 mUnk_410[0x40];
    /* 450 */ fx32 mUnk_450;
    /* 454 */ u8 mUnk_454[0xC];
    /* 460 */ char mScriptFile[32];
    /* 480 */ s32 mSkillId;
    /* 484 */ char mName[64];
    /* 4C4 */ u8 mUnk_4C4[0x24];
    /* 4E8 */ u8 mUnk_4E8[10][0x30];
    /* 6C8 */

    virtual s32 vfunc_34();
    virtual s32 vfunc_38();
    virtual s32 vfunc_3C();
    virtual s32 vfunc_40();
    virtual void vfunc_44();
    virtual void vfunc_48();
    virtual void LoadParts(u16 id, s32 arg);
    virtual void UnloadParts(s32 arg);
    virtual void vfunc_54();
    virtual void vfunc_58(s32 value);
    virtual bool vfunc_5C(s32 arg);
    virtual void vfunc_60();
    virtual void vfunc_64();
    virtual u8 vfunc_68();
    virtual u8 vfunc_6C();
    virtual u8 vfunc_70();
    virtual void vfunc_74();
    virtual void vfunc_78();
    virtual void vfunc_7C();
    virtual void SetDirection(u16 angle);
    virtual void vfunc_84();
    virtual void vfunc_88();
    virtual void vfunc_8C();
    virtual void vfunc_90();
    virtual void vfunc_94();
    virtual bool vfunc_98();
    virtual void vfunc_9C();
    virtual void vfunc_A0();
    virtual void vfunc_A4();
    virtual void vfunc_A8();
    virtual void vfunc_AC();
    virtual void vfunc_B0();
    virtual void vfunc_B4();
    virtual void vfunc_B8();
    virtual void vfunc_BC();
    virtual void SetAlpha(u8 alpha);
    virtual u8 GetAlpha();

    CharacterAppearance GetAppearance() {
        return mAppearance;
    }
    void SetAppearance(CharacterAppearance appearance) {
        mAppearance = appearance;
    }

    u8 GetId() {
        return mId;
    }
    bool IsType4() {
        return mAppearance.mUnk_24 == 4;
    }
    void SetFlag(u32 flag) {
        mFlags |= flag;
    }
    void ClearFlag(u32 flag) {
        mFlags &= ~flag;
    }
    Cylinder GetCylinder();
    void func_0204f040(s32 amount, s32 type, s32 arg);
    void func_0204ccd0(s32 hp, bool arg);
    static u16 Direction4(u16 angle);
    static s32 Direction8(u16 angle);
    bool func_0204bee4(s32 motion, s32 arg);
    bool func_0204be30(s32 arg, fx32 rate);
};
