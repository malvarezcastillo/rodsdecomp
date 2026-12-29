#pragma once

#include "Item/Equipment.hpp"

struct ItemStack {
    /* 00 */ u8 mId;
    /* 01 */ u8 mQuantity;
    /* 02 */

    void Add(s32 count, s32 limit);
    bool Remove(u32 count);
};
struct CardStack {
    /* 00 */ u8 mId;
    /* 01 */ u8 mQuantity;
    /* 02 */

    CardStack() :
        mId(0xff),
        mQuantity(0) {}
    void Add(s32 count, s32 limit);
    bool Remove(u32 count);
};

struct InventoryEntry {
    enum Group {
        CONSUMPTION,
        SUNDRIES,
        EQUIPMENT,
        CARD,
        EVENT,
        EMPTY
    };
    /* 00 */ u8 mGroup;
    /* 01 */ union {
        ItemStack mStack;
        Equipment mEquipment;
    };
    /* 08 */
    InventoryEntry() :
        mGroup(EMPTY) {}
    void Init(ItemType type, s32 id);
    void Add(s32 count, s32 limit) {
        if (mGroup != EQUIPMENT) {
            mStack.Add(count, limit);
        }
    }
    bool Remove(u32 count) {
        if (mGroup == EQUIPMENT) {
            return true;
        }
        return mStack.Remove(count);
    }

    bool After(Group group, ItemType type, s32 id) const {
        if (mGroup > group) {
            return true;
        }
        if (mGroup < group) {
            return false;
        }
        if (mGroup == EQUIPMENT) {
            if (mEquipment.mType > type) {
                return true;
            }
            if (mEquipment.mType < type) {
                return false;
            }
            return mEquipment.mId > id;
        }
        return mStack.mId > id;
    }
    bool Before(Group group, ItemType type, s32 id) const {
        if (mGroup < group) {
            return true;
        }
        if (mGroup > group) {
            return false;
        }
        if (mGroup == EQUIPMENT) {
            if (mEquipment.mType < type) {
                return true;
            }
            if (mEquipment.mType > type) {
                return false;
            }
            return mEquipment.mId < id;
        }
        return mStack.mId < id;
    }
    bool Matches(Group group, ItemType type, s32 id) const {
        if (mGroup != group) {
            return false;
        }
        if (mGroup == EQUIPMENT) {
            if (mEquipment.mType != type) {
                return false;
            }
            if (mEquipment.mId != id) {
                return false;
            }
        } else if (mStack.mId != id) {
            return false;
        }
        return true;
    }
};

class Inventory {
public:
    /* 000 */ u32 mZeny;
    /* 004 */ s32 mStackLimit;
    /* 008 */ InventoryEntry mItems[100];
    /* 328 */ InventoryEntry mStorage[200];
    /* 968 */ EquipmentSet mEquipment[19];
    /* D90 */ CardStack mCards[66];
    /* E14 */ u8 mEventItems[10];
    /* E1E */ u8 mCounts[5];
    /* E23 */ u8 mStorageCounts[3];
    /* E26 */ u8 mRefineIndex;
    /* E28 */

    bool IsFull(s32 carried) const {
        return carried ? ItemCount() >= 100 : StorageCount() >= 200;
    }
    s32 StackLimit(s32 carried) const {
        return carried ? mStackLimit : 99;
    }
    s32 ItemCount() const {
        return mCounts[0] + mCounts[1] + mCounts[2];
    }
    s32 StorageCount() const {
        return mStorageCounts[0] + mStorageCounts[1] + mStorageCounts[2];
    }

    Inventory();
    static void Create();
    /* 004 ... */

