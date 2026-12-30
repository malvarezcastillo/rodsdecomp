#pragma once

#include "Character/CharacterStats.hpp"
#include "Character/cCharacterManager.hpp"
#include "Effect/EffectManager.hpp"
#include "Graphics/cBase3DObject.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Graphics/cModel.hpp"
#include "Map/Collision.hpp"

struct AttackData;

class cCharacter : public cBase3DObject {
public:
    enum Motion {
        MOTION_WALK         = 0,
        MOTION_STAND        = 1,
        MOTION_BATTLE_STAND = 2,
        MOTION_ATTACK_1     = 3, // each weapon has one of the attack motions or both
        MOTION_ATTACK_2     = 4,
        MOTION_SKILL        = 6,
        MOTION_HIT          = 7,
        MOTION_DEAD         = 8,
        MOTION_NONE         = 0xff
    };

    enum Flag {
        FLAG_HIDDEN                 = 1 << 0,
        FLAG_SHADOW_HIDDEN          = 1 << 1,
        FLAG_IMMOVABLE              = 1 << 2,
        FLAG_NO_CHARACTER_COLLISION = 1 << 3,
        FLAG_NO_WALL_COLLISION      = 1 << 4,
        FLAG_NO_FLOOR               = 1 << 5,
        FLAG_NO_GRAVITY             = 1 << 6,
        FLAG_NOT_SELECTABLE         = 1 << 7,
        FLAG_CUSTOM_SHADOW          = 1 << 9,
        FLAG_OWN_COLOR              = 1 << 10,
        FLAG_BATTLE_STANCE          = 1 << 11,
        FLAG_INPUT_LOCKED           = 1 << 13,
        FLAG_FIX_MOTION             = 1 << 14,
        FLAG_NO_COMMANDS            = 1 << 15,
        FLAG_HIDING                 = 1 << 16,
        FLAG_STOLEN                 = 1 << 17,
        FLAG_CAST_PENDING           = 1 << 18,
        FLAG_KNOCKED_BACK           = 1 << 19
    };

    struct Size {
        /* 00 */ fx32 mRadius;
        /* 04 */ fx32 mHeight;
        /* 08 */
    };

    struct ShadowSize {
        /* 00 */ fx16 x;
        /* 02 */ fx16 z;
        /* 04 */
    };

    struct MotionCommand {
        /* 00 */ u8 mCommand;
        /* 01 */ u8 mArg1;
        /* 02 */ union {
            u16 mValue;
            struct {
                /* 02 */ u8 mArg2;
                /* 03 */ u8 mArg3;
            };
        };
        /* 04 */
    };

    struct MotionEffect {
        /* 00 */ EffectParams mParams;
        /* 1C */ VecFx32 mOffset;
        /* 28 */
    };

    struct AttackSlot {
        /* 00 */ u8 mId;
        /* 01 */ u8 mIndex;
        /* 02 */ u8 mFlags;
        /* 03 */
    };

    struct EffectSlot {
        /* 00 */ u8 mId;
        /* 01 */ u8 mIndex;
        /* 02 */ u8 mAttack;
        /* 03 */ u8 mFlags;
        /* 04 */
    };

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

    struct Interaction {
        /* 00 */ s32 mTag;
        /* 04 */ s32 mType;
        /* 08 */ s32 mItemId;
        /* 0C */ s32 mCount;
        /* 10 */ s32 mFlag;
        /* 14 */
    };

