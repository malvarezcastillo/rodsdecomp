#pragma once

#include "types.h"

class cSkillData {
public:
    enum ExecutionType {
        EXECUTION_HEAL, // also passive skills
        EXECUTION_REVIVE,
        EXECUTION_CURE,
        EXECUTION_SANCTUARY,
        EXECUTION_RESTORE_HP,
        EXECUTION_RESTORE_SP,
        EXECUTION_CONDITION,
        EXECUTION_AREA_CONDITION,
        EXECUTION_ENCHANT_WEAPON,
        EXECUTION_BOLTS,
        EXECUTION_WALL,
        EXECUTION_POSITIONS,
        EXECUTION_LINE,
        EXECUTION_HEAVENS_DRIVE,
        EXECUTION_AREA_MAGIC,
        EXECUTION_MAGIC_SHOT,
        EXECUTION_FIRE_PILLAR,
        EXECUTION_MAGNUS_EXORCISMUS,
        EXECUTION_TARGET, // one hit of magic
        EXECUTION_ATTACK,
        EXECUTION_REPEATED_ATTACK,
        EXECUTION_AREA_ATTACK,
        EXECUTION_SHOT,
        EXECUTION_KNOCK_BACK,
        EXECUTION_CHARGE,
        EXECUTION_BLITZ_BEAT,
        EXECUTION_FALCON_ARROW,
        EXECUTION_DAMAGE_TRAP,
        EXECUTION_CONDITION_TRAP,
        EXECUTION_REMOVE_TRAP,
        EXECUTION_SPRING_TRAP,
        EXECUTION_MONSTER_PROPERTY,
        EXECUTION_STEAL,
        EXECUTION_TELEPORT,
        EXECUTION_REVEAL_HIDDEN,
        EXECUTION_PROTECTION,
        EXECUTION_ELEMENT_RATE
    };

    enum Category {
        CATEGORY_HP,
        CATEGORY_SP,
        CATEGORY_CURE,
        CATEGORY_REVIVE,
        CATEGORY_PHYSICAL_BUFF, // of the physical classes
        CATEGORY_MAGIC_BUFF, // of the magic classes
        CATEGORY_PHYSICAL_DEBUFF,
        CATEGORY_MAGIC_DEBUFF,
        CATEGORY_BARRIER,
        CATEGORY_TRAP,
        CATEGORY_OTHER,
        CATEGORY_PASSIVE,
        CATEGORY_PHYSICAL,
        CATEGORY_PHYSICAL_ULTIMATE,
        CATEGORY_MAGIC,
        CATEGORY_MAGIC_ULTIMATE
    };

    struct Level {
        /* 00 */ u16 mChargedValue;
        /* 02 */ u16 mChargedPower;
        /* 04 */ u16 mPower;
        /* 06 */ u16 mValue;
        /* 08 */ u16 mValue2;
        /* 0A */ u16 mCastTime;
        /* 0C */ u16 mDelay;
        /* 0E */ u16 mDuration;
        /* 10 */ u16 mConditionDuration;
        /* 12 */ u8 mConditionRate;
        /* 13 */ u8 mInputTime;
        /* 14 */ u8 mChargeTiming;
        /* 15 */ u8 mNpcWait;
        /* 16 */ u8 mHitCount;
        /* 17 */ u8 mSpCost;
        /* 18 */
    };

    /* 00 (vtable) */
    /* 04 */ const char *mName;
    /* 08 */ Level mLevels[8];
    /* C8 */ u8 mTargetType;
    /* C9 */ u8 mExecutionType;
    /* CA */ u8 mCategory;
    /* CB */ u8 mElement;
    /* CC */ u16 mInitialEffect;
    /* CE */ u16 mTargetEffect;
    /* D0 */ u16 mHitEffect;
    /* D2 */ u16 mSoundId;
    /* D4 */ u16 mHitSoundId;
    /* D6 */ u16 mRadiusScale;
    /* D8 */ u8 mAttackIndex;
    /* D9 */ u8 mExtraLifetime;
    /* DA */ u8 mWeights[14];
    /* E8 */ u8 mPriority;
    /* EC */ u32 mWeaponMask;
    /* F0 */ u8 mAttackDelay;
    /* F1 */ u8 mAttackInterval;
    /* F2 */ u8 mCondition;
    /* F3 */ u8 mMaxLevel;
    /* F4 */

    cSkillData() {}
    virtual ~cSkillData() {}

