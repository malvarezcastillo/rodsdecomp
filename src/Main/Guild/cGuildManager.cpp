#include "Guild/cGuildManager.hpp"
#include "Character/cChrParam.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CAdvScript.hpp"
#include "Script/CFlag.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"

#include <stdio.h>
#include <string.h>

#pragma thumb on

static cGuildManager *sInstance;
static s16 sNameCount = 1;
// These strings are UTF-8 in the game data.
static const char *sNames[] = {
    "\xe3\x82\xac\xe3\x83\xbc\xe3\x83\x87\xe3\x82\xa3",
    "Garde",
    "\xea\xb0\x80\xeb\x94\x94",
    NULL,
};
static const s32 sMemberLimits[] = {0, 2, 5, 11};

cGuildManager::Recruit::Recruit() {}

cGuildManager::Recruit::~Recruit() {}

cGuildManager::cGuildManager() {
    ResetOrder();
}

cGuildManager::~cGuildManager() {}

cGuildManager *cGuildManager::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) cGuildManager();
    }
    return sInstance;
}

void cGuildManager::Init() {
    mKafra           = 0;
    mRank            = 0;
    mFame            = 0;
    mMainQuestId     = 0;
    mQuestId         = -1;
    mQuestTown       = -1;
    mClearQuestCount = 0;
    for (s32 i = 0; i < 8; ++i) {
        mOrderAble[i] = -1;
    }
    strcpy(mName, sNames[sNameCount * data_020ddb30->mLanguage]);
    const char *empty = "";
    strcpy(mUnk_18, empty);
    GenerateRecruits(1);
}

void cGuildManager::ResetOrder() {
    for (s32 i = 0; i < 9; ++i) {
        mOrder[i] = i;
    }
}

s32 cGuildManager::AddFame(s32 amount) {
    s16 *thresholds;
    s32 i;
    s32 base;
    s32 last;
    s32 count;
    if (data_020ddb30->mProgress <= 418) {
        thresholds = &cChrParam::GetInstance()->mFameThresholds[0];
        count      = 5;
        base       = 0;
    } else if (data_020ddb30->mProgress <= 507) {
        thresholds = &cChrParam::GetInstance()->mFameThresholds[5];
        count      = 4;
        base       = 5;
        if (mRank < base) {
            mRank = base;
        }
    } else {
        thresholds = &cChrParam::GetInstance()->mFameThresholds[9];
        count      = 8;
        base       = 9;
        if (mRank < base) {
            mRank = base;
        }
    }
    mFame += amount;
    i = 0;
    if (count > 0) {
        last = count - 1;
        do {
            if (thresholds[i] <= mFame) {
                if (i == last) {
                    mFame = thresholds[i];
                } else if (base <= mRank) {
                    mRank = base + 1;
                }
            }
            ++i;
            ++base;
        } while (i < count);
    }
    return 0;
}

void cGuildManager::SubtractFame(u32 amount) {
    if (mFame <= amount) {
        mFame = 0;
    } else {
        mFame -= amount;
    }
}

s32 cGuildManager::GetMemberLimit(u8 *tier) {
    s32 index = 0;
    if (data_020ddb30->mProgress >= 500) {
        index = 1;
        if (data_020ddb30->mFlags->Test(0x795)) {
            index = 2;
        }
        if (data_020ddb30->mFlags->Test(0x1a6)) {
            index = 3;
        }
    }
    if (tier) {
        *tier = index;
    }
    return sMemberLimits[index];
}

s32 cGuildManager::GetQuestResult() {
    if (mQuestId == -1) {
        return -1;
    }
    cQuestInfo::Quest quest;
    FindQuest(&quest, mQuestTown, mQuestId);
    if (quest.mFlags[2] && data_020ddb30->mFlags->Test(quest.mFlags[2])) {
        return 1;
    }
    return -1;
}

