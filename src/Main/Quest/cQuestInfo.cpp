#include "Quest/cQuestInfo.hpp"
#include "Script/LuaScript.hpp"
#include "System/Memory.hpp"

#include <stdio.h>
#include <string.h>

#pragma thumb on

static cQuestInfo *sInstance;

cQuestInfo::cQuestInfo() {
    Init();
}

cQuestInfo::~cQuestInfo() {
    func_020a3220();
}

cQuestInfo *cQuestInfo::GetInstance() {
    if (sInstance == NULL) {
        sInstance = new(0, NULL, 0) cQuestInfo();
    }
    return sInstance;
}

void cQuestInfo::Init() {
    for (s32 i = 0; i < 100; ++i) {
        mStates[i] = 1;
    }
}

void cQuestInfo::Load(s32 page, s16 list) {
    func_020a3220();
    LuaScript script;
    script.Open();
    lua_settop(script.mState, 0);
    char path[64];
    switch (list) {
        case 0:
            sprintf(path, "/script/quest/main_quest_list%02d.lbn", page);
            break;
        case 1:
            sprintf(path, "/script/quest/quest_list%02d.lbn", page);
            break;
        case 2:
            sprintf(path, "/script/quest/gef_quest_list%02d.lbn", page);
            break;
        case 3:
            sprintf(path, "/script/quest/mor_quest_list%02d.lbn", page);
            break;
        case 4:
            sprintf(path, "/script/quest/pro_quest_list%02d.lbn", page);
            break;
        case 5:
            sprintf(path, "/script/quest/jun_quest_list%02d.lbn", page);
            break;
        case 6:
            sprintf(path, "/script/quest/lig_quest_list%02d.lbn", page);
            break;
        case 7:
            sprintf(path, "/script/quest/npc_quest_list%02d.lbn", page);
            break;
    }
    script.RunFile(path);
    script.GetGlobal("QuestInfo");
    for (s32 i = 0; i < 6; ++i) {
        lua_rawgeti(script.mState, -1, i + 1);
        mQuests[i].mId            = script.GetInt("QuestID");
        mQuests[i].mType          = script.GetInt("QuestType");
        mQuests[i].mClient        = script.GetInt("QuestClient");
        mQuests[i].mPayMode       = script.GetInt("QuestPayMode");
        mQuests[i].mPayValues[0]  = script.GetInt("QuestPayValue0");
        mQuests[i].mPayValues[1]  = script.GetInt("QuestPayValue1");
        mQuests[i].mPayValues[2]  = script.GetInt("QuestPayValue2");
        mQuests[i].mPayValues[3]  = script.GetInt("QuestPayValue3");
        mQuests[i].mMode          = script.GetInt("QuestMode");
        mQuests[i].mProgress      = script.GetInt("QuestProgress");
        mQuests[i].mBeforeClear   = script.GetInt("QuestBeforClear");
        mQuests[i].mFlags[0]      = script.GetInt("QuestFlag0");
        mQuests[i].mFlags[1]      = script.GetInt("QuestFlag1");
        mQuests[i].mFlags[2]      = script.GetInt("QuestFlag2");
        mQuests[i].mFlags[3]      = script.GetInt("QuestFlag3");
        mQuests[i].mFameValues[0] = script.GetInt("QuestFameValue0");
        mQuests[i].mFameValues[1] = script.GetInt("QuestFameValue1");
        strcpy(mQuests[i].mFile, script.GetString("QuestFile"));
        lua_pop(script.mState, 1);
    }
    lua_pop(script.mState, 1);
    script.Close();
}

void cQuestInfo::func_020a3220() {}

// Each accessor initializes its own copy of this list.
#define QUEST_IDS                                                                                                             \
    1, 2, 3, 4, 6, 7, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 33, 34, 35, 36, 37,  \
        38, 39, 40, 41, 42, 43, 46, 47, 48, 49, 50, 51, 52, 54, 56, 57, 58, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72,   \
        73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, \
        102, 103, 104, 105, 106, 107, 108, 109, 110,

u8 cQuestInfo::GetState(s32 quest, bool byId) {
    s32 index = quest;
    if (quest == -1) {
        return 1;
    }
    if (byId) {
        u8 ids[] = {QUEST_IDS};
        index    = 0;
        for (s32 i = 0; i < 99; ++i) {
            if (ids[i] == quest) {
                index = i;
                break;
            }
        }
    }
    return mStates[index];
}

void cQuestInfo::SetState(s32 quest, u8 state, bool byId) {
    s32 index = quest;
    if (quest == -1) {
        return;
    }
    if (byId) {
        u8 ids[] = {QUEST_IDS};
        index    = 0;
        for (s32 i = 0; i < 99; ++i) {
            if (ids[i] == quest) {
                index = i;
                break;
            }
        }
    }
    mStates[index] = state;
}
