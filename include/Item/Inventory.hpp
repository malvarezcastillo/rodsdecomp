#pragma once

#include "Item/cItemBase.hpp"

class Inventory {
public:
    /* 00 */ s32 mZeny;
    /* 04 ... */

    static Inventory *GetInstance();
    void AddMoney(s32 amount);
    void SubtractMoney(u32 amount);
    void SetMoney(s32 amount);
    s32 CheckItemAdd(ItemType type, s32 id, s32 quantity, s32 *available, s32 storage);
    s32 GetCardQuantity(s32 id);
    void BreakEquipment(s32 unit, EquipSlot slot);
    bool CanUnequipAll(s32 unit);
    void CopyEquipment(s32 src, s32 dst);
    void func_02094860(s32 unit, s32 arg);
    void func_020947bc(s32 unit);
    bool GetEquippedItem(s32 unit, EquipSlot slot, ItemType *type, s32 *id);
    bool AddItem(ItemType type, s32 id, s32 quantity, bool notify, bool arg);
    bool AddEquipment(ItemType type, s32 id, bool notify);
    bool AddCard(s32 id, s32 quantity, bool notify);
    bool GetEquipment(s32 storage, s32 index, ItemType *type, s32 *id);
    s32 GetEquipmentCard(s32 storage, s32 index, s32 slot);
    bool HasEmptySlot(s32 storage, s32 index);
    s32 FindEquipment(s32 storage, s32 slot, s32 index, bool arg, bool arg2);
    bool HasEmptyEquippedSlot(s32 character, s32 slot);
    s32 GetEquippedCard(s32 character, s32 slot, s32 index);
    s32 GetEquipmentNameId(ItemType type, s32 id);
    u32 GetCardSlotCount(ItemType type, s32 id);
    s32 GetQuantity(ItemType type, s32 id, s32 storage);
    bool RemoveItem(ItemType type, s32 id, s32 count, s32 storage);
};
