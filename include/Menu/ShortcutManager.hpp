#pragma once

#include "types.h"

class ShortcutManager {
public:
    struct Slot {
        /* 00 */ s32 mType;
        /* 04 */ u8 mId;
        /* 05 */ u8 mCount;
        /* 08 */ fx32 mCooldown;
        /* 0C */ u8 mUsable;
        /* 10 */
    };

    /* 00 */ Slot mSlots[3][4];
    /* C0 */ u8 mCurrentPage;
    /* C1 */ u8 mCurrentSlot;
    /* C2 */ u8 mUnk_C2[2];
    /* C4 */ fx32 mSkillDelay;
    /* C8 */ u8 mUnk_C8[4];
    /* CC */

    ShortcutManager();
    static ShortcutManager *GetInstance();
    void Reset();
    void Set(u8 page, u8 slot, s32 type, u8 id, u8 level, fx32 cooldown, u8 usable);
    Slot *GetSlot(u8 page, u8 slot);
    void SetPage(u8 page);
    u8 GetCurrentPage();
    void SetSlot(u8 slot);
    u8 GetCurrentSlot();
    s32 GetType();
    s32 GetType(u8 slot);
    s32 GetType(u8 page, u8 slot);
    u8 GetId();
    u8 GetId(u8 slot);
    u8 GetId(u8 page, u8 slot);
    u8 GetCount(u8 slot);
    u8 GetCount(u8 page, u8 slot) const {
        return mSlots[page][slot].mCount;
    }
    u8 IsUsable(u8 slot);
    u8 NextPage();
    void Update();
    bool Find(u8 *page, u8 *slot, s32 type, s32 id);
    void Clear();
    void Clear(u8 page, u8 slot);
    void ClearType(s32 type);
};
