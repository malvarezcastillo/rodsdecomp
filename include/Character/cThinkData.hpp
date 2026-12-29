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
        /* 08 */ Choice *mTargets;
        /* 0C */ Choice *mActions;
        /* 10 */ GroupChoice *mSkills;
        /* 14 */
    };

    struct EnemyTable {
        /* 00 */ u8 mCounts[4];
        /* 04 */ Choice *mTargets;
        /* 08 */ Rule *mRules;
        /* 0C */ Choice *mActions;
        /* 10 */ GroupChoice *mSkills;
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
    s8 ChooseTarget(u8 job, u8 index);
    s8 ChooseAction(u8 job, u8 index, bool adjust);
    s8 ChooseSkill(u8 job, u8 index, u8 group);
    s8 ChooseEnemyTarget(s32 index, bool secondHalf);
    s8 ChooseEnemyAction(s32 index, bool secondHalf);
    s8 ChooseEnemySkill(s32 index, bool secondHalf);
};
