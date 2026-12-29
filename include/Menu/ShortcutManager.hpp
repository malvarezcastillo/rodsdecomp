#pragma once

#include "types.h"

class ShortcutManager {
public:
    struct Slot {
        /* 00 */ s32 mType;
        /* 04 */ u8 mId;
        /* 08 */ s32 mUnk_08;
        /* 0C */ u8 mUnk_0C;
        /* 10 */
    };

    /* 00 */ Slot mSlots[3][4];
    /* C0 ... */

    static ShortcutManager *GetInstance();
    bool Find(u8 *page, u8 *slot, s32 type, s32 id);
    void Clear(u8 page, u8 slot);
};
