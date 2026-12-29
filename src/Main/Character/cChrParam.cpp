#include "Character/cChrParam.hpp"
#include "Character/cCharacter.hpp"
#include "Item/Inventory.hpp"
#include "Item/cItemDatabase.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include <string.h>

#pragma thumb on

static cChrParam *sInstance;

cChrParam::cChrParam() {
    mBaseExp          = NULL;
    mNoviceExp        = NULL;
    mFirstJobExp      = NULL;
    mSecondJobExp     = NULL;
    mStatusPoints     = NULL;
    mJobs             = NULL;
    mStats            = NULL;
    mAppearances      = NULL;
    mAbilities        = NULL;
    mUnk_34           = NULL;
    mGrowthIndices    = NULL;
    mExtraAppearances = NULL;
    for (int i = 0; i < 6; i++) {
        mTrustChanges[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        mTrustThresholds[i] = 0;
        mUnk_56[i]          = 0;
    }
    for (int i = 0; i < 6; i++) {
        mJobLevelCaps[i] = 0;
    }
    for (int i = 0; i < 21; i++) {
        mUnk_140[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        mFameThresholds[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        mFameThresholds[i + 5] = 0;
    }
    for (int i = 0; i < 8; i++) {
        mFameThresholds[i + 9] = 0;
    }
    mUnitCount       = 0;
    mAppearanceCount = 0;
    mHpDrainInterval = 0;
    mHpDrainPercent  = 0;
    mHpDrainLimit    = 0;
    mUnk_E4          = 0;
    mUnk_E8          = 0;
    mUnk_EC          = 0;
    mUnk_F0          = 0;
    mUnk_F4          = 0;
    mUnk_F8          = 0;
    mUnk_FC          = 0;
    mUnk_100         = 0;
    mUnk_104         = 0;
}

cChrParam::~cChrParam() {
    Free();
}

cChrParam *cChrParam::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) cChrParam();
    }
    return sInstance;
}

static inline u32 RoundUp4(u32 n) {
    return (n + 3) & ~3;
}

void cChrParam::Load() {
    mBuffer.func_02040528("/script/dbs/param.ldb");
    u8 *ptr            = mBuffer.mData;
    mBaseExpCount      = ptr[0];
    mNoviceExpCount    = ptr[1];
    mFirstJobExpCount  = ptr[2];
    mSecondJobExpCount = ptr[3];
    ptr += 4;
    mBaseExp = (u32 *) ptr;
    ptr += mBaseExpCount * sizeof(u32);
    mStatusPoints = ptr;
    ptr += RoundUp4(mBaseExpCount);
    mNoviceExp = (u32 *) ptr;
    ptr += mNoviceExpCount * sizeof(u32);
    mFirstJobExp = (u32 *) ptr;
    ptr += mFirstJobExpCount * sizeof(u32);
    mSecondJobExp = (u32 *) ptr;
    ptr += mSecondJobExpCount * sizeof(u32);
    memcpy(&mUnitCount, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mAppearanceCount, ptr, sizeof(u32));
    ptr += sizeof(u32);
    mStats = (UnitStats *) ptr;
    ptr += mUnitCount * sizeof(UnitStats);
    mAppearances = (CharacterAppearance *) ptr;
    ptr += mUnitCount * sizeof(CharacterAppearance);
    mAbilities = (AbilityData *) ptr;
    ptr += mUnitCount * sizeof(AbilityData);
    mUnk_34 = ptr;
    ptr += RoundUp4(mUnitCount);
    mGrowthIndices = (s32 *) ptr;
    ptr += mUnitCount * sizeof(s32);
    for (u32 i = 0; i < mUnitCount; i++) {
        mAbilities[i].mSkillIds = ptr;
        ptr += RoundUp4(mAbilities[i].mCount);
        mAbilities[i].mLevels = ptr;
        ptr += RoundUp4(mAbilities[i].mCount);
        mAbilities[i].mUses = ptr;
        ptr += RoundUp4(mAbilities[i].mCount);
    }
    mExtraAppearances = (CharacterAppearance *) ptr;
    ptr += mAppearanceCount * sizeof(CharacterAppearance);
    mJobs = (Job *) ptr;
    ptr += 17 * sizeof(Job);
    memcpy(mTrustThresholds, ptr, sizeof(mTrustThresholds));
    ptr += sizeof(mTrustThresholds);
    memcpy(mUnk_56, ptr, sizeof(mUnk_56));
    ptr += sizeof(mUnk_56);
    memcpy(mTrustChanges, ptr, sizeof(mTrustChanges));
    ptr += sizeof(mTrustChanges);
    memcpy(mJobLevelCaps, ptr, sizeof(mJobLevelCaps) + sizeof(mUnk_140));
    ptr += sizeof(mJobLevelCaps) + sizeof(mUnk_140);
    memcpy(mFameThresholds, ptr, 5 * sizeof(s16));
    ptr += 5 * sizeof(s16);
    memcpy(mFameThresholds + 5, ptr, 4 * sizeof(s16));
    ptr += 4 * sizeof(s16);
    memcpy(mFameThresholds + 9, ptr, 8 * sizeof(s16));
    ptr += 8 * sizeof(s16);
    memcpy(mConditionRates, ptr, sizeof(mConditionRates));
    ptr += sizeof(mConditionRates);
    memcpy(&mHpDrainInterval, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mHpDrainPercent, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mHpDrainLimit, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mUnk_E4, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mUnk_E8, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mUnk_EC, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mUnk_F0, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mUnk_F4, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mUnk_F8, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mUnk_FC, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mUnk_100, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mUnk_104, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mTiming, ptr, sizeof(mTiming));
}

