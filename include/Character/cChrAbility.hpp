#pragma once

#include "types.h"

class cAbilityList;

struct Ability {
    /* 00 */ s32 mSkillId;
    /* 04 */ u8 mOrder;
    /* 05 */ u8 mLevel;
    /* 06 */ u8 mUnk_06;
    /* 08 */ u16 mUses;
    /* 0C */
};

class cChrAbility {
public:
    /* 00 (vtable) */
    /* 04 */ cAbilityList *mLists[2];
    /* 0C */ u8 mCounts[2];
    /* 0E */ u16 mUnk_0E;
    /* 10 ... */

    cChrAbility();
    virtual ~cChrAbility();

    s32 GetSkillLevel(s32 skillId);
    u16 CopyAbilities(Ability *out, s32 list);
};
