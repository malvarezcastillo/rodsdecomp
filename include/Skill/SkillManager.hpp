#pragma once

#include "types.h"

class SkillManager {
public:
    static SkillManager *GetInstance();
    u16 func_0209a42c(s32 skillId, u8 level, u8 tier);
};
