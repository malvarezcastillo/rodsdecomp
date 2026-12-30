#include "Character/CharacterStats.hpp"
#include "Character/cChrParam.hpp"
#include "System/Nitro.hpp"

#include <string.h>

#pragma thumb on

void CharacterStats::ResetModifiers() {
    mStatsRaised  = 0;
    mStatsLowered = 0;
    memset(&mBonuses, 0, sizeof(mBonuses));
    MI_CpuFill16(&mRates, 100, sizeof(mRates));
    mGaugeTime = 0;
}

void CharacterStats::Init() {
    SetBaseLevel(1);
    SetJobLevel(1);
    SetBaseExp(0);
    SetJobExp(0);
    SetStatusPoints(0);
    SetSkillPoints(0);
    SetHp(9999);
    SetMaxHp(9999, false);
    SetSp(9999);
    SetMaxSp(9999);
    SetStr(99);
    SetAgi(99);
    SetVit(99);
    SetInt(99);
    SetDex(99);
    SetLuk(99);
    SetMinAttack(999);
    SetMaxAttack(999);
    SetDefense(999);
    SetMinMagicAttack(999);
    SetMaxMagicAttack(999);
    SetMagicDefense(999);
    SetHit(999);
    SetFlee(999);
    SetPerfectDodge(100);
    SetCritical(100);
    SetAttackSpeed(200);
    mSettings.mFlags = 0;
    SetRebirthCount(0);
}

void CharacterStats::GetBase(UnitStats *out) {
    *out = mBase;
}

void CharacterStats::SetBase(const UnitStats *src) {
    mBase = *src;
}

void CharacterStats::GetSettings(UnitSettings *out) {
    *out = mSettings;
}

void CharacterStats::SetSettings(const UnitSettings *src) {
    mSettings = *src;
}

void CharacterStats::GetBonuses(StatModifiers *out) {
    *out = mBonuses;
}

void CharacterStats::SetBonuses(const StatModifiers *src) {
    mBonuses = *src;
}

void CharacterStats::GetRates(StatModifiers *out) {
    *out = mRates;
}

void CharacterStats::SetRates(const StatModifiers *src) {
    mRates = *src;
}

s32 CharacterStats::GetHp() {
    return mBase.mHp;
}

void CharacterStats::SetHp(s32 value) {
    mBase.mHp = value;
    if (mBase.mHp < 0) {
        mBase.mHp = 0;
    } else if (mBase.mHp > mBase.mMaxHp) {
        mBase.mHp = mBase.mMaxHp;
    }
}

s32 CharacterStats::AddHp(s32 amount) {
    mBase.mHp += amount;
    if (mBase.mHp < 0) {
        mBase.mHp = 0;
    } else if (mBase.mHp > mBase.mMaxHp) {
        mBase.mHp = mBase.mMaxHp;
    }
    return mBase.mHp;
}

s32 CharacterStats::GetMaxHp() {
    return mBase.mMaxHp;
}

void CharacterStats::SetMaxHp(s32 value, bool highLimit) {
    mBase.mMaxHp = value;
    if (highLimit) {
        if (mBase.mMaxHp < 1) {
            mBase.mMaxHp = 1;
        } else if (mBase.mMaxHp > 999999) {
            mBase.mMaxHp = 999999;
        }
    } else {
        if (mBase.mMaxHp < 1) {
            mBase.mMaxHp = 1;
        } else if (mBase.mMaxHp > 9999) {
            mBase.mMaxHp = 9999;
        }
    }
    if (mBase.mHp < 1) {
        mBase.mHp = 1;
    } else if (mBase.mHp > mBase.mMaxHp) {
        mBase.mHp = mBase.mMaxHp;
    }
}

void CharacterStats::SetSp(s32 value) {
    mBase.mSp = value;
    if (mBase.mSp < 0) {
        mBase.mSp = 0;
    } else if (mBase.mSp > mBase.mMaxSp) {
        mBase.mSp = mBase.mMaxSp;
    }
}

s32 CharacterStats::AddSp(s32 amount) {
    mBase.mSp += amount;
    if (mBase.mSp < 0) {
        mBase.mSp = 0;
    } else if (mBase.mSp > mBase.mMaxSp) {
        mBase.mSp = mBase.mMaxSp;
    }
    return mBase.mSp;
}

