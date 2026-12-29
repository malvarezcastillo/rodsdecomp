#pragma once

#include "System/cBuffer.hpp"

class cThinkData {
public:
    struct Choice {
        /* 00 */ u8 mValue;
        /* 01 */ u8 mChance;
        /* 02 */
    };

    struct GroupChoice {
        /* 00 */ u8 mValue;
        /* 01 */ u8 mChance[5];
        /* 06 */
    };

    struct Rule {
        /* 00 */ u8 mTarget;
        /* 01 */ u8 mLimit;
        /* 02 */ u8 mAction;
        /* 03 */ u8 mSkill;
        /* 04 */
    };

    struct CharacterTable {
        /* 00 */ u8 mCounts[4];
        /* 04 */ Rule *mRules;
        /* 08 */ Choice *mChoices1;
        /* 0C */ Choice *mChoices2;
        /* 10 */ GroupChoice *mChoices3;
        /* 14 */
    };

    struct EnemyTable {
        /* 00 */ u8 mCounts[4];
        /* 04 */ Choice *mChoices3;
        /* 08 */ Rule *mRules;
        /* 0C */ Choice *mChoices1;
        /* 10 */ GroupChoice *mChoices2;
        /* 14 */
    };

    /* 000 (vtable) */
    /* 004 */ EnemyTable *mEnemies;
    /* 008 */ CharacterTable *mCharacters[17];
    /* 04C */ s32 mEnemyCount;
    /* 050 */ s32 mCharacterCounts[17];
    /* 094 */ cBuffer mCharacterBuffers[17];
    /* 160 */ cBuffer mEnemyBuffer;
    /* 16C */

    cThinkData();
    virtual ~cThinkData();
    static cThinkData *GetInstance();
    void LoadCharacters(const char *file, s32 job);
    void LoadEnemies(const char *file);
    void Free();
    s32 func_02084a50(u8 job, u8 index);
    s32 func_02084aa8(u8 job, u8 index, bool adjust);
    s32 func_02084b28(u8 job, u8 index, u8 group);
    s32 func_02084b84(s32 index, bool secondHalf);
    s32 func_02084be0(s32 index, bool secondHalf);
    s32 func_02084c3c(s32 index, bool secondHalf);
};
