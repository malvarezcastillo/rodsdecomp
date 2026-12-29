#pragma once

#include "Item/cItemBase.hpp"

class Inventory {
public:
    static Inventory *GetInstance();
    bool AddItem(ItemType type, s32 id, s32 quantity, bool notify, bool arg);
    bool AddEquipment(ItemType type, s32 id, bool notify);
    bool AddCard(s32 id, s32 quantity, bool notify);
    s32 GetQuantity(ItemType type, s32 id, s32 storage);
    bool RemoveItem(ItemType type, s32 id, s32 count, s32 storage);
};
