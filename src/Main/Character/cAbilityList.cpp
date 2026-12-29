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

s32 cAbilityList::func_02086020() {
    return func_02086030(mSkillId, mUses);
}

s32 cAbilityList::func_02086030(s32 skillId, s32 uses) {
    cSkillData *skill = &cSkillDatabase::GetInstance()->mSkills[skillId];
    switch (skill->vfunc_14()) {
        case 12:
        case 13:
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
        case 0:
        case 1:
        case 2:
        case 3:
        case 14:
        case 15:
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
