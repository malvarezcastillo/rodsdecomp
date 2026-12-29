#pragma once

#include "types.h"

class ShortcutManager {
public:
    struct Slot {
        /* 00 */ s32 mType;
        /* 04 */ u8 mId;
        /* 05 */ u8 mCount;
        /* 08 */ s32 mUnk_08;
        /* 0C */ u8 mUnk_0C;
        /* 10 */
    };

    /* 00 */ Slot mSlots[3][4];
    /* C0 */ u8 mCurrentPage;
    /* C1 */ u8 mUnk_C1[0xB];
    /* CC */

    static ShortcutManager *GetInstance();
    Slot *GetSlot(u8 page, u8 slot);
    u8 GetCurrentPage();
    s32 GetType(u8 page, u8 slot);
    u8 GetCount(u8 page, u8 slot) const {
        return mSlots[page][slot].mCount;
    }
    bool Find(u8 *page, u8 *slot, s32 type, s32 id);
    void Clear(u8 page, u8 slot);
};
