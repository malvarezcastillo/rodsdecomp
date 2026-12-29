#pragma once

#include "types.h"

class cGuildManager {
public:
    /* 00 (vtable) */
    /* 04 */ s32 mUnk_04;
    /* 08 */ u32 mRank;
    /* 0C */ u32 mFame;
    /* 10 */ u8 mUnk_10[6];
    /* 16 */ s16 mUnk_16;
    /* 18 */ u8 mUnk_18[0x48];
    /* 60 */ char mName[32];
    /* 80 ... */

    virtual ~cGuildManager();

    static cGuildManager *GetInstance();
    void AddFame(s32 points);
    s32 GetMemberLimit(u8 *level);
};