void cGuildManager::UpdateOrderAble(s16 town) {
    // The original leaves list uninitialized for town IDs outside the switch.
    s32 i, list;
    bool unlocked;
    s32 pages;
    s32 count      = 0;
    bool available = false, pending = false;
    s32 page;
    switch (town) {
        case 0:
            list  = 2;
            count = 6;
            break;
        case 1:
            list  = 3;
            count = 6;
            break;
        case 2:
            list  = 4;
            count = 6;
            break;
        case 3:
            list  = 5;
            count = 6;
            break;
        case 4:
            list  = 6;
            count = 6;
            break;
        case -1:
        case 5:
        case 8:
            return;
    }
    pages = (count - 1) / 6 + 1;
    for (page = 0; page < pages; ++page) {
        cQuestInfo::GetInstance()->Load(page, (s16) list);
        for (i = 0; i < 6; ++i) {
            cQuestInfo::Quest quest = *cQuestInfo::GetInstance()->GetQuest(i);
            unlocked                = true;
            if (!quest.mId) {
                break;
            }
            if (quest.mProgress <= data_020ddb30->mProgress) {
                if (quest.mBeforeClear != -1 && !data_020ddb30->mFlags->Test(quest.mBeforeClear)) {
                    unlocked = false;
                }
                if (unlocked && cQuestInfo::GetInstance()->GetState(quest.mId, true)) {
                    available = true;
                }
                if (quest.mMode == 1) {
                    pending = true;
                }
                if (quest.mFlags[3] && !data_020ddb30->mFlags->Test(quest.mFlags[3])) {
                    pending = true;
                }
            }
        }
    }

    if (pending) {
        if (available) {
            mOrderAble[town] = 2;
        } else {
            mOrderAble[town] = 1;
        }
    } else {
        mOrderAble[town] = -1;
    }
}

void cGuildManager::StartQuestClearDemo() {
    cQuestInfo::Quest quest;
    FindQuest(&quest, mQuestTown, mQuestId);
    char path[64];
    sprintf(path, "%s", quest.mFile);
    CAdvScript *script = CAdvManager::GetInstance()->mScript;
    strcpy(script->mFile, path);
    script->mState = CAdvScript::CHANGE_SCRIPT;
}

// Fake match: the original keeps both page count comparisons even with a limit of one.
#pragma push
#pragma opt_propagation off
void cGuildManager::FindQuest(cQuestInfo::Quest *out, s16 town, s16 id) {
    if (!out) {
        return;
    }
    // The switch has no default for other town IDs in the original.
    s32 list;
    switch (town) {
        case 0:
            list = 2;
            break;
        case 1:
            list = 3;
            break;
        case 2:
            list = 4;
            break;
        case 3:
            list = 5;
            break;
        case 4:
            list = 6;
            break;
        case -1:
        case 5:
        case 8:
            return;
    }

    s32 pages = 1;
    s32 page  = 0;
    if (pages <= 0) {
        return;
    }
    do {
        cQuestInfo::GetInstance()->Load(page, (s16) list);
        s32 i = 0;
        do {
            u32 row                 = i;
            cQuestInfo::Quest quest = cQuestInfo::GetInstance()->mQuests[row];
            if (quest.mId == id) {
                out->mId            = quest.mId;
                out->mType          = quest.mType;
                out->mClient        = quest.mClient;
                out->mPayMode       = quest.mPayMode;
                out->mPayValues[0]  = quest.mPayValues[0];
                out->mPayValues[1]  = quest.mPayValues[1];
                out->mPayValues[2]  = quest.mPayValues[2];
                out->mPayValues[3]  = quest.mPayValues[3];
                out->mMode          = quest.mMode;
                out->mProgress      = quest.mProgress;
                out->mBeforeClear   = quest.mBeforeClear;
                out->mFlags[0]      = quest.mFlags[0];
                out->mFlags[1]      = quest.mFlags[1];
                out->mFlags[2]      = quest.mFlags[2];
                out->mFlags[3]      = quest.mFlags[3];
                out->mFameValues[0] = quest.mFameValues[0];
                out->mFameValues[1] = quest.mFameValues[1];
                strcpy(out->mFile, quest.mFile);
                return;
            }
        } while (++i < 6);
    } while (++page < pages);
}

#pragma pop

void cGuildManager::GenerateRecruits(s32 level) {
    if (level >= 30) {
        level = 30;
    }
    Recruit *recruit = mRecruits;
    for (s32 i = 0; i < 9; ++i, ++recruit) {
        data_020ddb08->GenerateRecruit(&recruit->mAppearance, &recruit->mStats, &recruit->mSettings, &recruit->mAbilities,
                                       recruit->mSkills, &recruit->mUnk_1FC, level);
    }
    ResetOrder();
}

void cGuildManager::ReplaceRecruit(s32 level, s32 index) {
    s32 id = mOrder[index];
    for (s32 i = index + 1; i < 9; ++i) {
        mOrder[i - 1] = mOrder[i];
    }
    mOrder[8] = id;
    if (level >= 30) {
        level = 30;
    }
    Recruit *recruit = &mRecruits[id];
    data_020ddb08->GenerateRecruit(&recruit->mAppearance, &recruit->mStats, &recruit->mSettings, &recruit->mAbilities,
                                   recruit->mSkills, &recruit->mUnk_1FC, level);
}