void cChrParam::Free() {
    if (mBaseExp) {
        delete[] mBaseExp;
        mBaseExp = NULL;
    }
    if (mStatusPoints) {
        delete[] mStatusPoints;
        mStatusPoints = NULL;
    }
    if (mNoviceExp) {
        delete[] mNoviceExp;
        mNoviceExp = NULL;
    }
    if (mFirstJobExp) {
        delete[] mFirstJobExp;
        mFirstJobExp = NULL;
    }
    if (mSecondJobExp) {
        delete[] mSecondJobExp;
        mSecondJobExp = NULL;
    }
    if (mStats) {
        delete[] mStats;
        mStats = NULL;
    }
    if (mAppearances) {
        delete[] mAppearances;
        mAppearances = NULL;
    }
    if (mAbilities) {
        delete[] mAbilities;
        mAbilities = NULL;
    }
    mUnitCount = 0;
    for (int i = 0; i < 6; i++) {
        mTrustChanges[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        mTrustThresholds[i] = 0;
        mUnk_56[i]          = 0;
    }
    for (int i = 0; i < 6; i++) {
        mJobLevelCaps[i] = 0;
    }
    for (int i = 0; i < 21; i++) {
        mUnk_140[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        mFameThresholds[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        mFameThresholds[i + 5] = 0;
    }
    for (int i = 0; i < 8; i++) {
        mFameThresholds[i + 9] = 0;
    }
}

s16 cChrParam::func_0205c310(s32 index, ElementRates values) {
    s16 rates[10] = {values.mValues[0], values.mValues[2], values.mValues[4], values.mValues[1], values.mValues[3],
                     values.mValues[5], values.mValues[6], values.mValues[7], values.mValues[8], values.mValues[9]};
    return rates[index];
}

s16 cChrParam::func_0205c364(s32 index, CharacterStats::Values4 values) {
    switch (index) {
        case 0:
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            return values.mValues[1];
        case 1:
            return values.mValues[0];
        case 3:
        case 4:
            return values.mValues[2];
    }
    return 0;
}

static inline s16 ClampStat(s16 value) {
    if (value < 1) {
        value = 1;
    } else if (value > 299) {
        value = 299;
    }
    return value;
}

void cChrParam::CalcAttack(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, bool ranged) {
    s16 str = ClampStat(stats->mStr + mods->mUnk_04);
    s16 dex = ClampStat(stats->mDex + mods->mDex);
    s16 luk = ClampStat(stats->mLuk + mods->mLuk);
    if (rates) {
        str = str * rates->mUnk_04 / 100u;
        dex = dex * rates->mDex / 100u;
        luk = luk * rates->mLuk / 100u;
    }
    u16 attack;
    if (!ranged) {
        int base = str / 10;
        attack   = str + (luk / 5 + (dex / 5 + base * base));
    } else {
        int base = dex / 10;
        attack   = dex + (luk / 5 + (str / 5 + base * base));
    }
    stats->mUnk_2C = attack;
    stats->mUnk_2E = attack;
}

void cChrParam::CalcMagicAttack(UnitStats *stats, StatModifiers *mods, StatModifiers *rates) {
    s16 intelligence = ClampStat(stats->mInt + mods->mInt);
    s16 luk          = ClampStat(stats->mLuk + mods->mLuk);
    if (rates) {
        intelligence = intelligence * rates->mInt / 100;
        luk          = luk * rates->mLuk / 100;
    }
    int high       = intelligence / 4;
    stats->mUnk_34 = luk + intelligence + high * high;
    int low        = intelligence / 7;
    stats->mUnk_32 = luk + intelligence + low * low;
}

void cChrParam::CalcHit(UnitStats *stats, StatModifiers *mods, StatModifiers *rates) {
    s16 dex = stats->mDex + mods->mDex;
    if (dex < 1) {
        dex = 1;
    } else if (dex > 299) {
        dex = 299;
    }
    int level = (u8) stats->mBaseLevel;
    if (rates) {
        dex = dex * rates->mDex / 100;
    }
    stats->mUnk_38 = dex + level;
}

void cChrParam::CalcFlee(UnitStats *stats, StatModifiers *mods, StatModifiers *rates) {
    s16 agi = stats->mAgi + mods->mAgi;
    if (agi < 1) {
        agi = 1;
    } else if (agi > 299) {
        agi = 299;
    }
    int level = (u8) stats->mBaseLevel;
    if (rates) {
        agi = agi * rates->mAgi / 100;
    }
    stats->mUnk_3A = agi + level;
}

void cChrParam::CalcPerfectDodge(UnitStats *stats, StatModifiers *mods, StatModifiers *rates) {
    s16 luk = ClampStat(stats->mLuk + mods->mLuk);
    if (rates) {
        luk = luk * rates->mLuk / 100;
    }
    stats->mUnk_3C = luk / 10 + 1;
}

void cChrParam::CalcCritical(UnitStats *stats, StatModifiers *mods, StatModifiers *rates) {
    s16 luk = ClampStat(stats->mLuk + mods->mLuk);
    if (rates) {
        luk = luk * rates->mLuk / 100;
    }
    stats->mUnk_3E = (FX_MulInline(FX32_CONST(luk), FX32_CONST(0.3)) + FX32_ONE) >> FX32_SHIFT;
}

void cChrParam::CalcAttackSpeed(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, s32 job, s32 left, s32 right) {
    int leftIndex  = 0;
    int rightIndex = 0;
    if (right >= ITEM_KNIFE && right <= ITEM_BOOK) {
        rightIndex = right - ITEM_CARD;
    }
    if (left >= ITEM_KNIFE && left <= ITEM_BOOK) {
        leftIndex = left - ITEM_CARD;
    }
    s16 agi = ClampStat(stats->mAgi + mods->mAgi);
    s16 dex = ClampStat(stats->mDex + mods->mDex);
    if (rates) {
        agi = agi * rates->mAgi / 100;
        dex = dex * rates->mDex / 100;
    }
    fx32 agility   = FX32_CONST(agi);
    fx32 dexterity = FX32_CONST(dex);
    if (!leftIndex || (!rightIndex && leftIndex)) {
        fx32 rate      = FX_Div(FX32_CONST(250) - agility - FX_Div(dexterity, FX32_CONST(4)), FX32_CONST(250));
        fx32 delay     = leftIndex == 0 ? FX_MulInline(rate, FX32_CONST(200) - mJobs[job].mAttackSpeed[rightIndex])
                                        : FX_MulInline(rate, FX32_CONST(200) - mJobs[job].mAttackSpeed[leftIndex]);
        stats->mUnk_40 = (FX32_CONST(200) - delay) >> FX32_SHIFT;
    } else {
        fx32 rate      = FX_Div(FX32_CONST(250) - agility - FX_Div(dexterity, FX32_CONST(4)), FX32_CONST(250));
        fx32 speed     = FX32_CONST(200) - FX_MulInline(rate, FX32_CONST(200) - mJobs[job].mAttackSpeed[rightIndex]);
        u16 a          = speed >> FX32_SHIFT;
        rate           = FX_Div(FX32_CONST(250) - agility - FX_Div(dexterity, FX32_CONST(4)), FX32_CONST(250));
        speed          = FX32_CONST(200) - FX_MulInline(rate, FX32_CONST(200) - mJobs[job].mAttackSpeed[leftIndex]);
        u16 b          = speed >> FX32_SHIFT;
        fx32 delay     = FX_Div((FX32_CONST(200) - FX32_CONST(a)) + (FX32_CONST(200) - FX32_CONST(b)), FX32_CONST(2));
        stats->mUnk_40 = (FX32_CONST(200) - FX_MulInline(delay, FX32_CONST(1.4))) >> FX32_SHIFT;
    }
}

void cChrParam::CalcMaxHp(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, s32 job, bool refill) {
    fx32 vit;
    fx32 level  = stats->mBaseLevel << FX32_SHIFT;
    int value   = stats->mVit + mods->mVit;
    fx32 growth = 0;
    fx32 i      = FX32_CONST(2);
    if (value < 1) {
        value = 1;
    } else if (value > 299) {
        value = 299;
    }
    if (rates) {
        value = value * rates->mVit / 100;
    }
    vit = FX32_CONST(value);
    for (; i <= level; i += FX32_ONE) {
        growth += FX_MulInline(i, mJobs[job].mHpGrowth) & ~FX32_DEC_MASK;
    }
    fx32 hp = FX_MulInline(level, mJobs[job].mHpPerLevel);
    hp      = FX_MulInline(growth + (hp + FX32_CONST(35)), FX_Div(vit, FX32_CONST(100)) + FX32_ONE);
    hp += vit;
    hp >>= FX32_SHIFT;
    stats->mMaxHp = hp + mods->mUnk_00;
    if (rates) {
        stats->mMaxHp = stats->mMaxHp * rates->mUnk_00 / 100;
    }
    if (stats->mMaxHp < 0) {
        stats->mMaxHp = 0;
    } else if (stats->mMaxHp > 9999) {
        stats->mMaxHp = 9999;
    }
    if (refill || stats->mHp > stats->mMaxHp) {
        stats->mHp = stats->mMaxHp;
    }
}

void cChrParam::CalcMaxSp(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, s32 job, bool refill) {
    fx32 level = stats->mBaseLevel << FX32_SHIFT;
    int value  = stats->mInt + mods->mInt;
    if (value < 1) {
        value = 1;
    } else if (value > 299) {
        value = 299;
    }
    if (rates) {
        value = value * rates->mInt / 100;
    }
    fx32 intelligence = FX32_CONST(value);
    fx32 sp           = FX_MulInline(level, mJobs[job].mSpPerLevel);
    sp                = FX_MulInline(sp + FX32_CONST(10), FX_Div(intelligence, FX32_CONST(100)) + FX32_ONE);
    sp += intelligence;
    sp >>= FX32_SHIFT;
    stats->mMaxSp = sp + mods->mUnk_02;
    if (rates) {
        stats->mMaxSp = stats->mMaxSp * rates->mUnk_02 / 100;
    }
    if (stats->mMaxSp < 0) {
        stats->mMaxSp = 0;
    } else if (stats->mMaxSp > 9999) {
        stats->mMaxSp = 9999;
    }
    if (refill || stats->mSp > stats->mMaxSp) {
        stats->mSp = stats->mMaxSp;
    }
}

void cChrParam::func_0205cbd4(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, s32 slot, bool ranged,
                              bool refill) {
    cCharacter *character = data_020ddb08->GetCharacter(slot);
    u32 id                = character->GetAppearance().mUnk_00;
    ItemType left, right;
    Inventory::GetInstance()->GetEquippedItem(id, SLOT_LEFT_HAND, &left, NULL);
    Inventory::GetInstance()->GetEquippedItem(id, SLOT_RIGHT_HAND, &right, NULL);
    CalcAttack(stats, mods, rates, ranged);
    CalcMagicAttack(stats, mods, rates);
    CalcHit(stats, mods, rates);
    CalcFlee(stats, mods, rates);
    CalcPerfectDodge(stats, mods, rates);
    CalcCritical(stats, mods, rates);
    CalcAttackSpeed(stats, mods, rates, character->mJob, left, right);
    CalcMaxHp(stats, mods, rates, character->mJob, refill);
    CalcMaxSp(stats, mods, rates, character->mJob, refill);
}

void cChrParam::func_0205ccdc(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, s32 job, s32 left, s32 right,
                              bool ranged, bool refill) {
    CalcAttack(stats, mods, rates, ranged);
    CalcMagicAttack(stats, mods, rates);
    CalcHit(stats, mods, rates);
    CalcFlee(stats, mods, rates);
    CalcPerfectDodge(stats, mods, rates);
    CalcCritical(stats, mods, rates);
    CalcAttackSpeed(stats, mods, rates, job, left, right);
    CalcMaxHp(stats, mods, rates, job, refill);
    CalcMaxSp(stats, mods, rates, job, refill);
}

void cChrParam::func_0205cd78(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, s32 arg4) {
    CalcMagicAttack(stats, mods, rates);
    CalcHit(stats, mods, rates);
    CalcFlee(stats, mods, rates);
    CalcPerfectDodge(stats, mods, rates);
    CalcCritical(stats, mods, rates);
}

void cChrParam::func_0205cdb8(StatModifiers *mods, s32 slot, EquipmentSet *equipment, bool useParty, bool skipConditions,
                              bool includeEquipment) {
    cCharacter *character  = data_020ddb08->GetCharacter(slot);
    u32 id                 = character->GetAppearance().mUnk_00;
    int job                = character->mJob;
    cChrAbility *abilities = &character->mAbilities;
    CharacterStats *stats  = &character->mStats;
    memset(mods, 0, sizeof(*mods));
    if (id <= 18) {
        func_0205cffc(mods, job, stats->GetJobLevel());
        func_0205d19c(character->mJob, mods, abilities);
        if (includeEquipment) {
            func_0205d328(mods, id, equipment);
        }
    } else if (id == 21) {
        func_0205cffc(mods, job, stats->GetJobLevel());
    }
    if (skipConditions) {
        return;
    }
    cCondition *conditions = &stats->mConditions;
    if (conditions->IsActive(16)) {
        mods->mUnk_04 += conditions->GetValue(16);
    }
    if (conditions->IsActive(18)) {
        u8 value = conditions->GetValue(18);
        mods->mAgi += value;
        mods->mDex += value;
    }
    if (conditions->IsActive(19)) {
        mods->mAgi += conditions->GetValue(19);
    }
    if (conditions->IsActive(21)) {
        u8 value = conditions->GetValue(21);
        mods->mUnk_04 += value;
        mods->mInt += value;
        mods->mDex += value;
    }
    if (conditions->IsActive(20)) {
        mods->mUnk_10 += conditions->GetValue(20);
    }
    if (conditions->IsActive(23)) {
        mods->mUnk_04 += conditions->GetValue(23);
    }
    if (conditions->IsActive(26)) {
        mods->mLuk += conditions->GetValue(26);
    }
    if (conditions->IsActive(39)) {
        mods->mUnk_1C += conditions->GetValue(39);
    }
    if (conditions->IsActive(41)) {
        mods->mUnk_04 += conditions->GetValue(41);
    }
    if (conditions->IsActive(43)) {
        u8 value = conditions->GetValue(43);
        mods->mUnk_12 += value;
        mods->mUnk_18 += value;
    }
    if (conditions->IsActive(44)) {
        mods->mUnk_14 += conditions->GetValue(44);
    }
    if (stats->mConditions.IsActive(51)) {
        mods->mUnk_10 += conditions->GetValue(51);
    }
    if (stats->mConditions.IsActive(52)) {
        mods->mUnk_14 += conditions->GetValue(52);
    }
    if (useParty && stats->mConditions.IsActive(4)) {
        UnitStats base;
        stats->GetBase(&base);
        mods->mLuk = -base.mLuk;
    }
}

extern u8 gFirstJobGrowth[][50][6];
extern u8 gSecondJobGrowth[][99][6];

static inline u8 GetGrowth(s32 job, u32 level, u32 stat) {
    // Fake match: indexing with level - 1 uses a subtraction instead of the six-byte bias in the table addresses.
    if (job == 0) {
        return 0;
    }
    if (job < 8) {
        return (gFirstJobGrowth[job - 1] + level)[-1][stat];
    }
    return (gSecondJobGrowth[job - 8] + level)[-1][stat];
}

void cChrParam::func_0205cffc(StatModifiers *mods, s32 job, s32 jobLevel) {
    mods->mUnk_04 = GetGrowth(job, jobLevel, 0);
    mods->mAgi    = GetGrowth(job, jobLevel, 1);
    mods->mVit    = GetGrowth(job, jobLevel, 2);
    mods->mInt    = GetGrowth(job, jobLevel, 3);
    mods->mDex    = GetGrowth(job, jobLevel, 4);
    mods->mLuk    = GetGrowth(job, jobLevel, 5);
}

void cChrParam::func_0205d19c(s32 job, StatModifiers *mods, cChrAbility *abilities) {
    u32 level = abilities->GetSkillLevel(42);
    if (level != 0xff) {
        mods->mDex += cSkillDatabase::GetInstance()->GetSkill(42)->GetLevel(level - 1)->mUnk_06;
    }
    level = abilities->GetSkillLevel(43);
    if (level != 0xff) {
        mods->mUnk_1A += cSkillDatabase::GetInstance()->GetSkill(43)->GetLevel(level - 1)->mUnk_06;
    }
    level = abilities->GetSkillLevel(47);
    if (level != 0xff) {
        mods->mUnk_10 += cSkillDatabase::GetInstance()->GetSkill(47)->GetLevel(level - 1)->mUnk_06;
    }
    level = abilities->GetSkillLevel(91);
    if (level != 0xff) {
        if (job == 5) {
            mods->mUnk_1C += cSkillDatabase::GetInstance()->GetSkill(91)->GetLevel(level - 1)->mUnk_06;
        } else {
            mods->mUnk_1C += cSkillDatabase::GetInstance()->GetSkill(91)->GetLevel(level - 1)->mUnk_08;
        }
    }
    level = abilities->GetSkillLevel(115);
    if (level != 0xff) {
        mods->mUnk_04 += cSkillDatabase::GetInstance()->GetSkill(115)->GetLevel(level - 1)->mUnk_06;
    }
    level = abilities->GetSkillLevel(118);
    if (level != 0xff) {
        --level;
        mods->mUnk_1A += cSkillDatabase::GetInstance()->GetSkill(118)->GetLevel(level)->mUnk_06;
        mods->mDex += cSkillDatabase::GetInstance()->GetSkill(118)->GetLevel(level)->mUnk_08;
    }
    level = abilities->GetSkillLevel(155);
    if (level != 0xff) {
        mods->mUnk_20 += cSkillDatabase::GetInstance()->GetSkill(155)->GetLevel(level - 1)->mUnk_06;
    }
}

void cChrParam::func_0205d328(StatModifiers *mods, s32 unit, EquipmentSet *equipment) {
    s8 refineBonus[4][4] = {{0, 10, 25, 50}, {0, 15, 30, 62}, {0, 20, 38, 80}, {0, 25, 43, 99}};
    u8 jobLevel;
    bool dual;
    int refine;
    int grade;
    Inventory *inventory   = Inventory::GetInstance();
    cItemDatabase *items   = cItemDatabase::GetInstance();
    cSkillDatabase *skills = cSkillDatabase::GetInstance();
    cCharacter *character;
    int i;
    BOOL found;
    cCharacterManager *characters = data_020ddb08;
    u8 rightRate                  = 50;
    u8 leftRate                   = 30;
    found                         = FALSE;
    for (i = 0; i < 3; ++i) {
        character = characters->GetCharacter(i);
        if (character && unit == character->GetAppearance().mUnk_00) {
            found = TRUE;
            break;
        }
    }
    if (found) {
        cChrAbility *abilities = &character->mAbilities;
        u32 level              = abilities->GetSkillLevel(97);
        if (level != 0xff) {
            rightRate = skills->GetSkill(97)->GetLevel(level - 1)->mUnk_06;
        }
        level = abilities->GetSkillLevel(98);
        if (level != 0xff) {
            leftRate = skills->GetSkill(98)->GetLevel(level - 1)->mUnk_06;
        }
        jobLevel = character->mStats.GetJobLevel();
    } else {
        cUnit *data        = GetGameData()->GetUnit(unit);
        Ability *abilities = data->mAbilities;
        for (int i = 0; i < data->mAbilityCount; ++i) {
            if (abilities[i].mSkillId == 97) {
                rightRate = skills->GetSkill(97)->GetLevel(abilities[i].mLevel - 1)->mUnk_06;
            }
            if (abilities[i].mSkillId == 98) {
                leftRate = skills->GetSkill(98)->GetLevel(abilities[i].mLevel - 1)->mUnk_06;
            }
        }
        jobLevel = data->mStats.mJobLevel;
    }

    ItemType type;
    int id;
    dual = false;
    if (equipment) {
        if (equipment->mItems[0].mType >= ITEM_KNIFE && equipment->mItems[0].mType <= ITEM_BOOK &&
            equipment->mItems[1].mType >= ITEM_KNIFE && equipment->mItems[1].mType <= ITEM_BOOK) {
            dual = true;
        }
    } else {
        ItemType left, right;
        inventory->GetEquippedItem(unit, SLOT_LEFT_HAND, &left, NULL);
        inventory->GetEquippedItem(unit, SLOT_RIGHT_HAND, &right, NULL);
        if (left >= ITEM_KNIFE && left <= ITEM_BOOK && right >= ITEM_KNIFE && right <= ITEM_BOOK) {
            dual = true;
        }
    }
    for (u32 i = 0; i < 8; ++i) {
        type   = ITEM_TYPE_COUNT;
        id     = 0;
        refine = 0;
        if (equipment) {
            if (equipment->mItems[i].mType) {
                type   = (ItemType) equipment->mItems[i].mType;
                id     = equipment->mItems[i].mId;
                refine = equipment->mItems[i].mRefine;
            }
        } else {
            inventory->GetEquippedItem(unit, (EquipSlot) i, &type, &id);
            refine = inventory->GetEquippedRefine(unit, i);
        }
        if (type >= ITEM_KNIFE && type <= ITEM_ARROW) {
            cWeaponItem *weapon = static_cast<cWeaponItem *>(items->GetItem(type, id));
            int attack          = weapon->GetAttack();
            grade               = weapon->vfunc_54();
            if (dual) {
                if (i == SLOT_RIGHT_HAND) {
                    attack = attack * rightRate / 100;
                } else if (i == SLOT_LEFT_HAND) {
                    attack = attack * leftRate / 100;
                }
            }
            mods->mUnk_10 += attack;
            if (grade) {
                mods->mUnk_10 += refineBonus[grade - 1][refine];
            }
        } else if (type >= ITEM_SHIELD && type <= ITEM_ACCESSORY) {
            cProtectorItem *armor = static_cast<cProtectorItem *>(items->GetItem(type, id));
            mods->mUnk_12 += armor->mDefense;
            mods->mUnk_12 += refine;
            mods->mUnk_18 += armor->mUnk_12;
        }
        if (type >= ITEM_KNIFE && type <= ITEM_ACCESSORY) {
            mods->mUnk_04 += items->GetItem(type, id)->vfunc_30();
            mods->mInt += items->GetItem(type, id)->vfunc_3C();
            mods->mVit += items->GetItem(type, id)->vfunc_38();
            mods->mAgi += items->GetItem(type, id)->vfunc_34();
            mods->mDex += items->GetItem(type, id)->vfunc_40();
            mods->mLuk += items->GetItem(type, id)->vfunc_44();
        }
    }
    bool preview = false;
    if (equipment) {
        preview = true;
    }
    mods->mUnk_04 += inventory->GetEquipmentBonus(unit, 70, preview);
    mods->mInt += inventory->GetEquipmentBonus(unit, 73, preview);
    mods->mVit += inventory->GetEquipmentBonus(unit, 72, preview);
    mods->mAgi += inventory->GetEquipmentBonus(unit, 71, preview);
    mods->mDex += inventory->GetEquipmentBonus(unit, 74, preview);
    mods->mLuk += inventory->GetEquipmentBonus(unit, 75, preview);
    mods->mUnk_00 += inventory->GetEquipmentBonus(unit, 76, preview);
    mods->mUnk_02 += inventory->GetEquipmentBonus(unit, 78, preview);
    mods->mUnk_10 += inventory->GetEquipmentBonus(unit, 80, preview);
    mods->mUnk_14 += inventory->GetEquipmentBonus(unit, 81, preview);
    mods->mUnk_12 += inventory->GetEquipmentBonus(unit, 83, preview);
    mods->mUnk_18 += inventory->GetEquipmentBonus(unit, 85, preview);
    mods->mUnk_1A += inventory->GetEquipmentBonus(unit, 86, preview);
    mods->mUnk_20 += inventory->GetEquipmentBonus(unit, 87, preview);
    mods->mUnk_1C += inventory->GetEquipmentBonus(unit, 89, preview);
    mods->mUnk_1E += inventory->GetEquipmentBonus(unit, 91, preview);
    mods->mUnk_22 += inventory->GetEquipmentBonus(unit, 92, preview);
    if (inventory->GetEquipmentBonus(unit, 127, preview) > 0) {
        mods->mUnk_00 += 3 * jobLevel;
        mods->mUnk_02 += 2 * jobLevel;
    }
}

void cChrParam::func_0205d954(StatModifiers *rates, u32 id, EquipmentSet *equipment) {
    if (!rates) {
        return;
    }
    bool preview = false;
    if (equipment) {
        preview = true;
    }
    rates->mUnk_00 += Inventory::GetInstance()->GetEquipmentBonus(id, 77, preview);
    rates->mUnk_02 += Inventory::GetInstance()->GetEquipmentBonus(id, 79, preview);
    rates->mUnk_14 += Inventory::GetInstance()->GetEquipmentBonus(id, 82, preview);
    rates->mUnk_12 += Inventory::GetInstance()->GetEquipmentBonus(id, 84, preview);
    rates->mUnk_20 += Inventory::GetInstance()->GetEquipmentBonus(id, 88, preview);
    rates->mUnk_1C += Inventory::GetInstance()->GetEquipmentBonus(id, 90, preview);
    rates->mUnk_22 += Inventory::GetInstance()->GetEquipmentBonus(id, 93, preview);
    u8 type = equipment ? equipment->mItems[0].mType : Inventory::GetInstance()->GetEquippedData(id, 0)->mType;
    if (type == ITEM_KATAR) {
        rates->mUnk_20 *= 2;
    }
}

void cChrParam::func_0205da28(StatModifiers *rates, s32 slot, EquipmentSet *equipment, bool useParty) {
    u32 id = data_020ddb08->GetCharacter(slot)->GetAppearance().mUnk_00;
    MI_CpuFill16(rates, 100, sizeof(*rates));
    if (id <= 18) {
        if (useParty) {
            cCharacterManager *characters = data_020ddb08;
            for (int i = 0; i < 3; i++) {
                cCharacter *character = characters->GetCharacter(i);
                if (character && id == character->GetAppearance().mUnk_00) {
                    character->mStats.mConditions.RefreshStats();
                    character->mStats.GetRates(rates);
                    return;
                }
            }
        } else {
            func_0205d954(rates, id, equipment);
        }
    }
}

void cChrParam::func_0205dae0(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, StatModifiers *out) {
    if (!stats || !mods || !rates || !out) {
        return;
    }
    memset(out, 0, sizeof(*out));
    out->mUnk_00 = (stats->mMaxHp + mods->mUnk_00) * (rates->mUnk_00 - 100) / 100;
    out->mUnk_02 = (stats->mMaxSp + mods->mUnk_02) * (rates->mUnk_02 - 100) / 100;
    out->mUnk_04 = (stats->mStr + mods->mUnk_04) * (rates->mUnk_04 - 100) / 100;
    out->mAgi    = (stats->mAgi + mods->mAgi) * (rates->mAgi - 100) / 100;
    out->mVit    = (stats->mVit + mods->mVit) * (rates->mVit - 100) / 100;
    out->mInt    = (stats->mInt + mods->mInt) * (rates->mInt - 100) / 100;
    out->mDex    = (stats->mDex + mods->mDex) * (rates->mDex - 100) / 100;
    out->mLuk    = (stats->mLuk + mods->mLuk) * (rates->mLuk - 100) / 100;
    out->mUnk_10 = (stats->mUnk_2C + mods->mUnk_10) * (rates->mUnk_10 - 100) / 100;
    out->mUnk_12 = (stats->mUnk_30 + mods->mUnk_12) * (rates->mUnk_12 - 100) / 100;
    out->mUnk_14 = (stats->mUnk_32 + mods->mUnk_14) * (rates->mUnk_14 - 100) / 100;
    out->mUnk_16 = (stats->mUnk_34 + mods->mUnk_16) * (rates->mUnk_16 - 100) / 100;
    out->mUnk_18 = (stats->mUnk_36 + mods->mUnk_18) * (rates->mUnk_18 - 100) / 100;
    out->mUnk_1A = (stats->mUnk_38 + mods->mUnk_1A) * (rates->mUnk_1A - 100) / 100;
    out->mUnk_1C = (stats->mUnk_3A + mods->mUnk_1C) * (rates->mUnk_1C - 100) / 100;
    out->mUnk_1E = (stats->mUnk_3C + mods->mUnk_1E) * (rates->mUnk_1E - 100) / 100;
    out->mUnk_20 = (stats->mUnk_3E + mods->mUnk_20) * (rates->mUnk_20 - 100) / 100;
    out->mUnk_22 = (stats->mUnk_40 + mods->mUnk_22) * (rates->mUnk_22 - 100) / 100;
}

void cChrParam::func_0205dc98(UnitStats *stats, UnitStats *base, UnitStats *out, s32 slot) {
    CharacterStats *character = &data_020ddb08->GetCharacter(slot)->mStats;
    UnitStats modified        = {};
    StatModifiers mods, rates;
    character->GetBonuses(&mods);
    character->GetRates(&rates);
    modified.mStr    = stats->mStr * rates.mUnk_04 / 100;
    modified.mInt    = stats->mInt * rates.mInt / 100;
    modified.mVit    = stats->mVit * rates.mVit / 100;
    modified.mAgi    = stats->mAgi * rates.mAgi / 100;
    modified.mDex    = stats->mDex * rates.mDex / 100;
    modified.mLuk    = stats->mLuk * rates.mLuk / 100;
    modified.mMaxHp  = stats->mMaxHp * rates.mUnk_00 / 100;
    modified.mMaxSp  = stats->mMaxSp * rates.mUnk_02 / 100;
    modified.mUnk_2C = mods.mUnk_10 * rates.mUnk_10 / 100;
    modified.mUnk_30 = mods.mUnk_12 * rates.mUnk_12 / 100;
    modified.mUnk_32 = stats->mUnk_32 * rates.mUnk_14 / 100;
    modified.mUnk_36 = stats->mUnk_36 * rates.mUnk_18 / 100;
    modified.mUnk_38 = stats->mUnk_38 * rates.mUnk_1A / 100;
    modified.mUnk_3A = stats->mUnk_3A * rates.mUnk_1C / 100;
    modified.mUnk_3E = stats->mUnk_3E * rates.mUnk_20 / 100;
    modified.mUnk_40 = stats->mUnk_40 * rates.mUnk_22 / 100;
    bool up          = false;
    bool down        = false;
    if (character->mConditions.IsActive(51) || character->mConditions.IsActive(52) || character->mConditions.IsActive(16) ||
        character->mConditions.IsActive(18) || character->mConditions.IsActive(19) || character->mConditions.IsActive(21) ||
        character->mConditions.IsActive(23) || character->mConditions.IsActive(26) || character->mConditions.IsActive(39) ||
        character->mConditions.IsActive(41) || character->mConditions.IsActive(43) || character->mConditions.IsActive(44)) {
        up = true;
    }
    {
        int diff = modified.mUnk_2C - mods.mUnk_10;
        if (diff > 0) {
            up = true;
        } else if (diff < 0) {
            down = true;
        }
    }
    {
        int diff = modified.mUnk_30 - mods.mUnk_12;
        if (diff > 0) {
            up = true;
        } else if (diff < 0) {
            down = true;
        }
    }
    {
        int diff = modified.mUnk_32 - base->mUnk_32;
        if (diff > 0) {
            up = true;
        } else if (diff < 0) {
            down = true;
        }
    }
    {
        int diff = modified.mUnk_36 - base->mUnk_36;
        if (diff > 0) {
            up = true;
        } else if (diff < 0) {
            down = true;
        }
    }
    {
        int diff = modified.mUnk_38 - base->mUnk_38;
        if (diff > 0) {
            up = true;
        } else if (diff < 0) {
            down = true;
        }
    }
    {
        int diff = modified.mUnk_3A - base->mUnk_3A;
        if (diff > 0) {
            up = true;
        } else if (diff < 0) {
            down = true;
        }
    }
    {
        int diff = modified.mUnk_3E - base->mUnk_3E;
        if (diff > 0) {
            up = true;
        } else if (diff < 0) {
            down = true;
        }
    }
    {
        int diff = modified.mUnk_40 - base->mUnk_40;
        if (diff > 0) {
            up = true;
        } else if (diff < 0) {
            down = true;
        }
    }
    character->mUnk_158 = up;
    character->mUnk_159 = down;
    if (out) {
        *out = modified;
    }
}

s32 cChrParam::GetTrustLevel(u16 trust) {
    if (trust <= mTrustThresholds[0]) {
        return 0;
    }
    if (trust <= mTrustThresholds[1]) {
        return 1;
    }
    if (trust <= mTrustThresholds[2]) {
        return 2;
    }
    if (trust <= mTrustThresholds[3]) {
        return 3;
    }
    return 4;
}
