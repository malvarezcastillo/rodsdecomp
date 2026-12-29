#pragma once

#include "Item/cItemBase.hpp"

struct CharacterAppearance;

class JobData {
public:
    bool SetWeaponAppearance(s32 job, ItemType left, s32 id, ItemType right, CharacterAppearance *appearance);
    s32 func_02084e90(s32 index);
    s32 GetSkillId(s32 job, s32 index);
    s32 GetSkillCount(s32 job);
    s32 GetSkillIndex(s32 job, s32 skillId);
    s32 func_02085150(s32 arg);
    s32 func_02085158(s32 arg);
};

extern JobData gJobData;
