#pragma once

#include "Item/cItemBase.hpp"

enum EquipSlot {
    SLOT_RIGHT_HAND,
    SLOT_LEFT_HAND,
    SLOT_HELMET,
    SLOT_ARMOR,
    SLOT_CLOAK,
    SLOT_SHOES,
    SLOT_ACCESSORY_1,
    SLOT_ACCESSORY_2,
    SLOT_ARROW
};

bool InRange(s32 value, s32 low, s32 high);

struct Equipment {
    /* 00 */ u8 mType;
    /* 01 */ u8 mId;
    /* 02 */ u8 mRefine;
    /* 03 */ u8 mCards[4];
    /* 07 */

    void Init(ItemType type, s32 id);
    bool AddCard(s32 id);
    s32 CountCards();
    bool HasEmptySlot();
};

struct EquipmentSet {
    /* 00 */ Equipment mItems[8];
    /* 38 */

    s32 Count();
};
