#pragma once

#include "types.h"

class cSkillData {
public:
    struct Level {
        /* 00 */ u16 mUnk_00;
        /* 02 */ u16 mUnk_02;
        /* 04 */ u16 mUnk_04;
        /* 06 */ u16 mUnk_06;
        /* 08 */ u16 mUnk_08;
        /* 0A */ u16 mCastTime;
        /* 0C */ u16 mDelay;
        /* 0E */ u16 mDuration;
        /* 10 */ u16 mConditionDuration;
        /* 12 */ u8 mUnk_12;
        /* 13 */ u8 mInputTime;
        /* 14 */ u8 mChargeTiming;
        /* 15 */ u8 mUnk_15;
        /* 16 */ u8 mUnk_16;
        /* 17 */ u8 mSpCost;
        /* 18 */
    };

    /* 00 (vtable) */
    /* 04 */ const char *mName;
    /* 08 */ Level mLevels[8];
    /* C8 */ u8 mTargetType;
    /* C9 */ u8 mExecutionType;
    /* CA */ u8 mUnk_CA;
    /* CB */ u8 mUnk_CB;
    /* CC */ u16 mInitialEffect;
    /* CE */ u16 mTargetEffect;
    /* D0 */ u16 mHitEffect;
    /* D2 */ u16 mSoundId;
    /* D4 */ u16 mUnk_D4;
    /* D6 */ u16 mUnk_D6;
    /* D8 */ u8 mAttackIndex;
    /* D9 */ u8 mUnk_D9;
    /* DA */ u8 mUnk_DA[14];
    /* E8 */ u8 mUnk_E8;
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
    virtual u8 vfunc_14() {
        return mUnk_CA;
    }
    virtual u8 vfunc_18() {
        return mUnk_CB;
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
    virtual u16 vfunc_2C() {
        return mUnk_D4;
    }
    virtual u16 vfunc_30() {
        return mUnk_D6;
    }
    virtual u8 GetAttackIndex() {
        return mAttackIndex;
    }
    virtual u8 vfunc_38() {
        return mUnk_D9;
    }
    virtual u8 vfunc_3C(s32 index) {
        return mUnk_DA[index];
    }
    virtual u8 vfunc_40() {
        return mUnk_E8;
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
    virtual void vfunc_68(u8 value) {
        mUnk_CA = value;
    }
    virtual void vfunc_6C(u8 value) {
        mUnk_CB = value;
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
    virtual void vfunc_80(u16 value) {
        mUnk_D4 = value;
    }
    virtual void vfunc_84(u16 value) {
        mUnk_D6 = value;
    }
    virtual void SetAttackIndex(u8 value) {
        mAttackIndex = value;
    }
    virtual void vfunc_8C(u8 value) {
        mUnk_D9 = value;
    }
    virtual void vfunc_90(u8 value, s32 index) {
        mUnk_DA[index] = value;
    }
    virtual void vfunc_94(u8 value) {
        mUnk_E8 = value;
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
        mLevels[index].mUnk_00            = level.mUnk_00;
        mLevels[index].mUnk_02            = level.mUnk_02;
        mLevels[index].mUnk_04            = level.mUnk_04;
        mLevels[index].mUnk_06            = level.mUnk_06;
        mLevels[index].mUnk_08            = level.mUnk_08;
        mLevels[index].mCastTime          = level.mCastTime;
        mLevels[index].mDelay             = level.mDelay;
        mLevels[index].mDuration          = level.mDuration;
        mLevels[index].mConditionDuration = level.mConditionDuration;
        mLevels[index].mUnk_12            = level.mUnk_12;
        mLevels[index].mInputTime         = level.mInputTime;
        mLevels[index].mChargeTiming      = level.mChargeTiming;
        mLevels[index].mUnk_15            = level.mUnk_15;
        mLevels[index].mUnk_16            = level.mUnk_16;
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
