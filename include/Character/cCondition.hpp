#pragma once

#include "types.h"

class cCondition {
public:
    struct Entry;

    struct Effect {
        /* 00 */ s32 mUnk_00;
        /* 04 */ u8 mUnk_04;
        /* 08 */
    };

    /* 00 (vtable) */
    /* 04 */ Entry *mLists[2];
    /* 0C */ u8 mActive[53];
    /* 44 */ s32 mUnk_44;
    /* 48 */ u8 mUnk_48;
    /* 4C */ s32 mUnk_4C;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */ u16 mUnk_58;
    /* 5A */ u16 mUnk_5A;
    /* 5C */ u16 mUnk_5C;
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 mUnk_64;
    /* 68 */ Effect mEffects[4];
    /* 88 */

    cCondition();
    virtual ~cCondition();

    bool func_0208d23c(s32 id);
    void func_0208d284(s32 id);
    void Update(fx32 elapsed);
};