void CharacterStats::SetMaxSp(s32 value) {
    mBase.mMaxSp = value;
    if (mBase.mMaxSp < 1) {
        mBase.mMaxSp = 1;
    } else if (mBase.mMaxSp > 9999) {
        mBase.mMaxSp = 9999;
    }
    if (mBase.mSp < 1) {
        mBase.mSp = 1;
    } else if (mBase.mSp > mBase.mMaxSp) {
        mBase.mSp = mBase.mMaxSp;
    }
}

u8 CharacterStats::GetBaseLevel() {
    return mBase.mBaseLevel;
}

void CharacterStats::SetBaseLevel(u8 value) {
    mBase.mBaseLevel = value;
    if (mBase.mBaseLevel < 1) {
        mBase.mBaseLevel = 1;
    } else if (mBase.mBaseLevel > 99) {
        mBase.mBaseLevel = 99;
    }
}

u8 CharacterStats::AddBaseLevel(s8 amount) {
    mBase.mBaseLevel += amount;
    if (mBase.mBaseLevel < 1) {
        mBase.mBaseLevel = 1;
    } else if (mBase.mBaseLevel > 99) {
        mBase.mBaseLevel = 99;
    }
    return mBase.mBaseLevel;
}

u8 CharacterStats::GetJobLevel() {
    return mBase.mJobLevel;
}

void CharacterStats::SetJobLevel(s8 value) {
    mBase.mJobLevel = value;
    if (mBase.mJobLevel < 1) {
        mBase.mJobLevel = 1;
    } else if (mBase.mJobLevel > 99) {
        mBase.mJobLevel = 99;
    }
}

u8 CharacterStats::AddJobLevel(s8 amount) {
    mBase.mJobLevel += amount;
    if (mBase.mJobLevel < 1) {
        mBase.mJobLevel = 1;
    } else if (mBase.mJobLevel > 99) {
        mBase.mJobLevel = 99;
    }
    return mBase.mJobLevel;
}

void CharacterStats::SetBaseExp(u32 value) {
    mBase.mBaseExp = value;
    if (mBase.mBaseExp > 99999) {
        mBase.mBaseExp = 99999;
    }
}

// The original reads the level before adding experience, even though it discards the result.
// The job experience routine also reads it once more after the loop.
bool CharacterStats::AddBaseExp(u32 amount) {
    bool gained = false;
    u8 limit    = cChrParam::GetInstance()->GetMaxBaseLevel();
    if (GetBaseLevel() >= limit) {
        mBase.mBaseExp = 0;
    } else {
        u32 required = cChrParam::GetInstance()->GetBaseExp(GetBaseLevel());
        GetBaseLevel();
        mBase.mBaseExp += amount;
        mExpGained += amount;
        while (mBase.mBaseExp >= required && required != 0) {
            gained = true;
            AddBaseLevel(1);
            AddStatusPoints(cChrParam::GetInstance()->GetStatusPoints(GetBaseLevel()));
            mBase.mBaseExp -= required;
            ++mBaseLevelsGained;
            if (GetBaseLevel() >= limit) {
                break;
            }
            required = cChrParam::GetInstance()->GetBaseExp(GetBaseLevel());
        }
        if (GetBaseLevel() >= limit) {
            mBase.mBaseExp = 0;
        }
    }
    return gained;
}

void CharacterStats::SetJobExp(u32 value) {
    mBase.mJobExp = value;
    if (mBase.mJobExp > 99999) {
        mBase.mJobExp = 99999;
    }
}

bool CharacterStats::AddJobExp(s32 job, u32 amount) {
    bool gained = false;
    u8 limit    = cChrParam::GetInstance()->GetMaxJobLevel(job, (s16) mSettings.mRebirthCount);
    if (GetJobLevel() >= limit) {
        mBase.mJobExp = 0;
    } else {
        u32 required = cChrParam::GetInstance()->GetJobExp(job, GetJobLevel());
        GetJobLevel();
        mBase.mJobExp += amount;
        mExpGained += amount;
        while (mBase.mJobExp >= required && required != 0) {
            gained = true;
            AddJobLevel(1);
            AddSkillPoints(1);
            mBase.mJobExp -= required;
            ++mJobLevelsGained;
            if (GetJobLevel() >= limit) {
                break;
            }
            required = cChrParam::GetInstance()->GetJobExp(job, GetJobLevel());
        }
        if (GetJobLevel() >= limit) {
            mBase.mJobExp = 0;
        }
        GetJobLevel();
    }
    return gained;
}

