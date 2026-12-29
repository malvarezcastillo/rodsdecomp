#pragma once

#include "types.h"

struct AttackData;
class cVecFx32;

class SkillManager {
public:
    static SkillManager *GetInstance();
    const AttackData *GetAttackData(u8 index, u8 caster);
    void TriggerTraps(const cVecFx32 &position, fx32 radius, fx32 height, u8 side);
    u16 func_0209a42c(s32 skillId, u8 level, u8 tier);
};
