#pragma once

#include "Character/CharacterStats.hpp"
#include "Character/cCharacterManager.hpp"
#include "Graphics/cBase3DObject.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Graphics/cModel.hpp"
#include "Map/Collision.hpp"

class cCharacter : public cBase3DObject {
public:
    struct DamageNumber {
        /* 00 */ cVecFx32 mStart;
        /* 10 */ cVecFx32 mPosition;
        /* 20 */ s32 mType;
        /* 24 */ bool mActive;
        /* 26 */ s16 mAmount;
        /* 28 */ fx32 mTime;
        /* 2C */ u8 mEffectId;
        /* 30 */
    };

    /* 004 */ CharacterStats mStats;
    /* 164 */ cChrAbility mAbilities;
    /* 180 */ CharacterAppearance mAppearance;
    /* 1A8 */ s32 mJob;
    /* 1AC */ s32 mPerson;
    /* 1B0 */ u8 mId;
    /* 1B1 */ u8 mUnk_1B1;
    /* 1B2 */ u16 mDirection;
    /* 1B4 */ cVecFx32 mKnockback;
    /* 1C4 */ cVecFx32 mOffset;
    /* 1D4 */ cVecFx32 mUnk_1D4;
    /* 1E4 */ cModel mShadow;
    /* 2EC */ fx32 mGroundHeight;
    /* 2F0 */ cVecFx32 mUnk_2F0;
    /* 300 */ fx32 mUnk_300;
    /* 304 */ fx32 mUnk_304;
    /* 308 */ fx32 mUnk_308;
    /* 30C */ fx32 mEventMoveSpeedRate;
    /* 310 */ s32 mUnk_310;
    /* 314 */ u8 mEffectId;
    /* 315 */ u8 mUnk_315[0xB];
    /* 320 */ s32 mUnk_320;
    /* 324 */ u8 mUnk_324;
    /* 325 */ u8 mUnk_325;
    /* 326 */ u8 mUnk_326[2];
    /* 328 */ cG2DCellAnim mCellAnim;
    /* 394 */ u8 mUnk_394[8];
    /* 39C */ s32 mUnk_39C;
    /* 3A0 */ s32 mUnk_3A0;
    /* 3A4 */ s32 mUnk_3A4;
    /* 3A8 */ s32 mEventMoveState;
    /* 3AC */ s32 mUnk_3AC;
    /* 3B0 */ s32 mUnk_3B0;
    /* 3B4 */ s32 mUnk_3B4;
    /* 3B8 */ fx32 mUnk_3B8;
    /* 3BC */ cVecFx32 mScale;
    /* 3CC */ u8 mTargetAlpha;
    /* 3CD */ u8 mStartAlpha;
    /* 3D0 */ fx32 mAlphaTime;
    /* 3D4 */ fx32 mAlphaDuration;
    /* 3D8 */ cVecFx32 mUnk_3D8;
    /* 3E8 */ s32 mUnk_3E8;
    /* 3EC */ s32 mUnk_3EC;
    /* 3F0 */ s32 mUnk_3F0;
    /* 3F4 */ u8 mUnk_3F4;
    /* 3F8 */ fx32 mUnk_3F8;
    /* 3FC */ s32 mUnk_3FC;
    /* 400 */ s32 mUnk_400;
    /* 404 */ s32 mUnk_404;
    /* 408 */ u8 mUnk_408;
    /* 40C */ union {
        u32 mFlags;
        struct {
            u32 mHidden : 1;
            u32 mShadowHidden : 1;
            u32 mUnk_02 : 3;
            u32 mUnk_05 : 1;
            u32 mUnk_06 : 1;
            u32 mUnk_07 : 4;
            u32 mUnk_11 : 1;
            u32 mUnk_12 : 2;
            u32 mFixMotion : 1;
            u32 : 1;
            u32 mUnk_16 : 1;
            u32 mStolen : 1;
            u32 mUnk_18 : 1;
        } mBits;
    };
    /* 410 */ cCharacter *mTarget;
    /* 414 */ s32 mUnk_414;
    /* 418 */ s32 mUnk_418;
    /* 41C */ s32 mUnk_41C;
    /* 420 */ s32 mUnk_420;
    /* 424 */ s32 mUnk_424;
    /* 428 */ s32 mUnk_428;
    /* 42C */ u16 mUnk_42C;
    /* 42E */ u8 mUnk_42E[6];
    /* 434 */ fx32 mUnk_434;
    /* 438 */ s32 mUnk_438[6];
    /* 450 */ fx32 mUnk_450;
    /* 454 */ u8 mUnk_454[4];
    /* 458 */ u16 mUnk_458;
    /* 45A */ u16 mUnk_45A;
    /* 45C */ s32 mUnk_45C;
    /* 460 */ union {
        char mScriptFile[32];
        struct {
            /* 460 */ s32 mTag;
            /* 464 */ s32 mType;
            /* 468 */ s32 mItemId;
            /* 46C */ s32 mCount;
            /* 470 */ s32 mFlag;
        } mInteraction;
    };
    /* 480 */ s32 mSkillId;
    /* 484 */ char mName[64];
    /* 4C4 */ u8 mUnk_4C4[5];
    /* 4C9 */ u8 mUnk_4C9[4][3];
    /* 4D5 */ u8 mUnk_4D5[4][4];
    /* 4E5 */ u8 mUnk_4E5[3];
    /* 4E8 */ DamageNumber mDamageNumbers[10];
    /* 6C8 */

