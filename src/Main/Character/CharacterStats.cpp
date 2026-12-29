#include "Character/CharacterStats.hpp"
#include "Character/cChrParam.hpp"
#include "System/Nitro.hpp"

#include <string.h>

#pragma thumb on

void CharacterStats::ResetModifiers() {
    mUnk_158 = 0;
    mUnk_159 = 0;
    memset(&mBonuses, 0, sizeof(mBonuses));
    MI_CpuFill16(&mRates, 100, sizeof(mRates));
    mUnk_15C = 0;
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
    func_02095980(999);
    func_02095994(999);
    func_020959a8(999);
    func_020959b8(999);
    func_020959cc(999);
    func_020959e0(999);
    func_020959f4(999);
    func_02095a08(999);
    func_02095a1c(100);
    func_02095a2c(100);
    func_02095a3c(200);
    mSettings.mFlags = 0;
    func_02095ee4(0);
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

void CharacterStats::SetBaseLevel(s8 value) {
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
    u8 limit    = cChrParam::GetInstance()->GetMaxJobLevel(job, (s16) mSettings.mUnk_2C);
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

void CharacterStats::SetStatusPoints(u16 value) {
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

void CharacterStats::SetStr(u16 value) {
    mBase.mStr = value;
    if (mBase.mStr > 99) {
        mBase.mStr = 99;
    }
}

void CharacterStats::SetAgi(u16 value) {
    mBase.mAgi = value;
    if (mBase.mAgi > 99) {
        mBase.mAgi = 99;
    }
}

void CharacterStats::SetVit(u16 value) {
    mBase.mVit = value;
    if (mBase.mVit > 99) {
        mBase.mVit = 99;
    }
}

void CharacterStats::SetInt(u16 value) {
    mBase.mInt = value;
    if (mBase.mInt > 99) {
        mBase.mInt = 99;
    }
}

void CharacterStats::SetDex(u16 value) {
    mBase.mDex = value;
    if (mBase.mDex > 99) {
        mBase.mDex = 99;
    }
}

void CharacterStats::SetLuk(u16 value) {
    mBase.mLuk = value;
    if (mBase.mLuk > 99) {
        mBase.mLuk = 99;
    }
}

void CharacterStats::func_02095980(u16 value) {
    mBase.mUnk_2C = value;
    if (mBase.mUnk_2C > 999) {
        mBase.mUnk_2C = 999;
    }
}

void CharacterStats::func_02095994(u16 value) {
    mBase.mUnk_2E = value;
    if (mBase.mUnk_2E > 999) {
        mBase.mUnk_2E = 999;
    }
}

void CharacterStats::func_020959a8(u16 value) {
    mBase.mUnk_30 = value;
    if (mBase.mUnk_30 > 99) {
        mBase.mUnk_30 = 99;
    }
}

void CharacterStats::func_020959b8(u16 value) {
    mBase.mUnk_32 = value;
    if (mBase.mUnk_32 > 999) {
        mBase.mUnk_32 = 999;
    }
}

void CharacterStats::func_020959cc(u16 value) {
    mBase.mUnk_34 = value;
    if (mBase.mUnk_34 > 999) {
        mBase.mUnk_34 = 999;
    }
}

void CharacterStats::func_020959e0(u16 value) {
    mBase.mUnk_36 = value;
    if (mBase.mUnk_36 > 999) {
        mBase.mUnk_36 = 999;
    }
}

void CharacterStats::func_020959f4(u16 value) {
    mBase.mUnk_38 = value;
    if (mBase.mUnk_38 > 999) {
        mBase.mUnk_38 = 999;
    }
}

void CharacterStats::func_02095a08(u16 value) {
    mBase.mUnk_3A = value;
    if (mBase.mUnk_3A > 999) {
        mBase.mUnk_3A = 999;
    }
}

void CharacterStats::func_02095a1c(u16 value) {
    mBase.mUnk_3C = value;
    if (mBase.mUnk_3C > 100) {
        mBase.mUnk_3C = 100;
    }
}

void CharacterStats::func_02095a2c(u16 value) {
    mBase.mUnk_3E = value;
    if (mBase.mUnk_3E > 100) {
        mBase.mUnk_3E = 100;
    }
}

void CharacterStats::func_02095a3c(u16 value) {
    mBase.mUnk_40 = value;
    if (mBase.mUnk_40 > 200) {
        mBase.mUnk_40 = 200;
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

void CharacterStats::func_02095aa8(bool enabled) {
    mSettings.mBits.mUnk_02 = enabled;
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

u16 CharacterStats::func_02095bb0() {
    return ApplyModifier(mBase.mUnk_38, mBonuses.mUnk_1A, mRates.mUnk_1A, 0, 999);
}

u16 CharacterStats::func_02095be0() {
    return ApplyModifier(mBase.mUnk_3A, mBonuses.mUnk_1C, mRates.mUnk_1C, 0, 999);
}

u16 CharacterStats::func_02095c10() {
    return ApplyModifier(mBase.mUnk_3C, mBonuses.mUnk_1E, mRates.mUnk_1E, 0, 100);
}

u16 CharacterStats::func_02095c3c() {
    return ApplyModifier(mBase.mUnk_3E, mBonuses.mUnk_20, mRates.mUnk_20, 0, 100);
}

u16 CharacterStats::func_02095c68() {
    return ApplyModifier(mBase.mUnk_40, mBonuses.mUnk_22, mRates.mUnk_22, 0, 200);
}

u16 CharacterStats::func_02095c98() {
    return ApplyModifier(mBase.mUnk_2E, mBonuses.mUnk_10, mRates.mUnk_10, 0, 999);
}

u16 CharacterStats::func_02095cc8() {
    return ApplyModifier(mBase.mUnk_2C, mBonuses.mUnk_10, mRates.mUnk_10, 0, 999);
}

u16 CharacterStats::func_02095cf8() {
    return ApplyModifier(mBase.mUnk_30, mBonuses.mUnk_12, mRates.mUnk_12, 0, 999);
}

u16 CharacterStats::func_02095d28() {
    return ApplyModifier(mBase.mUnk_34, mBonuses.mUnk_14, mRates.mUnk_14, 0, 999);
}

u16 CharacterStats::func_02095d58() {
    return ApplyModifier(mBase.mUnk_32, mBonuses.mUnk_14, mRates.mUnk_14, 0, 999);
}

u16 CharacterStats::func_02095d88() {
    return ApplyModifier(mBase.mUnk_36, mBonuses.mUnk_18, mRates.mUnk_18, 0, 999);
}

void CharacterStats::func_02095db8(s32 value) {
    mSettings.mUnk_00 = value;
}

void CharacterStats::func_02095dbc(s32 value) {
    mSettings.mUnk_04 = value;
}

void CharacterStats::func_02095dc0(s32 value) {
    mSettings.mUnk_08 = value;
}

void CharacterStats::func_02095dc4(Values4 values) {
    mSettings.mUnk_0C[0] = values.mValues[0];
    mSettings.mUnk_0C[1] = values.mValues[1];
    mSettings.mUnk_0C[2] = values.mValues[2];
    mSettings.mUnk_12    = values.mValues[3];
}

void CharacterStats::func_02095dec(ElementRates values) {
    mSettings.mUnk_14[0] = values.mValues[0];
    mSettings.mUnk_14[1] = values.mValues[1];
    mSettings.mUnk_14[2] = values.mValues[2];
    mSettings.mUnk_14[3] = values.mValues[3];
    mSettings.mUnk_14[4] = values.mValues[4];
    mSettings.mUnk_14[5] = values.mValues[5];
    mSettings.mUnk_14[6] = values.mValues[6];
    mSettings.mUnk_14[7] = values.mValues[7];
    mSettings.mUnk_14[8] = values.mValues[8];
    mSettings.mUnk_14[9] = values.mValues[9];
}

void CharacterStats::func_02095e58(u8 value) {
    mSettings.mUnk_28 = value;
}

void CharacterStats::func_02095e60(s16 trust) {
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

void CharacterStats::SetTrustLevel(s16 level) {
    mSettings.mTrust = cChrParam::GetInstance()->mTrustThresholds[(u16) level];
}

void CharacterStats::func_02095ee4(u16 value) {
    mSettings.mUnk_2C = value;
    if (mSettings.mUnk_2C > 999) {
        mSettings.mUnk_2C = 999;
    }
}

void CharacterStats::Refresh(s32 hp, s32 sp) {
    SetHp(hp);
    SetSp(sp);
    func_02095aa8(false);
    mConditions.func_0208d23c(1);
    mConditions.func_0208d23c(2);
    mConditions.func_0208d23c(3);
    mConditions.func_0208d23c(4);
    mConditions.func_0208d23c(5);
    mConditions.func_0208d23c(6);
    mConditions.func_0208d23c(7);
    mConditions.func_0208d23c(8);
    mConditions.func_0208d23c(9);
    mConditions.func_0208d23c(10);
    mConditions.func_0208d284(1);
    mConditions.func_0208d284(2);
    mConditions.func_0208d284(3);
    mConditions.func_0208d284(4);
    mConditions.func_0208d284(5);
    mConditions.func_0208d284(6);
    mConditions.func_0208d284(7);
    mConditions.func_0208d284(8);
    mConditions.func_0208d284(9);
    mConditions.func_0208d284(10);
}

CharacterStats::CharacterStats() {
    Init();
    ResetModifiers();
    mBaseLevelsGained = 0;
    mJobLevelsGained  = 0;
    mExpGained        = 0;
}

CharacterStats::~CharacterStats() {}
