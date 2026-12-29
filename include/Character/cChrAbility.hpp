#pragma once

#include "types.h"

class cAbilityList;
struct ElementRates;

struct Ability {
    /* 00 */ s32 mSkillId;
    /* 04 */ u8 mOrder;
    /* 05 */ u8 mLevel;
    /* 06 */ u8 mWeight;
    /* 08 */ u16 mUses;
    /* 0C */
};

class cChrAbility {
public:
    /* 00 (vtable) */
    /* 04 */ cAbilityList *mLists[2];
    /* 0C */ u8 mCounts[2];
    /* 0E */ s16 mTotalWeight;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mSelectedSkill;
    /* 18 */ u8 mSelectedOrder;
    /* 19 */ u8 mSelectedLevel;
    /* 1A */ u8 mSelectedWeight;
    /* 1C */

    cChrAbility();
    virtual ~cChrAbility();

    void Init();
    void ClearSelection();
    void Free();
    void AddSkill(s32 skillId, u8 level, u8 order, s32 index, s32 job, u16 uses);
    void Clear();
    u8 GetSkillLevel(s32 skillId);
    u16 GetSkillUses(s32 skillId);
    void IncrementUses(s32 skillId);
    s32 GetSkillTier(s32 skillId);
    u16 CopyAbilities(Ability *out, s32 list);
    bool SelectAttackSkill();
    bool SelectElementalSkill();
    bool SelectSupportSkill();
    bool SelectTrap();
    bool SelectBarrier();
    bool SelectHighestPriority();
    bool SelectElement(s32 element);
    bool SelectEffectiveElement(ElementRates rates);
    bool SelectStrongestEffective(ElementRates rates);
    bool SelectStrongestOfElement(ElementRates rates, s32 element);
    bool SelectHighestWeight();
    bool SelectHighestSpCost();
    bool SelectLowestSpCost();
    bool SelectUltimateSkill();
    bool SelectHighestPower();
    bool SelectFreeAttackSkill();

private:
    inline cAbilityList *GetList(s32 skillId);
    inline void Select(const cAbilityList *node);
};
