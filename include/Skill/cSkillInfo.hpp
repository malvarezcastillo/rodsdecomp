#pragma once

#include "types.h"

class cChrAbility;

class cSkillInfo {
public:
    struct Mastery {
        /* 00 */ s16 mSkillId;
        /* 02 */ s16 mLevel;
        /* 04 */
    };

    struct Skill {
        /* 00 */ s16 mSkillId;
        /* 02 */ s16 mJob;
        /* 04 */ s16 mMasteryCount;
        /* 06 */ Mastery mMasteries[5];
        /* 1A */ s16 mCondition;
        /* 1C */
    };

    /* 000 (vtable) */
    /* 004 */ s16 mSkillCount;
    /* 006 */ Skill mSkills[25];
    /* 2C2 */ u8 mSkillStates[25];
    /* 2DC */

    cSkillInfo();
    virtual ~cSkillInfo();
    static cSkillInfo *GetInstance();
    static void DestroyInstance();

    void Init();
    void Load(s32 job);
    void func_020a3e18();
    s32 CheckRequirements(s32 skillId, cChrAbility *abilities, s32 job);
};
