#include "Skill/cSkillDatabase.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/cBuffer.hpp"

#include <stdio.h>
#include <string.h>

#pragma thumb on

static cSkillDatabase *sInstance;

cSkillDatabase::cSkillDatabase() {
    mNames  = NULL;
    mSkills = NULL;
}

cSkillDatabase::~cSkillDatabase() {
    if (mNames != NULL) {
        delete[] mNames;
        mNames = NULL;
    }
    if (mSkills != NULL) {
        delete[] mSkills;
        mSkills = NULL;
    }
}

cSkillDatabase *cSkillDatabase::GetInstance() {
    if (sInstance == NULL) {
        sInstance = new(0, NULL, 0) cSkillDatabase();
    }
    return sInstance;
}

void cSkillDatabase::Load() {
    char path[64];
    sprintf(path, "/script/dbs/skill%s.ldb", data_020ddb30->GetLanguageSuffix(data_020ddb30->mLanguage));
    cBuffer buffer(0);
    buffer.Load(path, 0);

    u8 *src = buffer.mData;
    u32 nameSize;
    memcpy(&nameSize, src, sizeof(nameSize));
    src += sizeof(nameSize);
    mNames = new(0, NULL, 0) char[nameSize];
    memcpy(mNames, src, nameSize);
    src += nameSize;
    memcpy(&mCount, src, sizeof(mCount));
    src += sizeof(mCount);

    mSkills = new(0, NULL, 0) cSkillData[mCount];
    for (s32 i = 0; i < mCount; ++i) {
        cSkillData *skill = &mSkills[i];
        // Database records omit the vtable pointer.
        memcpy(&skill->mName, src, sizeof(cSkillData) - sizeof(void *));
        skill->ResolveName(mNames);
        src += sizeof(cSkillData) - sizeof(void *);
    }
    buffer.Free();
}