    cCharacter(u8 slot, CharacterAppearance appearance);
    virtual ~cCharacter();
    virtual void SetScale(const cVecFx32 &scale);
    virtual bool Update(fx32 elapsed);
    virtual s32 vfunc_34();
    virtual s32 vfunc_38();
    virtual s32 vfunc_3C();
    virtual s32 vfunc_40();
    virtual void vfunc_44(s32 arg);
    virtual void vfunc_48();
    virtual void LoadParts(u16 id, s32 arg);
    virtual void UnloadParts(s32 arg);
    virtual void UploadTextures(s32 beginLoad);
    virtual void vfunc_58(s32 value);
    virtual bool vfunc_5C(s32 arg);
    virtual void vfunc_60();
    virtual void vfunc_64();
    virtual u8 vfunc_68();
    virtual u8 vfunc_6C();
    virtual u8 vfunc_70();
    virtual bool vfunc_74();
    virtual bool vfunc_78();
    virtual bool vfunc_7C(s32 motion);
    virtual void SetDirection(u16 angle);
    virtual void vfunc_84();
    virtual void vfunc_88();
    virtual void vfunc_8C();
    virtual u8 vfunc_90();
    virtual bool vfunc_94();
    virtual bool vfunc_98();
    virtual void Tick(fx32 elapsed);
    virtual void TickPack(fx32 elapsed);
    virtual void Restart();
    virtual bool vfunc_A8(fx32 elapsed);
    virtual void vfunc_AC();
    virtual void vfunc_B0();
    virtual void vfunc_B4();
    virtual void SetColor(GXRgb color);
    virtual GXRgb GetColor();
    virtual void SetAlpha(u8 alpha);
    virtual u8 GetAlpha();
    virtual bool vfunc_C8();
    virtual void vfunc_CC(fx32 elapsed);
    virtual void vfunc_D0(fx32 elapsed);
    virtual void SetSpeed(fx32 speed);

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
    void SetTreasure(s32 type, s32 id, s32 count, s32 flag) {
        mInteraction.mTag    = 0xFCFC00;
        mInteraction.mType   = type;
        mInteraction.mItemId = id;
        mInteraction.mCount  = count;
        mInteraction.mFlag   = flag;
    }
    void SetGimmick(s32 type) {
        mInteraction.mTag  = 0xFDFD00;
        mInteraction.mType = type;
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