void CharacterStats::SetStatusPoints(s16 value) {
    mBase.mStatusPoints = value;
    if (mBase.mStatusPoints > 9999) {
        mBase.mStatusPoints = 9999;
    }
}

u16 CharacterStats::AddStatusPoints(s16 amount) {
    mBase.mStatusPoints += amount;
    if (mBase.mStatusPoints > 9999) {
        mBase.mStatusPoints = 9999;
    }
    return mBase.mStatusPoints;
}

// The original applies the status point cap even to the byte-sized skill point field.
void CharacterStats::SetSkillPoints(u8 value) {
    mBase.mSkillPoints = value;
    if (mBase.mSkillPoints > 9999) {
        mBase.mSkillPoints = 9999;
    }
}

u8 CharacterStats::AddSkillPoints(s8 amount) {
    mBase.mSkillPoints += amount;
    if (mBase.mSkillPoints > 9999) {
        mBase.mSkillPoints = 9999;
    }
    return mBase.mSkillPoints;
}

void CharacterStats::SetStr(s16 value) {
    mBase.mStr = value;
    if (mBase.mStr > 99) {
        mBase.mStr = 99;
    }
}

void CharacterStats::SetAgi(s16 value) {
    mBase.mAgi = value;
    if (mBase.mAgi > 99) {
        mBase.mAgi = 99;
    }
}

void CharacterStats::SetVit(s16 value) {
    mBase.mVit = value;
    if (mBase.mVit > 99) {
        mBase.mVit = 99;
    }
}

void CharacterStats::SetInt(s16 value) {
    mBase.mInt = value;
    if (mBase.mInt > 99) {
        mBase.mInt = 99;
    }
}

void CharacterStats::SetDex(s16 value) {
    mBase.mDex = value;
    if (mBase.mDex > 99) {
        mBase.mDex = 99;
    }
}

void CharacterStats::SetLuk(s16 value) {
    mBase.mLuk = value;
    if (mBase.mLuk > 99) {
        mBase.mLuk = 99;
    }
}

void CharacterStats::SetMinAttack(s16 value) {
    mBase.mMinAttack = value;
    if (mBase.mMinAttack > 999) {
        mBase.mMinAttack = 999;
    }
}

void CharacterStats::SetMaxAttack(s16 value) {
    mBase.mMaxAttack = value;
    if (mBase.mMaxAttack > 999) {
        mBase.mMaxAttack = 999;
    }
}

void CharacterStats::SetDefense(s16 value) {
    mBase.mDefense = value;
    if (mBase.mDefense > 99) {
        mBase.mDefense = 99;
    }
}

void CharacterStats::SetMinMagicAttack(u16 value) {
    mBase.mMinMagicAttack = value;
    if (mBase.mMinMagicAttack > 999) {
        mBase.mMinMagicAttack = 999;
    }
}

void CharacterStats::SetMaxMagicAttack(u16 value) {
    mBase.mMaxMagicAttack = value;
    if (mBase.mMaxMagicAttack > 999) {
        mBase.mMaxMagicAttack = 999;
    }
}

void CharacterStats::SetMagicDefense(s16 value) {
    mBase.mMagicDefense = value;
    if (mBase.mMagicDefense > 999) {
        mBase.mMagicDefense = 999;
    }
}

void CharacterStats::SetHit(u16 value) {
    mBase.mHit = value;
    if (mBase.mHit > 999) {
        mBase.mHit = 999;
    }
}

void CharacterStats::SetFlee(u16 value) {
    mBase.mFlee = value;
    if (mBase.mFlee > 999) {
        mBase.mFlee = 999;
    }
}

void CharacterStats::SetPerfectDodge(u16 value) {
    mBase.mPerfectDodge = value;
    if (mBase.mPerfectDodge > 100) {
        mBase.mPerfectDodge = 100;
    }
}

