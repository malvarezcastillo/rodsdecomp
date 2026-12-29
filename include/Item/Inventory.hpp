#pragma once

#include "Item/cItemBase.hpp"

class Inventory {
public:
    static Inventory *GetInstance();
    bool AddItem(ItemType type, s32 id, s32 quantity, bool notify, bool arg);
    bool AddEquipment(ItemType type, s32 id, bool notify);
    bool AddCard(s32 id, s32 quantity, bool notify);
    bool GetEquipment(s32 storage, s32 index, ItemType *type, s32 *id);
    s32 GetEquipmentCard(s32 storage, s32 index, s32 slot);
    bool HasEmptySlot(s32 storage, s32 index);
    s32 FindEquipment(s32 storage, s32 slot, s32 index, bool arg, bool arg2);
    void func_02094860(s32 unit, s32 arg);
    bool GetEquippedItem(s32 unit, EquipSlot slot, ItemType *type, s32 *id);
    bool HasEmptyEquippedSlot(s32 character, s32 slot);
    s32 GetEquippedCard(s32 character, s32 slot, s32 index);
    s32 GetEquipmentNameId(ItemType type, s32 id);
    u32 GetCardSlotCount(ItemType type, s32 id);
    s32 GetQuantity(ItemType type, s32 id, s32 storage);
    bool RemoveItem(ItemType type, s32 id, s32 count, s32 storage);
};
