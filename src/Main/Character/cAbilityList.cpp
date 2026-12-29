#include "Character/cAbilityList.hpp"
#include "Skill/cSkillDatabase.hpp"

#include <stddef.h>

#pragma thumb on

cAbilityList::cAbilityList(s32 skillId, u8 level, u8 order, u8 weight, u16 uses) {
    mSkillId = skillId;
    mOrder   = order;
    mLevel   = level;
    mWeight  = weight;
    mUses    = uses;
    mPrev    = NULL;
    mNext    = NULL;
}

cAbilityList::~cAbilityList() {
    Unlink();
}

void cAbilityList::Unlink() {
    if (mPrev) {
        mPrev->mNext = mNext;
    }
    if (mNext) {
        mNext->mPrev = mPrev;
    }
    mPrev = NULL;
    mNext = NULL;
}

void cAbilityList::InsertBefore(cAbilityList *node) {
    if (mPrev) {
        mPrev->mNext = node;
    }
    node->mPrev = mPrev;
    node->mNext = this;
    mPrev       = node;
}

void cAbilityList::InsertAfter(cAbilityList *node) {
    if (mNext) {
        mNext->mPrev = node;
    }
    node->mPrev = this;
    node->mNext = mNext;
    mNext       = node;
}

s32 cAbilityList::GetTier() {
    return CalcTier(mSkillId, mUses);
}

s32 cAbilityList::CalcTier(s32 skillId, s32 uses) {
    cSkillData *skill = &cSkillDatabase::GetInstance()->mSkills[skillId];
    switch (skill->GetCategory()) {
        case cSkillData::CATEGORY_PHYSICAL:
        case cSkillData::CATEGORY_PHYSICAL_ULTIMATE:
            if (uses == 255) {
                return 0;
            }
            if (uses >= 151) {
                return 1;
            }
            if (uses >= 101) {
                return 2;
            }
            if (uses >= 51) {
                return 3;
            }
            return 4;
        case cSkillData::CATEGORY_HP:
        case cSkillData::CATEGORY_SP:
        case cSkillData::CATEGORY_CURE:
        case cSkillData::CATEGORY_REVIVE:
        case cSkillData::CATEGORY_MAGIC:
        case cSkillData::CATEGORY_MAGIC_ULTIMATE:
            if (uses == 255) {
                return 0;
            }
            if (uses >= 181) {
                return 1;
            }
            if (uses >= 121) {
                return 2;
            }
            if (uses >= 61) {
                return 3;
            }
            return 4;
        default:
            if (uses == 255) {
                return 0;
            }
            if (uses >= 121) {
                return 1;
            }
            if (uses >= 76) {
                return 2;
            }
            if (uses >= 31) {
                return 3;
            }
            return 4;
    }
}

void cAbilityList::IncrementUses() {
    if (mUses != 255) {
        ++mUses;
    }
}