void CharacterStats::SetCritical(u16 value) {
    mBase.mCritical = value;
    if (mBase.mCritical > 100) {
        mBase.mCritical = 100;
    }
}

void CharacterStats::SetAttackSpeed(u16 value) {
    mBase.mAttackSpeed = value;
    if (mBase.mAttackSpeed > 200) {
        mBase.mAttackSpeed = 200;
    }
}

u8 CharacterStats::GetHpPercent() {
    if (mBase.mHp == 0) {
        return 0;
    }
    u8 percent = mBase.mHp * 100 / mBase.mMaxHp;
    if (percent == 0) {
        percent = 1;
    }
    return percent;
}

u8 CharacterStats::GetSpPercent() {
    if (mBase.mSp == 0) {
        return 0;
    }
    u8 percent = mBase.mSp * 100 / mBase.mMaxSp;
    if (percent == 0) {
        percent = 1;
    }
    return percent;
}

void CharacterStats::UpdateConditions(fx32 elapsed) {
    mConditions.Update(elapsed);
}

void CharacterStats::SetDead(bool enabled) {
    mSettings.mBits.mDead = enabled;
}

static inline u16 ApplyModifier(s32 base, s32 bonus, s32 rate, s32 minimum, s32 maximum) {
    s32 value = (base + bonus) * rate / 100;
    if (value < minimum) {
        value = minimum;
    } else if (value > maximum) {
        value = maximum;
    }
    return value;
}

u16 CharacterStats::GetAgi() {
    return ApplyModifier(mBase.mAgi, mBonuses.mAgi, mRates.mAgi, 1, 299);
}

u16 CharacterStats::GetVit() {
    return ApplyModifier(mBase.mVit, mBonuses.mVit, mRates.mVit, 1, 299);
}

u16 CharacterStats::GetInt() {
    return ApplyModifier(mBase.mInt, mBonuses.mInt, mRates.mInt, 1, 299);
}

u16 CharacterStats::GetDex() {
    return ApplyModifier(mBase.mDex, mBonuses.mDex, mRates.mDex, 1, 299);
}

u16 CharacterStats::GetLuk() {
    return ApplyModifier(mBase.mLuk, mBonuses.mLuk, mRates.mLuk, 1, 299);
}

u16 CharacterStats::GetHit() {
    return ApplyModifier(mBase.mHit, mBonuses.mHit, mRates.mHit, 0, 999);
}

u16 CharacterStats::GetFlee() {
    return ApplyModifier(mBase.mFlee, mBonuses.mFlee, mRates.mFlee, 0, 999);
}

u16 CharacterStats::GetPerfectDodge() {
    return ApplyModifier(mBase.mPerfectDodge, mBonuses.mPerfectDodge, mRates.mPerfectDodge, 0, 100);
}

u16 CharacterStats::GetCritical() {
    return ApplyModifier(mBase.mCritical, mBonuses.mCritical, mRates.mCritical, 0, 100);
}

u16 CharacterStats::GetAttackSpeed() {
    return ApplyModifier(mBase.mAttackSpeed, mBonuses.mAttackSpeed, mRates.mAttackSpeed, 0, 200);
}

u16 CharacterStats::GetMaxAttack() {
    return ApplyModifier(mBase.mMaxAttack, mBonuses.mAttack, mRates.mAttack, 0, 999);
}

u16 CharacterStats::GetMinAttack() {
    return ApplyModifier(mBase.mMinAttack, mBonuses.mAttack, mRates.mAttack, 0, 999);
}

u16 CharacterStats::GetDefense() {
    return ApplyModifier(mBase.mDefense, mBonuses.mDefense, mRates.mDefense, 0, 999);
}

u16 CharacterStats::GetMaxMagicAttack() {
    return ApplyModifier(mBase.mMaxMagicAttack, mBonuses.mMagicAttack, mRates.mMagicAttack, 0, 999);
}

u16 CharacterStats::GetMinMagicAttack() {
    return ApplyModifier(mBase.mMinMagicAttack, mBonuses.mMagicAttack, mRates.mMagicAttack, 0, 999);
}

u16 CharacterStats::GetMagicDefense() {
    return ApplyModifier(mBase.mMagicDefense, mBonuses.mMagicDefense, mRates.mMagicDefense, 0, 999);
}

