#include "Skill/cSkillInfo.hpp"
#include "Character/JobData.hpp"
#include "Character/cChrAbility.hpp"
#include "Item/Inventory.hpp"
#include "Script/LuaScript.hpp"
#include "System/Memory.hpp"

#include <stdio.h>

#pragma thumb on

static cSkillInfo *sInstance;

cSkillInfo::cSkillInfo() {
    Init();
}

cSkillInfo::~cSkillInfo() {
    func_020a3e18();
}

cSkillInfo *cSkillInfo::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) cSkillInfo();
    }
    return sInstance;
}

void cSkillInfo::DestroyInstance() {
    if (sInstance) {
        delete sInstance;
        sInstance = NULL;
    }
}

void cSkillInfo::Init() {
    mSkillCount = 0;
    for (s32 i = 0; i < 25; ++i) {
        mSkills[i].mSkillId               = -1;
        mSkills[i].mJob                   = -1;
        mSkills[i].mMasteryCount          = 0;
        mSkills[i].mMasteries[0].mSkillId = -1;
        mSkills[i].mMasteries[0].mLevel   = -1;
        mSkills[i].mMasteries[1].mSkillId = -1;
        mSkills[i].mMasteries[1].mLevel   = -1;
        mSkills[i].mMasteries[2].mSkillId = -1;
        mSkills[i].mMasteries[2].mLevel   = -1;
        mSkills[i].mMasteries[3].mSkillId = -1;
        mSkills[i].mMasteries[3].mLevel   = -1;
        mSkills[i].mMasteries[4].mSkillId = -1;
        mSkills[i].mMasteries[4].mLevel   = -1;
        mSkills[i].mCondition             = -1;
        mSkillStates[i]                   = 0;
    }
}

void cSkillInfo::Load(s32 job) {
    func_020a3e18();
    const char *files[] = {
        "nov",     "swo_kni", "mag_wiz", "arc_hun", "aco_pri", "thi_asa", "mer_bls", "tko_kwo", "swo_kni",
        "mag_wiz", "arc_hun", "aco_pri", "thi_asa", "mer_bls", "tko_kwo", "sha",     "dar",
    };

    LuaScript script;
    script.Open();
    lua_settop(script.mState, 0);
    char path[64];
    sprintf(path, "/script/skilltree/%s.lbn", files[job]);
    script.RunFile(path);
    script.GetGlobal("SkillTreeInfo");
    mSkillCount = script.GetInt("SkillNum");
    for (s32 i = 0; i < mSkillCount; ++i) {
        lua_rawgeti(script.mState, -1, i + 1);
        mSkills[i].mSkillId               = script.GetInt("SkillID");
        mSkills[i].mJob                   = script.GetInt("Job");
        mSkills[i].mMasteryCount          = script.GetInt("MasteryNum");
        mSkills[i].mMasteries[0].mSkillId = script.GetInt("MasteryID0");
        mSkills[i].mMasteries[0].mLevel   = script.GetInt("MasteryLevel0");
        mSkills[i].mMasteries[1].mSkillId = script.GetInt("MasteryID1");
        mSkills[i].mMasteries[1].mLevel   = script.GetInt("MasteryLevel1");
        mSkills[i].mMasteries[2].mSkillId = script.GetInt("MasteryID2");
        mSkills[i].mMasteries[2].mLevel   = script.GetInt("MasteryLevel2");
        mSkills[i].mMasteries[3].mSkillId = script.GetInt("MasteryID3");
        mSkills[i].mMasteries[3].mLevel   = script.GetInt("MasteryLevel3");
        mSkills[i].mMasteries[4].mSkillId = script.GetInt("MasteryID4");
        mSkills[i].mMasteries[4].mLevel   = script.GetInt("MasteryLevel4");
        mSkills[i].mCondition             = script.GetInt("MasteryCondition");
        lua_pop(script.mState, 1);
    }
    lua_pop(script.mState, 1);
    script.Close();
}

void cSkillInfo::func_020a3e18() {}

s32 cSkillInfo::CheckRequirements(s32 skillId, cChrAbility *abilities, s32 job) {
    s32 index = gJobData.GetSkillIndex(job, skillId);
    if (index >= gJobData.GetSkillCount(job)) {
        return 5;
    }
    Skill *skill = &GetInstance()->mSkills[index];
    if (job != skill->mJob) {
        if (job >= 8 && job <= 14) {
            if (job - 7 != skill->mJob) {
                return 5;
            }
        } else {
            return 5;
        }
    }

    s32 condition = skill->mCondition;
    if (condition >= 0 && Inventory::GetInstance()->GetQuantity(ITEM_EVENT, condition, 1) < 1) {
        return 6;
    }
    s32 level;
    // Fall through from the last required mastery to the first.
    switch (skill->mMasteryCount) {
        case 0:
            // The original checks the count again in this case.
            if (skill->mMasteryCount == 0) {
                return 2;
            }
            break;
        case 5:
            level = abilities->GetSkillLevel(skill->mMasteries[4].mSkillId);
            if (level == 255 || level < skill->mMasteries[4].mLevel) {
                return 0;
            }
        case 4:
            level = abilities->GetSkillLevel(skill->mMasteries[3].mSkillId);
            if (level == 255 || level < skill->mMasteries[3].mLevel) {
                return 0;
            }
        case 3:
            level = abilities->GetSkillLevel(skill->mMasteries[2].mSkillId);
            if (level == 255 || level < skill->mMasteries[2].mLevel) {
                return 0;
            }
        case 2:
            level = abilities->GetSkillLevel(skill->mMasteries[1].mSkillId);
            if (level == 255 || level < skill->mMasteries[1].mLevel) {
                return 0;
            }
        case 1:
            level = abilities->GetSkillLevel(skill->mMasteries[0].mSkillId);
            if (level == 255 || level < skill->mMasteries[0].mLevel) {
                return 0;
            }
    }
    return 1;
}
