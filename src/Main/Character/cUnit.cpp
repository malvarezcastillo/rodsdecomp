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

void cUnit::func_02094e94(u8 arg) {
    mUnk_04    = 0;
    mUnk_08    = 5;
    mUnk_0C    = 0;
    mUnk_10[0] = 100;
    mUnk_10[1] = 100;
    mUnk_10[2] = 100;
    mUnk_18[0] = 100;
    mUnk_18[1] = 100;
    mUnk_18[2] = 100;
    mUnk_18[3] = 100;
    mUnk_18[4] = 100;
    mUnk_18[5] = 100;
    mUnk_18[6] = 100;
    mUnk_18[7] = 100;
    mUnk_18[8] = 100;
    mUnk_18[9] = 100;
    mUnk_2C    = 0;
    mUnk_3C    = 0;
    mUnk_2E    = 0;
    mUnk_30    = 0;
    mUnk_32    = 48;
    mUnk_38    = 0;
    mUnk_34    = 0;
    mUnk_2E    = 300;
    mUnk_34    = arg;
}

void cUnit::SetHpSp(s32 hp, s32 sp) {
    mStats.mHp = hp;
    mStats.mSp = sp;
    mUnk_3C    = 0;
}