void CharacterStats::SetElement(s32 value) {
    mSettings.mElement = (UnitSettings::Element) value;
}

void CharacterStats::SetRace(s32 value) {
    mSettings.mRace = value;
}

void CharacterStats::SetCelestialType(s32 value) {
    mSettings.mCelestialType = value;
}

void CharacterStats::SetPhysicalRates(Values4 values) {
    mSettings.mPhysicalRates[0] = values.mValues[0];
    mSettings.mPhysicalRates[1] = values.mValues[1];
    mSettings.mPhysicalRates[2] = values.mValues[2];
    mSettings.mPhysicalRates[3] = values.mValues[3];
}

void CharacterStats::SetElementRates(ElementRates values) {
    mSettings.mElementRateValues[0] = values.mValues[0];
    mSettings.mElementRateValues[1] = values.mValues[1];
    mSettings.mElementRateValues[2] = values.mValues[2];
    mSettings.mElementRateValues[3] = values.mValues[3];
    mSettings.mElementRateValues[4] = values.mValues[4];
    mSettings.mElementRateValues[5] = values.mValues[5];
    mSettings.mElementRateValues[6] = values.mValues[6];
    mSettings.mElementRateValues[7] = values.mValues[7];
    mSettings.mElementRateValues[8] = values.mValues[8];
    mSettings.mElementRateValues[9] = values.mValues[9];
}

void CharacterStats::SetEnemyFlags(u8 value) {
    mSettings.mEnemyFlags = value;
}

void CharacterStats::UpdateTrust(s16 trust) {
    if (cChrParam::GetInstance()->GetTrustLevel(trust) == 4) {
        return;
    }
    if (trust > cChrParam::GetInstance()->mTrustThresholds[3] - 1) {
        trust = cChrParam::GetInstance()->mTrustThresholds[3] - 1;
    } else if (trust < 0) {
        trust = 0;
    }
    mSettings.mTrust = trust;
}

void CharacterStats::SetTrust(s16 trust) {
    if (trust > cChrParam::GetInstance()->mTrustThresholds[4]) {
        trust = cChrParam::GetInstance()->mTrustThresholds[4];
    } else if (trust < 0) {
        trust = 0;
    }
    mSettings.mTrust = trust;
}

void CharacterStats::SetTrustLevel(s32 level) {
    mSettings.mTrust = cChrParam::GetInstance()->mTrustThresholds[(u16) level];
}

void CharacterStats::SetRebirthCount(u16 value) {
    mSettings.mRebirthCount = value;
    if (mSettings.mRebirthCount > 999) {
        mSettings.mRebirthCount = 999;
    }
}

void CharacterStats::Refresh(s32 hp, s32 sp) {
    SetHp(hp);
    SetSp(sp);
    SetDead(false);
    mConditions.RequestRemoval(cCondition::POISON);
    mConditions.RequestRemoval(cCondition::SILENCE);
    mConditions.RequestRemoval(cCondition::BLIND);
    mConditions.RequestRemoval(cCondition::CURSE);
    mConditions.RequestRemoval(cCondition::CONFUSION);
    mConditions.RequestRemoval(cCondition::UNDEAD);
    mConditions.RequestRemoval(cCondition::PETRIFY);
    mConditions.RequestRemoval(cCondition::FREEZE);
    mConditions.RequestRemoval(cCondition::STUN);
    mConditions.RequestRemoval(cCondition::SLEEP);
    mConditions.Remove(cCondition::POISON);
    mConditions.Remove(cCondition::SILENCE);
    mConditions.Remove(cCondition::BLIND);
    mConditions.Remove(cCondition::CURSE);
    mConditions.Remove(cCondition::CONFUSION);
    mConditions.Remove(cCondition::UNDEAD);
    mConditions.Remove(cCondition::PETRIFY);
    mConditions.Remove(cCondition::FREEZE);
    mConditions.Remove(cCondition::STUN);
    mConditions.Remove(cCondition::SLEEP);
}

CharacterStats::CharacterStats() {
    Init();
    ResetModifiers();
    mBaseLevelsGained = 0;
    mJobLevelsGained  = 0;
    mExpGained        = 0;
}

CharacterStats::~CharacterStats() {}