    virtual const char *GetName() {
        return mName;
    }
    virtual u8 GetTargetType() {
        return mTargetType;
    }
    virtual u8 GetExecutionType() {
        return mExecutionType;
    }
    virtual u8 GetCategory() {
        return mCategory;
    }
    virtual u8 GetElement() {
        return mElement;
    }
    virtual u16 GetInitialEffect() {
        return mInitialEffect;
    }
    virtual u16 GetTargetEffect() {
        return mTargetEffect;
    }
    virtual u16 GetHitEffect() {
        return mHitEffect;
    }
    virtual u16 GetSoundId() {
        return mSoundId;
    }
    virtual u16 GetHitSoundId() {
        return mHitSoundId;
    }
    virtual u16 GetRadiusScale() {
        return mRadiusScale;
    }
    virtual u8 GetAttackIndex() {
        return mAttackIndex;
    }
    virtual u8 GetExtraLifetime() {
        return mExtraLifetime;
    }
    virtual u8 GetWeight(s32 index) {
        return mWeights[index];
    }
    virtual u8 GetPriority() {
        return mPriority;
    }
    virtual u32 GetWeaponMask() {
        return mWeaponMask;
    }
    virtual u8 GetAttackDelay() {
        return mAttackDelay;
    }
    virtual u8 GetAttackInterval() {
        return mAttackInterval;
    }
    virtual u8 GetCondition() {
        return mCondition;
    }
    virtual u8 GetMaxLevel() {
        return mMaxLevel;
    }
    virtual Level *GetLevel(s32 index) {
        return &mLevels[index];
    }

    virtual void SetName(const char *value) {
        mName = value;
    }
    virtual void SetTargetType(u8 value) {
        mTargetType = value;
    }
    virtual void SetExecutionType(u8 value) {
        mExecutionType = value;
    }
    virtual void SetCategory(u8 value) {
        mCategory = value;
    }
    virtual void SetElement(u8 value) {
        mElement = value;
    }
    virtual void SetInitialEffect(u16 value) {
        mInitialEffect = value;
    }
    virtual void SetTargetEffect(u16 value) {
        mTargetEffect = value;
    }
    virtual void SetHitEffect(u16 value) {
        mHitEffect = value;
    }
    virtual void SetSoundId(u16 value) {
        mSoundId = value;
    }
    virtual void SetHitSoundId(u16 value) {
        mHitSoundId = value;
    }
    virtual void SetRadiusScale(u16 value) {
        mRadiusScale = value;
    }
    virtual void SetAttackIndex(u8 value) {
        mAttackIndex = value;
    }
    virtual void SetExtraLifetime(u8 value) {
        mExtraLifetime = value;
    }
    virtual void SetWeight(u8 value, s32 index) {
        mWeights[index] = value;
    }
    virtual void SetPriority(u8 value) {
        mPriority = value;
    }
    virtual void SetWeaponMask(u32 value) {
        mWeaponMask = value;
    }
    virtual void SetAttackDelay(u8 value) {
        mAttackDelay = value;
    }
    virtual void SetAttackInterval(u8 value) {
        mAttackInterval = value;
    }
    virtual void SetCondition(u8 value) {
        mCondition = value;
    }
    virtual void SetMaxLevel(u8 value) {
        mMaxLevel = value;
    }
    virtual void SetLevel(s32 index, const Level &level) {
        mLevels[index].mChargedValue      = level.mChargedValue;
        mLevels[index].mChargedPower      = level.mChargedPower;
        mLevels[index].mPower             = level.mPower;
        mLevels[index].mValue             = level.mValue;
        mLevels[index].mValue2            = level.mValue2;
        mLevels[index].mCastTime          = level.mCastTime;
        mLevels[index].mDelay             = level.mDelay;
        mLevels[index].mDuration          = level.mDuration;
        mLevels[index].mConditionDuration = level.mConditionDuration;
        mLevels[index].mConditionRate     = level.mConditionRate;
        mLevels[index].mInputTime         = level.mInputTime;
        mLevels[index].mChargeTiming      = level.mChargeTiming;
        mLevels[index].mNpcWait           = level.mNpcWait;
        mLevels[index].mHitCount          = level.mHitCount;
        mLevels[index].mSpCost            = level.mSpCost;
    }

    virtual const char *UnresolveName(const char *names) {
        const char *name = mName;
        mName -= (u32) names;
        return name;
    }

    virtual void ResolveName(const char *names) {
        mName += (u32) names;
    }
};
