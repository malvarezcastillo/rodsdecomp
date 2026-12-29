#pragma once

#include "Skill/cSkillData.hpp"

class cSkillDatabase {
public:
    /* 00 (vtable) */
    /* 04 */ char *mNames;
    /* 08 */ cSkillData *mSkills;
    /* 0C */ s32 mCount;
    /* 10 */

    cSkillDatabase();
    virtual ~cSkillDatabase();

    static cSkillDatabase *GetInstance();
    void Load();
    cSkillData *GetSkill(s32 id) {
        return &mSkills[id];
    }
};
