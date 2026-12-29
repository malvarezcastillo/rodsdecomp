#pragma once

#include "types.h"

class cQuestInfo {
public:
    struct Quest {
        /* 00 */ s32 mId;
        /* 04 */ s32 mType;
        /* 08 */ s32 mClient;
        /* 0C */ s32 mPayMode;
        /* 10 */ s32 mPayValues[4];
        /* 20 */ s32 mMode;
        /* 24 */ s32 mProgress;
        /* 28 */ s32 mBeforeClear;
        /* 2C */ s32 mFlags[4];
        /* 3C */ s32 mFameValues[2];
        /* 44 */ char mFile[64];
        /* 84 */
    };

    /* 000 (vtable) */
    /* 004 */ Quest mQuests[6];
    /* 31C */ u8 mStates[100];
    /* 380 */

    cQuestInfo();
    virtual ~cQuestInfo();

    static cQuestInfo *GetInstance();
    void Init();
    void Load(s32 page, s16 list);
    void func_020a3220();
    Quest *GetQuest(u32 row) {
        return &mQuests[row];
    }
    u8 GetState(s32 quest, bool byId);
    void SetState(s32 quest, u8 state, bool byId);
};
