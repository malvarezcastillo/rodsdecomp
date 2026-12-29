#pragma once

#include "types.h"

class cAbilityList {
public:
    /* 00 (vtable) */
    /* 04 */ s32 mSkillId;
    /* 08 */ u8 mOrder;
    /* 09 */ u8 mLevel;
    /* 0A */ u8 mWeight;
    /* 0C */ u16 mUses;
    /* 10 */ cAbilityList *mPrev;
    /* 14 */ cAbilityList *mNext;
    /* 18 */

    cAbilityList(s32 skillId, u8 level, u8 order, u8 weight, u16 uses);
    virtual ~cAbilityList();

    void Unlink();
    void InsertBefore(cAbilityList *node);
    void InsertAfter(cAbilityList *node);
    s32 func_02086020();
    static s32 func_02086030(s32 skillId, s32 uses);
    void IncrementUses();
};
