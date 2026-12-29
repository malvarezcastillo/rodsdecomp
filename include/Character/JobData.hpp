#pragma once

#include "types.h"

class JobData {
public:
    s32 GetSkillCount(s32 job);
    s32 GetSkillIndex(s32 job, s32 skillId);
};

extern JobData gJobData;
