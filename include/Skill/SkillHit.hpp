#pragma once

#include "types.h"

class cSkillObject;

class SkillHit {
public:
    /* 00 */ cSkillObject *mSkill;
    /* 04 */ s16 mTimer;
    /* 06 */ s16 mInterval;
    /* 08 */ u8 mRemaining;
    /* 09 */ u8 mSource;
    /* 0A */ u8 mTarget;
    /* 0C */

    SkillHit();
    ~SkillHit();
    void Start(u8 source, u8 target, cSkillObject *skill, s16 interval, u8 count);
    void Stop();
    void Update();
    bool IsActive();
};
