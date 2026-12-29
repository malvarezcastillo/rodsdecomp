#include "Character/cThinkData.hpp"
#include "System/Memory.hpp"
#include "System/Random.hpp"

#include <stdio.h>
#include <string.h>

#pragma thumb on

static cThinkData *sInstance;

cThinkData::cThinkData() :
    mEnemyBuffer(0) {
    for (s32 i = 0; i < 17; ++i) {
        mCharacters[i] = NULL;
    }
    mEnemies = NULL;
    for (s32 i = 0; i < 17; ++i) {
        mCharacterCounts[i] = 0;
    }
    mEnemyCount = 0;
}

cThinkData::~cThinkData() {
    Free();
}

cThinkData *cThinkData::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) cThinkData();
    }
    return sInstance;
}

void cThinkData::LoadCharacters(const char *file, s32 job) {
    char path[64];
    sprintf(path, "/script/dbs/%s.ldb", file);
    mCharacterBuffers[job].func_02040528(path);
    u8 *data = mCharacterBuffers[job].mData;
    memcpy(&mCharacterCounts[job], data, sizeof(s32));
    mCharacters[job] = (CharacterTable *) (data + sizeof(s32));
    for (s32 i = 0; i < mCharacterCounts[job]; ++i) {
        CharacterTable *table = &mCharacters[job][i];
        table->mRules         = (Rule *) ((u32) table->mRules + (u32) data);
        table->mChoices1      = (Choice *) ((u32) table->mChoices1 + (u32) data);
        table->mChoices2      = (Choice *) ((u32) table->mChoices2 + (u32) data);
        table->mChoices3      = (GroupChoice *) ((u32) table->mChoices3 + (u32) data);
    }
}

void cThinkData::LoadEnemies(const char *file) {
    char path[64];
    sprintf(path, "/script/dbs/%s.ldb", file);
    mEnemyBuffer.func_02040528(path);
    u8 *data = mEnemyBuffer.mData;
    memcpy(&mEnemyCount, data, sizeof(s32));
    mEnemies = (EnemyTable *) (data + sizeof(s32));
    for (s32 i = 0; i < mEnemyCount; ++i) {
        EnemyTable *table = &mEnemies[i];
        table->mRules     = (Rule *) ((u32) table->mRules + (u32) data);
        table->mChoices3  = (Choice *) ((u32) table->mChoices3 + (u32) data);
        table->mChoices1  = (Choice *) ((u32) table->mChoices1 + (u32) data);
        table->mChoices2  = (GroupChoice *) ((u32) table->mChoices2 + (u32) data);
    }
}

void cThinkData::Free() {
    for (s32 i = 0; i < 17; ++i) {
        mCharacterBuffers[i].Free();
        mCharacters[i] = NULL;
    }
    mEnemyBuffer.Free();
    mEnemies = NULL;
    for (s32 i = 0; i < 17; ++i) {
        mCharacterCounts[i] = 0;
    }
    mEnemyCount = 0;
}

s32 cThinkData::func_02084a50(u8 job, u8 index) {
    s8 result = -1;
    u8 count  = mCharacters[job][index].mCounts[1];
    for (s32 i = 0; i < count; ++i) {
        Choice *choice = &mCharacters[job][index].mChoices1[i];
        s32 roll       = RandomRangeInclusive(0, 100);
        if (roll <= choice->mChance) {
            result = (s8) choice->mValue;
            break;
        }
    }
    return result;
}

s32 cThinkData::func_02084aa8(u8 job, u8 index, bool adjust) {
    s8 result = -1;
    u8 count  = mCharacters[job][index].mCounts[2];
    for (s32 i = 0; i < count; ++i) {
        Choice *choice = &mCharacters[job][index].mChoices2[i];
        s32 roll       = RandomRangeInclusive(0, 100);
        u8 chance      = choice->mChance;
        if (adjust) {
            if (choice->mValue == 1) {
                chance += 10;
            }
            if (choice->mValue == 0 && i < count - 1) {
                chance -= 10;
            }
        }
        if (roll <= chance) {
            result = (s8) choice->mValue;
            break;
        }
    }
    return result;
}

s32 cThinkData::func_02084b28(u8 job, u8 index, u8 group) {
    s8 result = -1;
    u8 count  = mCharacters[job][index].mCounts[3];
    for (s32 i = 0; i < count; ++i) {
        GroupChoice *choice = &mCharacters[job][index].mChoices3[i];
        s32 roll            = RandomRangeInclusive(0, 100);
        if (roll <= choice->mChance[group]) {
            result = (s8) choice->mValue;
            break;
        }
    }
    return result;
}

s32 cThinkData::func_02084b84(s32 index, bool secondHalf) {
    s8 result = -1;
    u8 count  = mEnemies[index].mCounts[3];
    s32 start = 0;
    if (secondHalf) {
        start = count / 2;
    }
    for (s32 i = start; i < count; ++i) {
        Choice *choice = &mEnemies[index].mChoices3[i];
        s32 roll       = RandomRangeInclusive(0, 100);
        if (roll <= choice->mChance) {
            result = (s8) choice->mValue;
            break;
        }
    }
    return result;
}

s32 cThinkData::func_02084be0(s32 index, bool secondHalf) {
    s8 result = -1;
    u8 count  = mEnemies[index].mCounts[1];
    s32 start = 0;
    if (secondHalf) {
        start = count / 2;
    }
    for (s32 i = start; i < count; ++i) {
        Choice *choice = &mEnemies[index].mChoices1[i];
        s32 roll       = RandomRangeInclusive(0, 100);
        if (roll <= choice->mChance) {
            result = (s8) choice->mValue;
            break;
        }
    }
    return result;
}

s32 cThinkData::func_02084c3c(s32 index, bool secondHalf) {
    s8 result = -1;
    u8 count  = mEnemies[index].mCounts[2];
    for (s32 i = 0; i < count; ++i) {
        GroupChoice *choice = &mEnemies[index].mChoices2[i];
        s32 roll            = RandomRangeInclusive(0, 100);
        if (roll <= choice->mChance[0]) {
            result = (s8) choice->mValue;
            break;
        }
    }
    return result;
}