    /* 004 */ CharacterStats mStats;
    /* 164 */ cChrAbility mAbilities;
    /* 180 */ CharacterAppearance mAppearance;
    /* 1A8 */ s32 mJob;
    /* 1AC */ s32 mPerson;
    /* 1B0 */ u8 mId;
    /* 1B1 */ u8 mMotionFlags;
    /* 1B2 */ u16 mDirection;
    /* 1B4 */ cVecFx32 mKnockback;
    /* 1C4 */ cVecFx32 mOffset;
    /* 1D4 */ cVecFx32 mDrawOffset;
    /* 1E4 */ cModel mShadow;
    /* 2EC */ fx32 mGroundHeight;
    /* 2F0 */ cVecFx32 mMovement;
    /* 300 */ fx32 mMoveSpeed;
    /* 304 */ fx32 mSpeed;
    /* 308 */ fx32 mMotionSpeed;
    /* 30C */ fx32 mEventMoveSpeedRate;
    /* 310 */ s32 mAttackTiming;
    /* 314 */ u8 mEffectId;
    /* 315 */ u8 mUnk_315[3];
    /* 318 */ s32 mEffectState;
    /* 31C */ fx32 mEffectScale;
    /* 320 */ s32 mEffectTime;
    /* 324 */ u8 mEffectTimed;
    /* 325 */ u8 mEffect2D;
    /* 326 */ u8 mUnk_326[2];
    /* 328 */ cG2DCellAnim mCellAnim;
    /* 394 */ fx32 mEffectOffsetY;
    /* 398 */ fx32 mEffectOffsetX;
    /* 39C */ s32 mMotionSet;
    /* 3A0 */ s32 mActive;
    /* 3A4 */ s32 mMotion;
    /* 3A8 */ s32 mEventMoveState;
    /* 3AC */ s32 mUnk_3AC;
    /* 3B0 */ s32 mManual;
    /* 3B4 */ s32 mTactics;
    /* 3B8 */ fx32 mFloatHeight;
    /* 3BC */ cVecFx32 mScale;
    /* 3CC */ u8 mTargetAlpha;
    /* 3CD */ u8 mStartAlpha;
    /* 3D0 */ fx32 mAlphaTime;
    /* 3D4 */ fx32 mAlphaDuration;
    /* 3D8 */ cVecFx32 mUnk_3D8;
    /* 3E8 */ s32 mAttackTimer;
    /* 3EC */ s32 mAttackDelay;
    /* 3F0 */ s32 mComboTime;
    /* 3F4 */ u8 mComboCount;
    /* 3F8 */ fx32 mCastTime;
    /* 3FC */ s32 mNpcMotionTime;
    /* 400 */ s32 mSpRegenTime;
    /* 404 */ s32 mHpRegenTime;
    /* 408 */ u8 mRegenMoving;
    /* 40C */ union {
        u32 mFlags;
        struct {
            u32 mHidden : 1;
            u32 mShadowHidden : 1;
            u32 mImmovable : 1;
            u32 mNoCharacterCollision : 1;
            u32 mNoWallCollision : 1;
            u32 mNoFloor : 1;
            u32 mNoGravity : 1;
            u32 mNotSelectable : 1;
            u32 mCommandsPaused : 1;
            u32 mCustomShadow : 1;
            u32 mOwnColor : 1;
            u32 mBattleStance : 1;
            u32 mUnk_12 : 1;
            u32 mInputLocked : 1;
            u32 mFixMotion : 1;
            u32 mNoCommands : 1;
            u32 mHiding : 1;
            u32 mStolen : 1;
            u32 mCastPending : 1;
            u32 mKnockedBack : 1;
        } mBits;
    };
    /* 410 */ cCharacter *mTarget;
    /* 414 */ s32 mOverlapping;
    /* 418 */ s32 mUnk_418;
    /* 41C */ s32 mUnk_41C;
    /* 420 */ const MotionCommand *mCommands;
    /* 424 */ s32 mCommandIndex;
    /* 428 */ fx32 mCommandTime;
    /* 42C */ union {
        u16 mCommandFlags;
        struct {
            u16 mWaited : 1;
        };
    };
    /* 42E */ u16 mRepeatCount;
    /* 430 */ s32 mRepeatStart;
    /* 434 */ fx32 mDeathDelay;
    /* 438 */ s32 mLoadedMotions[6];
    /* 450 */ fx32 mHitCooldown;
    /* 454 */ u8 mUnk_454[4];
    /* 458 */ ShadowSize mShadowSize;
    /* 45C */ union {
        u32 mSkipFlags;
        struct {
            u32 mSkipAction : 1;
            u32 mSkipMotion : 1;
            u32 mSkipTick : 1;
        };
    };
    /* 460 */ union {
        char mScriptFile[32];
        Interaction mInteraction;
    };
    /* 480 */ s32 mSkillId;
    /* 484 */ char mName[48];
    /* 4B4 */ s16 mEventAmount;
    /* 4B8 */ s32 mEventValue;
    /* 4BC */ fx32 mEventDelay;
    /* 4C0 */ u8 mEventSource;
    /* 4C1 */ bool mEventPending;
    /* 4C2 */ u8 mUnk_4C2[2];
    /* 4C4 */ u8 mUnk_4C4[5];
    /* 4C9 */ AttackSlot mAttacks[4];
    /* 4D5 */ EffectSlot mEffects[4];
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
    virtual void vfunc_60(s32 motion);
    virtual void vfunc_64();
    virtual u8 GetStandMotion();
    virtual u8 GetWalkMotion();
    virtual u8 vfunc_70();
    virtual bool Stand();
    virtual bool Walk();
    virtual bool vfunc_7C(s32 motion);
    virtual void SetDirection(u16 angle);
    virtual const ShadowSize *vfunc_84();
    virtual bool vfunc_88(fx32 elapsed);
    virtual void UpdateThink(fx32 elapsed);
    virtual u8 vfunc_90();
    virtual bool vfunc_94();
    virtual bool vfunc_98();
    virtual void Tick(fx32 elapsed);
    virtual void TickPack(fx32 elapsed);
    virtual void Restart();
    virtual bool vfunc_A8(fx32 elapsed);
    virtual void vfunc_AC(s32 motion);
    virtual void vfunc_B0(fx32 elapsed);
    virtual bool RunMotionCommand(const MotionCommand *command);
    virtual void SetColor(GXRgb color);
    virtual GXRgb GetColor();
    virtual void SetAlpha(u8 alpha);
    virtual u8 GetAlpha();
    virtual bool vfunc_C8() {
        return true;
    }
    virtual void UpdateConditions(fx32 elapsed) {}
    virtual void Die(const fx32 &delay, const s32 &motion);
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
    bool IsDead() const {
        if (mStats.mSettings.mBits.mDead) {
            return true;
        }
        return false;
    }
    bool UsesBow() {
        return mAppearance.mWeaponType == 4;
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
    static const Size *GetSize(CharacterAppearance appearance);
    const Size *GetSize();
    Cylinder GetCylinder();
    bool IsStanding();
    bool IsWalking();
    bool func_0204c074();
    bool HasMotionFlag(s32 index);
    void SetMotionFlag(s32 index, bool value);
    bool HasNoGravity();
    bool IsImmovable();
    void SetOverlapping(s32 index, bool value);
    void DrawShadow();
    const AttackData *GetAttackData(u32 index);
    void RemoveAttack(u32 slot);
    void QueueEvent(u8 source, s16 amount, s32 value, fx32 delay);
    void UpdateEvent(fx32 elapsed);
    static void func_0204d338(u32 kind, s32 mask);
    const MotionCommand *GetCommands(s32 motion);
    void CheckAttacks();
    void UpdateEffects();
    const MotionEffect *GetMotionEffect(u8 index);
    void UpdateEffect(const fx32 &elapsed);
    void ClearEffect();
    void AddDamageNumber(s32 amount, s32 type, s32 delay);
    bool Revive(s32 hp, bool stand);
    static u8 Direction4(u16 angle);
    static u8 Direction8(u16 angle);
    bool IsMotionLoaded(s32 motion, s32 part);
    bool PlayMotion(s32 motion, fx32 rate);
};
