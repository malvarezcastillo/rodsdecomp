#include "Character/cUnit.hpp"

#pragma thumb on

cUnit::cUnit() {
    Init();
}

cUnit::~cUnit() {}

void cUnit::Init() {
    for (s32 i = 0; i < 26; ++i) {
        Ability *ability  = &mAbilities[i];
        ability->mSkillId = 0xff;
        ability->mLevel   = 0;
        ability->mUses    = 0;
    }
    mFlags = 0;
}

void cUnit::SetAbilities(cChrAbility *abilities) {
    mAbilityCount = abilities->mCounts[0] + abilities->mCounts[1];
    abilities->CopyAbilities(mAbilities, 2);
}

void cUnit::SetAbilities(AbilityData data) {
    mAbilityCount = data.mCount;
    for (s32 i = 0; i < mAbilityCount; ++i) {
        Ability *ability  = &mAbilities[i];
        ability->mSkillId = data.mSkillIds[i];
        ability->mLevel   = data.mLevels[i];
        ability->mUses    = data.mUses[i];
    }
}

void cUnit::SetAbilities(const Ability *abilities, u8 count) {
    mAbilityCount = count;
    for (s32 i = 0; i < mAbilityCount; ++i) {
        mAbilities[i] = abilities[i];
    }
}

void cUnit::InitSettings(s32 growthIndex) {
    mSettings.mElement                                      = UnitSettings::ELEMENT_NEUTRAL;
    mSettings.mRace                                         = UnitSettings::RACE_DEMI_HUMAN;
    mSettings.mCelestialType                                = UnitSettings::CELESTIAL_SUN;
    mSettings.mPhysicalRates[UnitSettings::PHYSICAL_SLASH]  = 100;
    mSettings.mPhysicalRates[UnitSettings::PHYSICAL_BLUNT]  = 100;
    mSettings.mPhysicalRates[UnitSettings::PHYSICAL_PIERCE] = 100;
    mSettings.mElementRateValues[0]                         = 100;
    mSettings.mElementRateValues[1]                         = 100;
    mSettings.mElementRateValues[2]                         = 100;
    mSettings.mElementRateValues[3]                         = 100;
    mSettings.mElementRateValues[4]                         = 100;
    mSettings.mElementRateValues[5]                         = 100;
    mSettings.mElementRateValues[6]                         = 100;
    mSettings.mElementRateValues[7]                         = 100;
    mSettings.mElementRateValues[8]                         = 100;
    mSettings.mElementRateValues[9]                         = 100;
    mSettings.mEnemyFlags                                   = 0;
    mSettings.mFlags                                        = 0;
    mSettings.mTrust                                        = 0;
    mSettings.mRebirthCount                                 = 0;
    mSettings.mInitialStatusPoints                          = 48;
    mSettings.mUnk_34                                       = 0;
    mSettings.mGrowthIndex                                  = 0;
    mSettings.mTrust                                        = 300;
    mSettings.mGrowthIndex                                  = growthIndex;
}

void cUnit::SetHpSp(s32 hp, s32 sp) {
    mStats.mHp       = hp;
    mStats.mSp       = sp;
    mSettings.mFlags = 0;
}