    static Inventory *GetInstance();
    void Init(bool arg);
    void AddMoney(s32 amount);
    void SubtractMoney(u32 amount);
    void SetMoney(s32 amount);
    void IncrementCount(ItemType type);
    void DecrementCount(ItemType type);
    void IncrementStorageCount(ItemType type);
    void DecrementStorageCount(ItemType type);
    s32 GetStartIndex(s32 carried, ItemType type);
    void GetItems(s32 carried, InventoryEntry **items, s32 *count);
    bool FitsSlot(ItemType type, s32 slot, bool dualWield, bool arrow);
    s32 GetCount(ItemType type, s32 carried);
    s32 CheckItemAdd(ItemType type, s32 id, s32 quantity, s32 *excess, s32 carried);
    s32 MovableQuantity(s32 carried, ItemType type, s32 index, s32 *outId, s32 *outCount);
    bool AddItem(ItemType type, s32 id, s32 quantity, bool notify, s32 carried);
    bool RemoveAt(ItemType type, s32 index, s32 quantity, s32 carried);
    bool RemoveItem(ItemType type, s32 id, s32 quantity, s32 carried);
    bool MoveItem(s32 carried, ItemType type, s32 index, s32 requested);
    s32 GetItemId(ItemType type, s32 index, s32 carried);
    s32 GetItemCount(ItemType type, s32 index, s32 carried);
    s32 GetQuantity(ItemType type, s32 id, s32 carried);
    s32 GetNameId(ItemType type, s32 id);
    s32 GetPrice(ItemType type, s32 id);
    s32 GetSellPrice(ItemType type, s32 id);
    s32 GetMaxQuantity(ItemType type, s32 id, s32 carried);
    s32 GetConsumptionEffect(s32 id);
    s32 GetConsumptionType(s32 id);
    bool UseItem(s32 slot, u32 rate, s32 id, bool show, s32 *hp, s32 *sp);
    InventoryEntry *GetEquipmentEntry(s32 carried, s32 index);
    bool AddEquipment(ItemType type, s32 id, bool notify);
    bool AddEquipment(const Equipment *equipment, s32 carried);
    bool RemoveEquipment(s32 carried, s32 index);
    bool MoveEquipment(s32 carried, s32 index);
    s32 CountEquipment(s32 carried, s32 slot, bool dualWield, bool arrow);
    bool CanEquipType(s32 slot, s32 job, ItemType type, s32 id, bool arrow);
    bool CanEquip(s32 unit, s32 slot, s32 job, ItemType type, s32 id);
    bool Equip(s32 unit, EquipSlot slot, s32 job, s32 index);
    bool Equip(s32 unit, s32 slot, s32 job, const Equipment *equipment);
    void CopyToLeader(s32 src);
    void CopyEquipmentSet(s32 dst, s32 src);
    void CopyEquipment(s32 src, s32 dst);
    void TransferEquipment(s32 unit, s32 dst);
    void ClearEquipment(s32 unit);
    bool Unequip(s32 unit, s32 slot);
    Equipment *GetEquipmentData(s32 carried, s32 index);
    bool GetEquipment(s32 carried, s32 index, ItemType *type, s32 *id);
    s32 GetRefine(s32 carried, s32 index);
    s32 GetEquipmentSlotCount(s32 carried, s32 index);
    s32 GetEquipmentCard(s32 carried, s32 index, s32 slot);
    s32 CountEquipmentCards(s32 carried, s32 index);
    bool HasEmptySlot(s32 carried, s32 index);
    s32 FindEquipment(s32 carried, s32 slot, s32 index, bool dualWield, bool arrow);
    Equipment *GetEquippedData(s32 unit, s32 slot);
    bool AddCard(s32 id, s32 quantity, bool notify);
    s32 GetItemCount(ItemType type, s32 storage);
    s32 GetItemId(ItemType type, s32 index, s32 storage);
    s32 GetQuantityAt(ItemType type, s32 index, s32 storage);
    s32 GetMaxQuantity(ItemType type, s32 id, s32 storage);
    bool GetEquipment(s32 storage, s32 index, ItemType *type, s32 *id);
    s32 GetEquipmentCard(s32 storage, s32 index, s32 slot);
    bool HasEmptySlot(s32 storage, s32 index);
    s32 FindEquipment(s32 storage, s32 slot, s32 index, bool arg, bool arg2);
    void func_02094860(s32 unit, s32 arg);
    bool GetEquippedItem(s32 unit, EquipSlot slot, ItemType *type, s32 *id);
    s32 GetEquippedRefine(s32 unit, s32 slot);
    bool HasEmptyEquippedSlot(s32 unit, s32 slot);
    s32 GetEquippedCard(s32 unit, s32 slot, s32 index);
    s32 CountEquippedCards(s32 unit, s32 slot);
    bool InsertEquippedCard(s32 unit, s32 slot, s32 index);
    s32 GetRefineCost(s32 unit, s32 slot);
    bool Refine(s32 smith, s32 unit, s32 slot);
    void BreakEquipment(s32 unit, EquipSlot slot);
    bool CanUnequipAll(s32 unit);
    bool HasArrows(s32 unit);
    void UpdateStackLimit();
    s32 UnitStackLimit(s32 unit);
    const char *GetItemName(ItemType type, s32 id);
    s32 GetEquipmentNameId(ItemType type, s32 id);
    u32 GetCardSlotCount(ItemType type, s32 id);
    bool AddEventItem(s32 id, bool notify);
    bool RemoveEventItem(s32 id);
    bool HasEventItem(s32 id);
    s32 ListEventItems(s32 *ids);
    bool FindCard(s32 id, s32 *index);
    void InsertCard(s32 index, s32 id);
    void EraseCard(s32 index);
    bool AddCard(s32 id, s32 quantity, bool notify);
    bool RemoveCard(s32 index, s32 quantity);
    s32 GetCardId(s32 index);
    s32 GetCardCount(s32 index);
    s32 GetCardIndex(s32 id);
    s32 GetCardQuantity(s32 id);
    bool InsertStoredCard(s32 cardIndex, s32 itemIndex);
    s32 ListCompatibleCards(ItemType type, s32 *indices);
    bool func_020947bc(s32 unit);
    void ClearInactiveBonuses();
    bool func_02094860(s32 unit, EquipmentSet *equipment);
    void AddBonuses(s32 index, s32 bonus);
    s32 GetEquipmentBonus(s32 unit, s32 type, bool preview);
    s32 RecoveryAmount(s32 rate, s32 id);
    void GetBonusValues(s32 bonus, s16 *values);
};
