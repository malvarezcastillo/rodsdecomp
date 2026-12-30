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
    mPersons          = NULL;
    mGrowthIndices    = NULL;
    mExtraAppearances = NULL;
    for (int i = 0; i < 6; i++) {
        mTrustChanges[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        mTrustThresholds[i] = 0;
        mTrustChances[i]    = 0;
    }
    for (int i = 0; i < 6; i++) {
        mJobLevelCaps[i] = 0;
    }
    for (int i = 0; i < 21; i++) {
        mRebirthStatusPoints[i] = 0;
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
    mUnitCount            = 0;
    mAppearanceCount      = 0;
    mHpDrainInterval      = 0;
    mHpDrainPercent       = 0;
    mHpDrainLimit         = 0;
    mPoisonDefenseDown    = 0;
    mBlindHitDown         = 0;
    mBlindFleeDown        = 0;
    mCurseSpeedRate       = 0;
    mStoneMagicDefenseUp  = 0;
    mStoneDefenseDown     = 0;
    mFreezeMagicDefenseUp = 0;
    mFreezeDefenseDown    = 0;
    mSleepCriticalRate    = 0;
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
    mBuffer.LoadFile("/script/dbs/param.ldb");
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
    mPersons = ptr;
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
    memcpy(mTrustChances, ptr, sizeof(mTrustChances));
    ptr += sizeof(mTrustChances);
    memcpy(mTrustChanges, ptr, sizeof(mTrustChanges));
    ptr += sizeof(mTrustChanges);
    memcpy(mJobLevelCaps, ptr, sizeof(mJobLevelCaps) + sizeof(mRebirthStatusPoints));
    ptr += sizeof(mJobLevelCaps) + sizeof(mRebirthStatusPoints);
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
    memcpy(&mPoisonDefenseDown, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mBlindHitDown, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mBlindFleeDown, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mCurseSpeedRate, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mStoneMagicDefenseUp, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mStoneDefenseDown, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mFreezeMagicDefenseUp, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mFreezeDefenseDown, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mSleepCriticalRate, ptr, sizeof(u32));
    ptr += sizeof(u32);
    memcpy(&mAttackRanges, ptr, sizeof(mAttackRanges));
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
        mTrustChances[i]    = 0;
    }
    for (int i = 0; i < 6; i++) {
        mJobLevelCaps[i] = 0;
    }
    for (int i = 0; i < 21; i++) {
        mRebirthStatusPoints[i] = 0;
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

s16 cChrParam::GetElementRate(s32 index, ElementRates values) {
    s16 rates[10] = {values.mValues[0], values.mValues[2], values.mValues[4], values.mValues[1], values.mValues[3],
                     values.mValues[5], values.mValues[6], values.mValues[7], values.mValues[8], values.mValues[9]};
    return rates[index];
}

s16 cChrParam::GetPhysicalRate(s32 index, CharacterStats::Values4 values) {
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
            return values.mValues[UnitSettings::PHYSICAL_BLUNT];
        case 1:
            return values.mValues[UnitSettings::PHYSICAL_SLASH];
        case 3:
        case 4:
            return values.mValues[UnitSettings::PHYSICAL_PIERCE];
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
    s16 str = ClampStat(stats->mStr + mods->mStr);
    s16 dex = ClampStat(stats->mDex + mods->mDex);
    s16 luk = ClampStat(stats->mLuk + mods->mLuk);
    if (rates) {
        str = str * rates->mStr / 100u;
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
    stats->mMinAttack = attack;
    stats->mMaxAttack = attack;
}

void cChrParam::CalcMagicAttack(UnitStats *stats, StatModifiers *mods, StatModifiers *rates) {
    s16 intelligence = ClampStat(stats->mInt + mods->mInt);
    s16 luk          = ClampStat(stats->mLuk + mods->mLuk);
    if (rates) {
        intelligence = intelligence * rates->mInt / 100;
        luk          = luk * rates->mLuk / 100;
    }
    int high               = intelligence / 4;
    stats->mMaxMagicAttack = luk + intelligence + high * high;
    int low                = intelligence / 7;
    stats->mMinMagicAttack = luk + intelligence + low * low;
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
    stats->mHit = dex + level;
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
    stats->mFlee = agi + level;
}

void cChrParam::CalcPerfectDodge(UnitStats *stats, StatModifiers *mods, StatModifiers *rates) {
    s16 luk = ClampStat(stats->mLuk + mods->mLuk);
    if (rates) {
        luk = luk * rates->mLuk / 100;
    }
    stats->mPerfectDodge = luk / 10 + 1;
}

void cChrParam::CalcCritical(UnitStats *stats, StatModifiers *mods, StatModifiers *rates) {
    s16 luk = ClampStat(stats->mLuk + mods->mLuk);
    if (rates) {
        luk = luk * rates->mLuk / 100;
    }
    stats->mCritical = (FX_MulInline(FX32_CONST(luk), FX32_CONST(0.3)) + FX32_ONE) >> FX32_SHIFT;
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
        fx32 rate           = FX_Div(FX32_CONST(250) - agility - FX_Div(dexterity, FX32_CONST(4)), FX32_CONST(250));
        fx32 delay          = leftIndex == 0 ? FX_MulInline(rate, FX32_CONST(200) - mJobs[job].mAttackSpeed[rightIndex])
                                             : FX_MulInline(rate, FX32_CONST(200) - mJobs[job].mAttackSpeed[leftIndex]);
        stats->mAttackSpeed = (FX32_CONST(200) - delay) >> FX32_SHIFT;
    } else {
        fx32 rate           = FX_Div(FX32_CONST(250) - agility - FX_Div(dexterity, FX32_CONST(4)), FX32_CONST(250));
        fx32 speed          = FX32_CONST(200) - FX_MulInline(rate, FX32_CONST(200) - mJobs[job].mAttackSpeed[rightIndex]);
        u16 a               = speed >> FX32_SHIFT;
        rate                = FX_Div(FX32_CONST(250) - agility - FX_Div(dexterity, FX32_CONST(4)), FX32_CONST(250));
        speed               = FX32_CONST(200) - FX_MulInline(rate, FX32_CONST(200) - mJobs[job].mAttackSpeed[leftIndex]);
        u16 b               = speed >> FX32_SHIFT;
        fx32 delay          = FX_Div((FX32_CONST(200) - FX32_CONST(a)) + (FX32_CONST(200) - FX32_CONST(b)), FX32_CONST(2));
        stats->mAttackSpeed = (FX32_CONST(200) - FX_MulInline(delay, FX32_CONST(1.4))) >> FX32_SHIFT;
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
    stats->mMaxHp = hp + mods->mMaxHp;
    if (rates) {
        stats->mMaxHp = stats->mMaxHp * rates->mMaxHp / 100;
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
    stats->mMaxSp = sp + mods->mMaxSp;
    if (rates) {
        stats->mMaxSp = stats->mMaxSp * rates->mMaxSp / 100;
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

void cChrParam::CalcCharacterStats(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, s32 slot, bool ranged,
                                   bool refill) {
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    u32 id                = character->GetAppearance().mUnitId;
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

void cChrParam::CalcStats(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, s32 job, s32 left, s32 right,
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

void cChrParam::CalcEnemyStats(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, s32 arg4) {
    CalcMagicAttack(stats, mods, rates);
    CalcHit(stats, mods, rates);
    CalcFlee(stats, mods, rates);
    CalcPerfectDodge(stats, mods, rates);
    CalcCritical(stats, mods, rates);
}

void cChrParam::CalcBonuses(StatModifiers *mods, s32 slot, EquipmentSet *equipment, bool useParty, bool skipConditions,
                            bool includeEquipment) {
    cCharacter *character  = gCharacterManager->GetCharacter(slot);
    u32 id                 = character->GetAppearance().mUnitId;
    int job                = character->mJob;
    cChrAbility *abilities = &character->mAbilities;
    CharacterStats *stats  = &character->mStats;
    memset(mods, 0, sizeof(*mods));
    if (id <= 18) {
        SetJobBonuses(mods, job, stats->GetJobLevel());
        AddSkillBonuses(character->mJob, mods, abilities);
        if (includeEquipment) {
            AddEquipmentBonuses(mods, id, equipment);
        }
    } else if (id == 21) {
        SetJobBonuses(mods, job, stats->GetJobLevel());
    }
    if (skipConditions) {
        return;
    }
    cCondition *conditions = &stats->mConditions;
    if (conditions->IsActive(cCondition::CRAZY_UPROAR)) {
        mods->mStr += conditions->GetValue(cCondition::CRAZY_UPROAR);
    }
    if (conditions->IsActive(cCondition::IMPROVE_CONCENTRATION)) {
        u8 value = conditions->GetValue(cCondition::IMPROVE_CONCENTRATION);
        mods->mAgi += value;
        mods->mDex += value;
    }
    if (conditions->IsActive(cCondition::INCREASE_AGILITY)) {
        mods->mAgi += conditions->GetValue(cCondition::INCREASE_AGILITY);
    }
    if (conditions->IsActive(cCondition::BLESSING)) {
        u8 value = conditions->GetValue(cCondition::BLESSING);
        mods->mStr += value;
        mods->mInt += value;
        mods->mDex += value;
    }
    if (conditions->IsActive(cCondition::IMPOSITIO_MANUS)) {
        mods->mAttack += conditions->GetValue(cCondition::IMPOSITIO_MANUS);
    }
    if (conditions->IsActive(cCondition::RUNNING)) {
        mods->mStr += conditions->GetValue(cCondition::RUNNING);
    }
    if (conditions->IsActive(cCondition::GLORIA)) {
        mods->mLuk += conditions->GetValue(cCondition::GLORIA);
    }
    if (conditions->IsActive(cCondition::LUNAR_PROTECTION)) {
        mods->mFlee += conditions->GetValue(cCondition::LUNAR_PROTECTION);
    }
    if (conditions->IsActive(cCondition::DARK_BREATH)) {
        mods->mStr += conditions->GetValue(cCondition::DARK_BREATH);
    }
    if (conditions->IsActive(cCondition::SPIRITUAL_PROTECTION)) {
        u8 value = conditions->GetValue(cCondition::SPIRITUAL_PROTECTION);
        mods->mDefense += value;
        mods->mMagicDefense += value;
    }
    if (conditions->IsActive(cCondition::SPIRITUAL_WRATH)) {
        mods->mMagicAttack += conditions->GetValue(cCondition::SPIRITUAL_WRATH);
    }
    if (stats->mConditions.IsActive(cCondition::ATTACK_UP)) {
        mods->mAttack += conditions->GetValue(cCondition::ATTACK_UP);
    }
    if (stats->mConditions.IsActive(cCondition::MAGIC_ATTACK_UP)) {
        mods->mMagicAttack += conditions->GetValue(cCondition::MAGIC_ATTACK_UP);
    }
    if (useParty && stats->mConditions.IsActive(cCondition::CURSE)) {
        UnitStats base;
        stats->GetBase(&base);
        mods->mLuk = -base.mLuk;
    }
}

extern u8 gFirstJobGrowth[][50][6];
extern u8 gSecondJobGrowth[][99][6];

static inline u8 GetGrowth(s32 job, u32 level, u32 stat) {
    if (job == 0) {
        return 0;
    }
    if (job < 8) {
        return (*(gFirstJobGrowth[job - 1] + level - 1))[stat];
    }
    return (*(gSecondJobGrowth[job - 8] + level - 1))[stat];
}

void cChrParam::SetJobBonuses(StatModifiers *mods, s32 job, s32 jobLevel) {
    mods->mStr = GetGrowth(job, jobLevel, 0);
    mods->mAgi = GetGrowth(job, jobLevel, 1);
    mods->mVit = GetGrowth(job, jobLevel, 2);
    mods->mInt = GetGrowth(job, jobLevel, 3);
    mods->mDex = GetGrowth(job, jobLevel, 4);
    mods->mLuk = GetGrowth(job, jobLevel, 5);
}

void cChrParam::AddSkillBonuses(s32 job, StatModifiers *mods, cChrAbility *abilities) {
    u32 level = abilities->GetSkillLevel(42);
    if (level != 0xff) {
        mods->mDex += cSkillDatabase::GetInstance()->GetSkill(42)->GetLevel(level - 1)->mValue;
    }
    level = abilities->GetSkillLevel(43);
    if (level != 0xff) {
        mods->mHit += cSkillDatabase::GetInstance()->GetSkill(43)->GetLevel(level - 1)->mValue;
    }
    level = abilities->GetSkillLevel(47);
    if (level != 0xff) {
        mods->mAttack += cSkillDatabase::GetInstance()->GetSkill(47)->GetLevel(level - 1)->mValue;
    }
    level = abilities->GetSkillLevel(91);
    if (level != 0xff) {
        if (job == 5) {
            mods->mFlee += cSkillDatabase::GetInstance()->GetSkill(91)->GetLevel(level - 1)->mValue;
        } else {
            mods->mFlee += cSkillDatabase::GetInstance()->GetSkill(91)->GetLevel(level - 1)->mValue2;
        }
    }
    level = abilities->GetSkillLevel(115);
    if (level != 0xff) {
        mods->mStr += cSkillDatabase::GetInstance()->GetSkill(115)->GetLevel(level - 1)->mValue;
    }
    level = abilities->GetSkillLevel(118);
    if (level != 0xff) {
        --level;
        mods->mHit += cSkillDatabase::GetInstance()->GetSkill(118)->GetLevel(level)->mValue;
        mods->mDex += cSkillDatabase::GetInstance()->GetSkill(118)->GetLevel(level)->mValue2;
    }
    level = abilities->GetSkillLevel(155);
    if (level != 0xff) {
        mods->mCritical += cSkillDatabase::GetInstance()->GetSkill(155)->GetLevel(level - 1)->mValue;
    }
}

void cChrParam::AddEquipmentBonuses(StatModifiers *mods, s32 unit, EquipmentSet *equipment) {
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
    cCharacterManager *characters = gCharacterManager;
    u8 rightRate                  = 50;
    u8 leftRate                   = 30;
    found                         = FALSE;
    for (i = 0; i < 3; ++i) {
        character = characters->GetCharacter(i);
        if (character && unit == character->GetAppearance().mUnitId) {
            found = TRUE;
            break;
        }
    }
    if (found) {
        cChrAbility *abilities = &character->mAbilities;
        u32 level              = abilities->GetSkillLevel(97);
        if (level != 0xff) {
            rightRate = skills->GetSkill(97)->GetLevel(level - 1)->mValue;
        }
        level = abilities->GetSkillLevel(98);
        if (level != 0xff) {
            leftRate = skills->GetSkill(98)->GetLevel(level - 1)->mValue;
        }
        jobLevel = character->mStats.GetJobLevel();
    } else {
        cUnit *data        = GetGameData()->GetUnit(unit);
        Ability *abilities = data->mAbilities;
        for (int i = 0; i < data->mAbilityCount; ++i) {
            if (abilities[i].mSkillId == 97) {
                rightRate = skills->GetSkill(97)->GetLevel(abilities[i].mLevel - 1)->mValue;
            }
            if (abilities[i].mSkillId == 98) {
                leftRate = skills->GetSkill(98)->GetLevel(abilities[i].mLevel - 1)->mValue;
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
            grade               = weapon->GetGrade();
            if (dual) {
                if (i == SLOT_RIGHT_HAND) {
                    attack = attack * rightRate / 100;
                } else if (i == SLOT_LEFT_HAND) {
                    attack = attack * leftRate / 100;
                }
            }
            mods->mAttack += attack;
            if (grade) {
                mods->mAttack += refineBonus[grade - 1][refine];
            }
        } else if (type >= ITEM_SHIELD && type <= ITEM_ACCESSORY) {
            cProtectorItem *armor = static_cast<cProtectorItem *>(items->GetItem(type, id));
            mods->mDefense += armor->mDefense;
            mods->mDefense += refine;
            mods->mMagicDefense += armor->mMagicDefense;
        }
        if (type >= ITEM_KNIFE && type <= ITEM_ACCESSORY) {
            mods->mStr += items->GetItem(type, id)->GetStr();
            mods->mInt += items->GetItem(type, id)->GetInt();
            mods->mVit += items->GetItem(type, id)->GetVit();
            mods->mAgi += items->GetItem(type, id)->GetAgi();
            mods->mDex += items->GetItem(type, id)->GetDex();
            mods->mLuk += items->GetItem(type, id)->GetLuk();
        }
    }
    bool preview = false;
    if (equipment) {
        preview = true;
    }
    mods->mStr += inventory->GetEquipmentBonus(unit, 70, preview);
    mods->mInt += inventory->GetEquipmentBonus(unit, 73, preview);
    mods->mVit += inventory->GetEquipmentBonus(unit, 72, preview);
    mods->mAgi += inventory->GetEquipmentBonus(unit, 71, preview);
    mods->mDex += inventory->GetEquipmentBonus(unit, 74, preview);
    mods->mLuk += inventory->GetEquipmentBonus(unit, 75, preview);
    mods->mMaxHp += inventory->GetEquipmentBonus(unit, 76, preview);
    mods->mMaxSp += inventory->GetEquipmentBonus(unit, 78, preview);
    mods->mAttack += inventory->GetEquipmentBonus(unit, 80, preview);
    mods->mMagicAttack += inventory->GetEquipmentBonus(unit, 81, preview);
    mods->mDefense += inventory->GetEquipmentBonus(unit, 83, preview);
    mods->mMagicDefense += inventory->GetEquipmentBonus(unit, 85, preview);
    mods->mHit += inventory->GetEquipmentBonus(unit, 86, preview);
    mods->mCritical += inventory->GetEquipmentBonus(unit, 87, preview);
    mods->mFlee += inventory->GetEquipmentBonus(unit, 89, preview);
    mods->mPerfectDodge += inventory->GetEquipmentBonus(unit, 91, preview);
    mods->mAttackSpeed += inventory->GetEquipmentBonus(unit, 92, preview);
    if (inventory->GetEquipmentBonus(unit, 127, preview) > 0) {
        mods->mMaxHp += 3 * jobLevel;
        mods->mMaxSp += 2 * jobLevel;
    }
}

void cChrParam::AddEquipmentRates(StatModifiers *rates, u32 id, EquipmentSet *equipment) {
    if (!rates) {
        return;
    }
    bool preview = false;
    if (equipment) {
        preview = true;
    }
    rates->mMaxHp += Inventory::GetInstance()->GetEquipmentBonus(id, 77, preview);
    rates->mMaxSp += Inventory::GetInstance()->GetEquipmentBonus(id, 79, preview);
    rates->mMagicAttack += Inventory::GetInstance()->GetEquipmentBonus(id, 82, preview);
    rates->mDefense += Inventory::GetInstance()->GetEquipmentBonus(id, 84, preview);
    rates->mCritical += Inventory::GetInstance()->GetEquipmentBonus(id, 88, preview);
    rates->mFlee += Inventory::GetInstance()->GetEquipmentBonus(id, 90, preview);
    rates->mAttackSpeed += Inventory::GetInstance()->GetEquipmentBonus(id, 93, preview);
    u8 type = equipment ? equipment->mItems[0].mType : Inventory::GetInstance()->GetEquippedData(id, 0)->mType;
    if (type == ITEM_KATAR) {
        rates->mCritical *= 2;
    }
}

void cChrParam::CalcRates(StatModifiers *rates, s32 slot, EquipmentSet *equipment, bool useParty) {
    u32 id = gCharacterManager->GetCharacter(slot)->GetAppearance().mUnitId;
    MI_CpuFill16(rates, 100, sizeof(*rates));
    if (id <= 18) {
        if (useParty) {
            cCharacterManager *characters = gCharacterManager;
            for (int i = 0; i < 3; i++) {
                cCharacter *character = characters->GetCharacter(i);
                if (character && id == character->GetAppearance().mUnitId) {
                    character->mStats.mConditions.RefreshStats();
                    character->mStats.GetRates(rates);
                    return;
                }
            }
        } else {
            AddEquipmentRates(rates, id, equipment);
        }
    }
}

void cChrParam::CalcRateBonuses(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, StatModifiers *out) {
    if (!stats || !mods || !rates || !out) {
        return;
    }
    memset(out, 0, sizeof(*out));
    out->mMaxHp          = (stats->mMaxHp + mods->mMaxHp) * (rates->mMaxHp - 100) / 100;
    out->mMaxSp          = (stats->mMaxSp + mods->mMaxSp) * (rates->mMaxSp - 100) / 100;
    out->mStr            = (stats->mStr + mods->mStr) * (rates->mStr - 100) / 100;
    out->mAgi            = (stats->mAgi + mods->mAgi) * (rates->mAgi - 100) / 100;
    out->mVit            = (stats->mVit + mods->mVit) * (rates->mVit - 100) / 100;
    out->mInt            = (stats->mInt + mods->mInt) * (rates->mInt - 100) / 100;
    out->mDex            = (stats->mDex + mods->mDex) * (rates->mDex - 100) / 100;
    out->mLuk            = (stats->mLuk + mods->mLuk) * (rates->mLuk - 100) / 100;
    out->mAttack         = (stats->mMinAttack + mods->mAttack) * (rates->mAttack - 100) / 100;
    out->mDefense        = (stats->mDefense + mods->mDefense) * (rates->mDefense - 100) / 100;
    out->mMagicAttack    = (stats->mMinMagicAttack + mods->mMagicAttack) * (rates->mMagicAttack - 100) / 100;
    out->mMaxMagicAttack = (stats->mMaxMagicAttack + mods->mMaxMagicAttack) * (rates->mMaxMagicAttack - 100) / 100;
    out->mMagicDefense   = (stats->mMagicDefense + mods->mMagicDefense) * (rates->mMagicDefense - 100) / 100;
    out->mHit            = (stats->mHit + mods->mHit) * (rates->mHit - 100) / 100;
    out->mFlee           = (stats->mFlee + mods->mFlee) * (rates->mFlee - 100) / 100;
    out->mPerfectDodge   = (stats->mPerfectDodge + mods->mPerfectDodge) * (rates->mPerfectDodge - 100) / 100;
    out->mCritical       = (stats->mCritical + mods->mCritical) * (rates->mCritical - 100) / 100;
    out->mAttackSpeed    = (stats->mAttackSpeed + mods->mAttackSpeed) * (rates->mAttackSpeed - 100) / 100;
}

void cChrParam::UpdateStatChange(UnitStats *stats, UnitStats *base, UnitStats *out, s32 slot) {
    CharacterStats *character = &gCharacterManager->GetCharacter(slot)->mStats;
    UnitStats modified        = {};
    StatModifiers mods, rates;
    character->GetBonuses(&mods);
    character->GetRates(&rates);
    modified.mStr            = stats->mStr * rates.mStr / 100;
    modified.mInt            = stats->mInt * rates.mInt / 100;
    modified.mVit            = stats->mVit * rates.mVit / 100;
    modified.mAgi            = stats->mAgi * rates.mAgi / 100;
    modified.mDex            = stats->mDex * rates.mDex / 100;
    modified.mLuk            = stats->mLuk * rates.mLuk / 100;
    modified.mMaxHp          = stats->mMaxHp * rates.mMaxHp / 100;
    modified.mMaxSp          = stats->mMaxSp * rates.mMaxSp / 100;
    modified.mMinAttack      = mods.mAttack * rates.mAttack / 100;
    modified.mDefense        = mods.mDefense * rates.mDefense / 100;
    modified.mMinMagicAttack = stats->mMinMagicAttack * rates.mMagicAttack / 100;
    modified.mMagicDefense   = stats->mMagicDefense * rates.mMagicDefense / 100;
    modified.mHit            = stats->mHit * rates.mHit / 100;
    modified.mFlee           = stats->mFlee * rates.mFlee / 100;
    modified.mCritical       = stats->mCritical * rates.mCritical / 100;
    modified.mAttackSpeed    = stats->mAttackSpeed * rates.mAttackSpeed / 100;
    bool up                  = false;
    bool down                = false;
    if (character->mConditions.IsActive(cCondition::ATTACK_UP) ||
        character->mConditions.IsActive(cCondition::MAGIC_ATTACK_UP) ||
        character->mConditions.IsActive(cCondition::CRAZY_UPROAR) ||
        character->mConditions.IsActive(cCondition::IMPROVE_CONCENTRATION) ||
        character->mConditions.IsActive(cCondition::INCREASE_AGILITY) ||
        character->mConditions.IsActive(cCondition::BLESSING) || character->mConditions.IsActive(cCondition::RUNNING) ||
        character->mConditions.IsActive(cCondition::GLORIA) || character->mConditions.IsActive(cCondition::LUNAR_PROTECTION) ||
        character->mConditions.IsActive(cCondition::DARK_BREATH) ||
        character->mConditions.IsActive(cCondition::SPIRITUAL_PROTECTION) ||
        character->mConditions.IsActive(cCondition::SPIRITUAL_WRATH)) {
        up = true;
    }
    {
        int diff = modified.mMinAttack - mods.mAttack;
        if (diff > 0) {
            up = true;
        } else if (diff < 0) {
            down = true;
        }
    }
    {
        int diff = modified.mDefense - mods.mDefense;
        if (diff > 0) {
            up = true;
        } else if (diff < 0) {
            down = true;
        }
    }
    {
        int diff = modified.mMinMagicAttack - base->mMinMagicAttack;
        if (diff > 0) {
            up = true;
        } else if (diff < 0) {
            down = true;
        }
    }
    {
        int diff = modified.mMagicDefense - base->mMagicDefense;
        if (diff > 0) {
            up = true;
        } else if (diff < 0) {
            down = true;
        }
    }
    {
        int diff = modified.mHit - base->mHit;
        if (diff > 0) {
            up = true;
        } else if (diff < 0) {
            down = true;
        }
    }
    {
        int diff = modified.mFlee - base->mFlee;
        if (diff > 0) {
            up = true;
        } else if (diff < 0) {
            down = true;
        }
    }
    {
        int diff = modified.mCritical - base->mCritical;
        if (diff > 0) {
            up = true;
        } else if (diff < 0) {
            down = true;
        }
    }
    {
        int diff = modified.mAttackSpeed - base->mAttackSpeed;
        if (diff > 0) {
            up = true;
        } else if (diff < 0) {
            down = true;
        }
    }
    character->mStatsRaised  = up;
    character->mStatsLowered = down;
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
