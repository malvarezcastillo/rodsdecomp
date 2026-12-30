#pragma once

#include "Character/cCharacterManager.hpp"
#include "Character/cUnit.hpp"
#include "Quest/cQuestInfo.hpp"

class cGuildManager {
public:
    struct Recruit {
        /* 000 */ CharacterAppearance mAppearance;
        /* 028 */ UnitStats mStats;
        /* 06C */ UnitSettings mSettings;
        /* 0A8 */ cChrAbility mAbilities;
        /* 0C4 */ Ability mSkills[26];
        /* 1FC */ s32 mPerson;
        /* 200 */
        Recruit();
        ~Recruit();
    };

    /* 0000 (vtable) */
    /* 0004 */ s32 mKafra;
    /* 0008 */ u32 mRank;
    /* 000C */ u32 mFame;
    /* 0010 */ s16 mMainQuestId;
    /* 0012 */ s16 mQuestId;
    /* 0014 */ s16 mQuestTown;
    /* 0016 */ s16 mClearQuestCount;
    /* 0018 */ char mQuestScript[64];
    /* 0058 */ s8 mOrderAble[8];
    /* 0060 */ char mName[32];
    /* 0080 */ u8 mUnk_80[32];
    /* 00A0 */ Recruit mRecruits[9];
    /* 12A0 */ s32 mOrder[9];
    /* 12C4 */

    cGuildManager();
    virtual ~cGuildManager();
    static cGuildManager *GetInstance();
    s32 GetKafra() const {
        return mKafra;
    }
    void Init();
    void ResetOrder();
    s32 AddFame(s32 amount);
    void SubtractFame(u32 amount);
    s32 GetMemberLimit(u8 *tier);
    s32 GetQuestResult();
    void UpdateOrderAble(s16 town);
    void StartQuestClearDemo();
    void FindQuest(cQuestInfo::Quest *out, s16 town, s16 id);
    void GenerateRecruits(s32 level);
    void ReplaceRecruit(s32 level, s32 index);
};
