#pragma once

#include "types.h"

struct AttackData;
class cVecFx32;

class SkillManager {
public:
    static SkillManager *GetInstance();
    void func_02099f28(u16 value, u16 slot);
    void func_02099f44();
    void func_02099f50(u16 value);
    const AttackData *GetAttackData(u8 index, u8 caster);
    void TriggerTraps(const cVecFx32 &position, fx32 radius, fx32 height, u8 side);
    u16 func_0209a42c(s32 skillId, u8 level, u8 tier);
    void func_020998b4();
};
