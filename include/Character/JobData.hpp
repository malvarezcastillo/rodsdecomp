#pragma once

#include "Item/cItemBase.hpp"

struct CharacterAppearance;

class JobData {
public:
    bool SetWeaponAppearance(s32 job, ItemType left, s32 id, ItemType right, CharacterAppearance *appearance);
    s32 GetHeadgear(s32 itemId);
    s32 GetSkillId(s32 job, s32 index);
    s32 GetSkillCount(s32 job);
    s32 GetSkillIndex(s32 job, s32 skillId);
    s32 GetSkillMessage(s32 skillId);
    s32 GetSkillDetailMessage(s32 skillId);
};

extern JobData gJobData;
