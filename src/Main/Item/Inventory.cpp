#include "Item/Inventory.hpp"
#include "Character/cAction.hpp"
#include "Effect/EffectManager.hpp"
#include "Item/cItemDatabase.hpp"
#include "Map/FieldController.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/ShortcutManager.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Network/Network.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/Random.hpp"

#include <string.h>

#pragma thumb on

struct EquipmentBonus {
    /* 00 */ u16 mType;
    /* 02 */ s16 mAmount;
    /* 04 */
    EquipmentBonus() :
        mType(0),
        mAmount(0) {}
};
struct EquipmentBonuses {
    /* 000 */ u8 mUnit;
    /* 002 */ EquipmentBonus mEntries[66];
    /* 10A */
    EquipmentBonuses();
    void Clear();
    void Add(u16 type, s16 amount);
    s32 Get(u16 type);
};

static Inventory *sInstance;
static Equipment sEmptyEquipment;
static EquipmentSet sRecruitEquipment[4];
static EquipmentBonuses sBonuses[5];

static u8 sEventBits[8] = {1, 2, 4, 8, 16, 32, 64, 128};

struct ConsumptionEffect {
    /* 00 */ u16 mEffect;
    /* 02 */ u16 mBase;
    /* 04 */ u16 mRate;
    /* 06 */
};
struct RefineData {
    /* 00 */ u8 mRates[3][3];
    /* 0A */ u16 mCosts[3];
    /* 10 */
};
// Equipment counts match the records in the item database. The second byte gives the number of variants per name.
struct ItemRules {
    /* 00 */ u8 mRefineCycle[16];
    /* 10 */ struct {
        /* 00 */ u8 mCount;
        /* 01 */ u8 mVariants;
        /* 02 */
    } mTypes[22];
    /* 3C */
};
static const s8 sStackLimits[] = {30, 40, 50, 70, 99, 99, 99, 99};
static const ItemRules sRules  = {{0, 1, 2, 0, 0, 1, 0, 0, 0, 2, 0, 0, 1, 0, 1, 0},
                                  {{0, 0},  {0, 0},  {0, 0},  {145, 5}, {130, 5}, {65, 5}, {40, 5}, {65, 5},
                                   {25, 5}, {55, 5}, {80, 5}, {50, 5},  {65, 5},  {65, 5}, {60, 5}, {20, 1},
                                   {10, 2}, {62, 2}, {54, 2}, {16, 2},  {16, 2},  {50, 2}}};

static const InventoryEntry::Group sGroups[ITEM_TYPE_COUNT] = {
    InventoryEntry::CONSUMPTION, InventoryEntry::SUNDRIES,  InventoryEntry::CARD,      InventoryEntry::EQUIPMENT,
    InventoryEntry::EQUIPMENT,   InventoryEntry::EQUIPMENT, InventoryEntry::EQUIPMENT, InventoryEntry::EQUIPMENT,
    InventoryEntry::EQUIPMENT,   InventoryEntry::EQUIPMENT, InventoryEntry::EQUIPMENT, InventoryEntry::EQUIPMENT,
    InventoryEntry::EQUIPMENT,   InventoryEntry::EQUIPMENT, InventoryEntry::EQUIPMENT, InventoryEntry::EQUIPMENT,
    InventoryEntry::EQUIPMENT,   InventoryEntry::EQUIPMENT, InventoryEntry::EQUIPMENT, InventoryEntry::EQUIPMENT,
    InventoryEntry::EQUIPMENT,   InventoryEntry::EQUIPMENT, InventoryEntry::EVENT,
};

static const s32 sSlotTypes[ITEM_TYPE_COUNT] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 0,
};

static const ConsumptionEffect sConsumptionEffects[] = {
    {141, 20, 10}, {142, 50, 25}, {143, 100, 50},  {144, 20, 10}, {145, 0, 0}, {141, 80, 20}, {142, 200, 50}, {143, 350, 100},
    {144, 50, 25}, {145, 0, 0},   {155, 500, 100}, {156, 0, 0},   {157, 0, 0}, {103, 0, 0},   {159, 0, 0},    {158, 0, 0},
    {160, 0, 0},   {146, 0, 0},   {146, 0, 0},     {146, 0, 0},   {146, 0, 0}, {146, 0, 0},
};

static const RefineData sRefineData[] = {
    {{{95, 70, 55}, {80, 60, 40}, {60, 50, 40}}, {500, 800, 1000}},
    {{{90, 65, 50}, {75, 55, 35}, {55, 45, 30}}, {1500, 2000, 4000}},
    {{{85, 60, 45}, {70, 55, 30}, {50, 40, 30}}, {20000, 25000, 30000}},
    {{{80, 55, 40}, {65, 35, 25}, {45, 35, 25}}, {30000, 40000, 50000}},
    {{{80, 60, 40}, {95, 70, 55}, {60, 50, 40}}, {500, 800, 1000}},
    {{{75, 55, 35}, {90, 65, 50}, {55, 45, 35}}, {1500, 2000, 4000}},
    {{{70, 45, 25}, {85, 60, 45}, {50, 40, 30}}, {20000, 25000, 30000}},
    {{{65, 35, 25}, {80, 55, 40}, {45, 30, 25}}, {30000, 40000, 50000}},
    {{{50, 40, 35}, {50, 40, 35}, {90, 80, 65}}, {10000, 15000, 20000}},
};

static const s16 sEquipmentBonuses[][6] = {
    {0},
    {73, 6},
    {70, 2, 87, 2},
    {72, 2},
    {70, 3},
    {97, 10},
    {60, 10},
    {95, 25},
    {96, 10},
    {102, 2},
    {1, 10},
    {52, 10},
    {58, 10},
    {76, 700},
    {57, 10},
    {66, 100, 29, -50},
    {67, 100},
    {71, 5},
    {77, 5},
    {75, 5},
    {76, 400},
    {76, 200, 78, 50},
    {73, 1},
    {73, 2, 89, 20},
    {73, -2, 78, 200},
    {78, 80},
    {73, 5},
    {60, 20, 83, 2},
    {60, 30, 89, 5},
    {103, 25},
    {62, 100, 70, 1},
    {60, 100},
    {79, 15, 49, 5},
    {77, 3},
    {65, 100, 34, -10},
    {17, 20, 41, 20},
    {89, 5, 35, 20},
    {70, 5},
    {89, 10},
    {71, 5, 87, 2},
    {89, 5, 29, -30},
    {46, -40, 47, 40},
    {133, 100, 120, 1},
    {41, -30},
    {37, -30},
    {75, 10, 89, 10},
    {42, -30},
    {132, 10},
    {39, -30},
    {83, 1, 66, 15, 29, -5},
    {80, 6},
    {80, 4, 87, 2},
    {80, 2, 83, 4, 78, 10},
    {17, 20},
    {80, 4, 23, 10},
    {87, 6},
    {105, 1},
    {80, 4, 22, 10},
    {115, 10},
    {4, 20},
    {74, 5, 86, 5},
    {106, 1},
    {80, 2, 52, 10},
    {86, 100, 82, 2, 78, 20},
    {70, 3, 80, 3},
    {73, 3, 75, 1, 81, 5},
    {80, 3, 24, 10},
    {104, 3, 79, 10},
    {53, 10},
    {82, 10},
    {87, 10},
    {123, 1, 16, 15, 40, -15},
    {125, 1, 42, -15, 37, 15},
    {101, 1},
    {83, 5},
    {91, 20},
    {122, 1, 37, -10, 42, 10},
    {126, 1},
    {79, 15, 77, 5, 93, 2},
    {5, 10, 7, 10},
    {87, 15},
    {52, 10},
    {84, -50, 89, 20, 91, 5},
    {114, 5, 117, 15},
    {6, 20},
    {5, 20},
    {98, 10, 53, 10},
    {18, 10},
    {123, 1, 16, 10},
    {104, -1},
    {95, 10, 83, 1},
    {25, 30, 26, 10},
    {11, 20},
    {116, 30},
    {126, 1, 21, 10},
    {87, 20, 93, 8},
    {125, 1, 18, 20, 42, 10},
    {4, 20},
    {83, 10},
    {84, -50, 90, 30, 92, 2},
    {104, 3},
    {121, 1, 3, 20},
    {134, 25, 86, 30},
    {76, 300, 78, -50},
    {126, 1, 25, 10},
    {51, 10},
    {87, 20, 86, 10},
    {17, 10, 18, 5},
    {10, 15, 118, 10},
    {93, 5},
    {42, -5},
    {110, 10, 111, 10},
    {124, 1, 112, 10},
    {94, 25},
    {118, 5, 13, 5},
    {58, 20},
    {113, 10, 107, 3},
    {84, -66, 87, 20},
    {19, 20},
    {58, 5, 50, 5, 52, 5},
    {58, 15},
    {108, 2},
    {19, 20, 110, 10},
    {4, 20, 93, 10},
    {81, 15},
    {81, 15, 76, 400},
    {81, 15, 94, 10},
    {81, 15, 104, -2},
    {126, 1},
    {118, 5, 10, 20},
    {57, 10},
    {51, 10},
    {59, 10},
    {125, 1, 90, -50, 119, 1},
    {18, 50, 89, 5, 91, 2},
    {99, 150},
    {82, 10, 93, 10},
    {100, 10},
    {126, 1, 109, 3},
    {53, 10},
    {58, 10},
    {88, 50},
    {50, 10},
    {49, 10},
    {78, 100},
    {77, 3},
    {62, 20},
    {18, 5, 42, 5},
    {78, 150},
    {34, 15},
    {78, 20},
    {131, 100},
    {129, 100},
    {128, 100},
    {130, 100},
    {37, -15, 34, -20},
    {68, 50, 61, 50},
    {91, 10},
    {127, 1},
    {77, 5, 79, 20, 94, 25},
    {78, 20},
    {87, 5},
    {88, 10, 94, -10},
    {79, 5},
    {80, 10},
    {89, 5},
    {86, 10},
};

static s32 Max(s32 a, s32 b);
static s32 Min(s32 a, s32 b);
static u32 Min(u32 a, u32 b);
static InventoryEntry::Group GroupOf(ItemType type);
static void SetRecruitEquipment(s32 unit, EquipSlot slot, ItemType type, s32 id);

void EquipmentBonuses::Clear() {
    EquipmentBonus *entry = mEntries;
    for (s32 i = 0; i < 66; ++i, ++entry) {
        entry->mType   = 0;
        entry->mAmount = 0;
    }
}

void EquipmentBonuses::Add(u16 type, s16 amount) {
    EquipmentBonus *entry = mEntries;
    for (s32 i = 0; i < 66; ++i, ++entry) {
        if (entry->mType == type) {
            entry->mAmount += amount;
            return;
        }
        if (!entry->mType) {
            entry->mType   = type;
            entry->mAmount = amount;
            return;
        }
    }
}

s32 EquipmentBonuses::Get(u16 type) {
    EquipmentBonus *entry = mEntries;
    for (s32 i = 0; i < 66; ++i, ++entry) {
        if (entry->mType == type) {
            return entry->mAmount;
        }
    }
    return 0;
}

void ItemStack::Add(s32 count, s32 limit) {
    mQuantity = Max(Min((s32) mQuantity + count, limit), (s32) mQuantity);
}

static s32 Max(s32 a, s32 b) {
    return a < b ? b : a;
}

static s32 Min(s32 a, s32 b) {
    return a < b ? a : b;
}

bool ItemStack::Remove(u32 count) {
    if (mQuantity <= count) {
        mQuantity = 0;
        return true;
    }
    mQuantity -= (u8) count;
    return false;
}

void CardStack::Add(s32 count, s32 limit) {
    mQuantity = Max(Min((s32) mQuantity + count, limit), (s32) mQuantity);
}

bool CardStack::Remove(u32 count) {
    if (mQuantity <= count) {
        mQuantity = 0;
        return true;
    }
    mQuantity -= (u8) count;
    return false;
}

void Equipment::Init(ItemType type, s32 id) {
    mType     = type;
    mId       = id;
    mRefine   = 0;
    s32 slots = cItemDatabase::GetInstance()->GetItem(type, id)->GetCardSlots();
    for (s32 i = 0; i < 4; i++) {
        if (i < slots) {
            mCards[i] = 0xFF;
        } else {
            mCards[i] = 0xFE;
        }
    }
}

bool Equipment::AddCard(s32 id) {
    for (s32 i = 0; i < 4; ++i) {
        if (mCards[i] == 0xFF) {
            mCards[i] = id;
            return true;
        }
    }
    return false;
}

s32 Equipment::CountCards() {
    s32 count = 0;
    for (s32 i = 0; i < 4; ++i) {
        if (mCards[i] != 0xFF && mCards[i] != 0xFE) {
            count++;
        }
    }
    return count;
}

bool Equipment::HasEmptySlot() {
    for (s32 i = 0; i < 4; ++i) {
        if (mCards[i] == 0xFF) {
            return true;
        }
    }
    return false;
}

s32 EquipmentSet::Count() {
    s32 count = 0;
    for (s32 i = 0; i < 8; i++) {
        if (InRange(mItems[i].mType, ITEM_KNIFE, ITEM_ACCESSORY)) {
            count++;
        }
    }
    return count;
}

bool InRange(s32 value, s32 low, s32 high) {
    if (value >= low && value <= high) {
        return true;
    }
    return false;
}

void InventoryEntry::Init(ItemType type, s32 id) {
    mGroup = GroupOf(type);
    if (mGroup == EQUIPMENT) {
        mEquipment.Init(type, id);
    } else {
        mStack.mId       = id;
        mStack.mQuantity = 0;
    }
}

Inventory::Inventory() :
    mZeny(0),
    mRefineIndex(0) {
    mStackLimit = 20;
    memset(mEquipment, 0, sizeof(mEquipment));
    memset(sRecruitEquipment, 0, sizeof(sRecruitEquipment));
    for (s32 i = 0; i < 66; ++i) {
        mCards[i].mId       = 0xFF;
        mCards[i].mQuantity = 0;
    }
    memset(mEventItems, 0, sizeof(mEventItems));
    memset(mCounts, 0, sizeof(mCounts));
    memset(mStorageCounts, 0, sizeof(mStorageCounts));
}

void Inventory::Create() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) Inventory;
    }
}

Inventory *Inventory::GetInstance() {
    return sInstance;
}

void Inventory::Init(bool arg) {
    mStackLimit = 20;
    for (s32 i = 0; i < 100; ++i) {
        mItems[i].mGroup = InventoryEntry::EMPTY;
    }
    for (s32 i = 0; i < 200; ++i) {
        mStorage[i].mGroup = InventoryEntry::EMPTY;
    }
    memset(mEquipment, 0, sizeof(mEquipment));
    memset(sRecruitEquipment, 0, sizeof(sRecruitEquipment));
    for (s32 i = 0; i < 66; ++i) {
        mCards[i].mId       = 0xFF;
        mCards[i].mQuantity = 0;
    }
    memset(mEventItems, 0, sizeof(mEventItems));
    memset(mCounts, 0, sizeof(mCounts));
    memset(mStorageCounts, 0, sizeof(mStorageCounts));
    SetMoney(300);

    AddEquipment(ITEM_KNIFE, 0, false);
    Equip(0, SLOT_RIGHT_HAND, 0, 0);
    AddEquipment(ITEM_ARMOR, 2, false);
    Equip(0, SLOT_ARMOR, 0, 0);
    AddEquipment(ITEM_CLOAK, 4, false);
    Equip(0, SLOT_CLOAK, 0, 0);
    AddEquipment(ITEM_SHOES, 6, false);
    Equip(0, SLOT_SHOES, 0, 0);

    AddEquipment(ITEM_ROD, 0, false);
    Equip(1, SLOT_RIGHT_HAND, 15, 0);
    AddEquipment(ITEM_HELMET, 60, false);
    Equip(1, SLOT_HELMET, 15, 0);
    AddEquipment(ITEM_ARMOR, 16, false);
    Equip(1, SLOT_ARMOR, 15, 0);
    AddEquipment(ITEM_ACCESSORY, 0, false);
    Equip(1, SLOT_ACCESSORY_1, 15, 0);

    AddEquipment(ITEM_1H_SWORD, 0, false);
    Equip(2, SLOT_RIGHT_HAND, 1, 0);
    AddEquipment(ITEM_SHIELD, 0, false);
    Equip(2, SLOT_LEFT_HAND, 1, 0);
    AddEquipment(ITEM_ARMOR, 0, false);
    Equip(2, SLOT_ARMOR, 1, 0);
    AddEquipment(ITEM_SHOES, 8, false);
    Equip(2, SLOT_SHOES, 1, 0);

    AddEquipment(ITEM_KNIFE, 30, false);
    Equip(3, SLOT_RIGHT_HAND, 5, 0);
    AddEquipment(ITEM_ARMOR, 0, false);
    Equip(3, SLOT_ARMOR, 5, 0);
    AddEquipment(ITEM_CLOAK, 12, false);
    Equip(3, SLOT_CLOAK, 5, 0);
    AddEquipment(ITEM_SHOES, 8, false);
    Equip(3, SLOT_SHOES, 5, 0);
    AddEquipment(ITEM_ACCESSORY, 24, false);
    Equip(3, SLOT_ACCESSORY_1, 5, 0);
    AddEquipment(ITEM_ACCESSORY, 28, false);
    Equip(3, SLOT_ACCESSORY_2, 5, 0);

    AddEquipment(ITEM_ROD, 5, false);
    Equip(4, SLOT_RIGHT_HAND, 2, 0);
    AddEquipment(ITEM_ARMOR, 24, false);
    Equip(4, SLOT_ARMOR, 2, 0);
    AddEquipment(ITEM_CLOAK, 4, false);
    Equip(4, SLOT_CLOAK, 2, 0);
    AddEquipment(ITEM_SHOES, 8, false);
    Equip(4, SLOT_SHOES, 2, 0);
    AddEquipment(ITEM_ACCESSORY, 0, false);
    Equip(4, SLOT_ACCESSORY_1, 2, 0);
    AddEquipment(ITEM_ACCESSORY, 28, false);
    Equip(4, SLOT_ACCESSORY_2, 2, 0);
    AddItem(ITEM_CONSUMPTION, 5, 5, false, true);

    SetRecruitEquipment(22, SLOT_RIGHT_HAND, ITEM_CLUB, 0);
    SetRecruitEquipment(22, SLOT_ARMOR, ITEM_ARMOR, 2);
    SetRecruitEquipment(22, SLOT_CLOAK, ITEM_CLOAK, 4);
    SetRecruitEquipment(22, SLOT_SHOES, ITEM_SHOES, 6);

    SetRecruitEquipment(23, SLOT_RIGHT_HAND, ITEM_BOW, 5);
    SetRecruitEquipment(23, SLOT_LEFT_HAND, ITEM_ARROW, 19);
    SetRecruitEquipment(23, SLOT_ARMOR, ITEM_ARMOR, 16);
    SetRecruitEquipment(23, SLOT_CLOAK, ITEM_CLOAK, 10);
    SetRecruitEquipment(23, SLOT_SHOES, ITEM_SHOES, 8);

    SetRecruitEquipment(24, SLOT_ARMOR, ITEM_ARMOR, 52);
    SetRecruitEquipment(24, SLOT_CLOAK, ITEM_CLOAK, 10);
    SetRecruitEquipment(24, SLOT_SHOES, ITEM_SHOES, 8);
    SetRecruitEquipment(24, SLOT_ACCESSORY_1, ITEM_ACCESSORY, 38);

    SetRecruitEquipment(25, SLOT_RIGHT_HAND, ITEM_2H_AX, 5);
    SetRecruitEquipment(25, SLOT_ARMOR, ITEM_ARMOR, 44);
    SetRecruitEquipment(25, SLOT_CLOAK, ITEM_CLOAK, 12);
    SetRecruitEquipment(25, SLOT_SHOES, ITEM_SHOES, 14);
// The original still compares this argument after the starting equipment is set.
    if (!arg) {
        return;
    }
}

static void SetRecruitEquipment(s32 unit, EquipSlot slot, ItemType type, s32 id) {
    sRecruitEquipment[unit - 22].mItems[slot].Init(type, id);
}

void Inventory::AddMoney(s32 amount) {
    mZeny += amount;
    mZeny = Min(mZeny, 999999999u);
}

static u32 Min(u32 a, u32 b) {
    return a < b ? a : b;
}

void Inventory::SubtractMoney(u32 amount) {
    if (amount <= mZeny) {
        mZeny -= amount;
    } else {
        mZeny = 0;
    }
}

void Inventory::SetMoney(s32 amount) {
    mZeny = Min((u32) amount, 999999999u);
}

static InventoryEntry::Group GroupOf(ItemType type) {
    return sGroups[type];
}

static bool FindItem(ItemType type, s32 id, InventoryEntry *items, s32 count, s32 *index) {
    s32 low, high, mid;
    const InventoryEntry::Group group = GroupOf(type);
    low                               = 0;
    high                              = count - 1;
    while (low <= high) {
        mid                   = (low + high) / 2;
        InventoryEntry *entry = items + mid;
        if (entry->After(group, type, id)) {
            high = mid - 1;
        } else if (entry->Before(group, type, id)) {
            low = mid + 1;
        } else {
            if (group == InventoryEntry::EQUIPMENT) {
                for (s32 i = mid + 1; i < count; ++i) {
                    ++entry;
                    if (!entry->Matches(group, type, id)) {
                        *index = i;
                        return true;
                    }
                }
                *index = count;
                return true;
            }
            *index = mid;
            return true;
        }
    }
    *index = low;
    return false;
}

static void InsertItem(InventoryEntry *items, s32 count, s32 index, ItemType type, s32 id) {
    for (s32 i = count - 1; i >= index; --i) {
        items[i + 1] = items[i];
    }
    items[index].Init(type, id);
}

static void InsertEquipment(InventoryEntry *items, s32 count, s32 index, const Equipment *equipment) {
    for (s32 i = count - 1; i >= index; --i) {
        items[i + 1] = items[i];
    }
    items[index].mGroup     = InventoryEntry::EQUIPMENT;
    items[index].mEquipment = *equipment;
}

static void EraseItem(InventoryEntry *items, s32 count, s32 index) {
    for (s32 i = index + 1; i < count; ++i) {
        items[i - 1] = items[i];
    }
    if (count > 0) {
        items[count - 1].mGroup = InventoryEntry::EMPTY;
    }
}

void Inventory::IncrementCount(ItemType type) {
    switch (type) {
        case ITEM_CONSUMPTION:
            mCounts[0]++;
            break;
        case ITEM_SUNDRIES:
            mCounts[1]++;
            break;
        case ITEM_CARD:
            mCounts[3]++;
            break;
        case ITEM_EVENT:
            mCounts[4]++;
            break;
        default:
            mCounts[2]++;
            break;
    }
}

void Inventory::DecrementCount(ItemType type) {
    switch (type) {
        case ITEM_CONSUMPTION:
            mCounts[0]--;
            break;
        case ITEM_SUNDRIES:
            mCounts[1]--;
            break;
        case ITEM_CARD:
            mCounts[3]--;
            break;
        case ITEM_EVENT:
            mCounts[4]--;
            break;
        default:
            mCounts[2]--;
            break;
    }
}

void Inventory::IncrementStorageCount(ItemType type) {
    switch (type) {
        case ITEM_CONSUMPTION:
            mStorageCounts[0]++;
            break;
        case ITEM_SUNDRIES:
            mStorageCounts[1]++;
            break;
        case ITEM_CARD:
            break;
        case ITEM_EVENT:
            break;
        default:
            mStorageCounts[2]++;
            break;
    }
}

void Inventory::DecrementStorageCount(ItemType type) {
    switch (type) {
        case ITEM_CONSUMPTION:
            mStorageCounts[0]--;
            break;
        case ITEM_SUNDRIES:
            mStorageCounts[1]--;
            break;
        case ITEM_CARD:
            break;
        case ITEM_EVENT:
            break;
        default:
            mStorageCounts[2]--;
            break;
    }
}

s32 Inventory::GetStartIndex(bool carried, ItemType type) {
    switch (type) {
        case ITEM_CONSUMPTION:
            return 0;
        case ITEM_SUNDRIES:
            return carried ? mCounts[0] : mStorageCounts[0];
        case ITEM_CARD:
            return 0;
        case ITEM_EVENT:
            return 0;
        default: {
            s32 first  = carried ? mCounts[0] : mStorageCounts[0];
            s32 second = carried ? mCounts[1] : mStorageCounts[1];
            return first + second;
        }
    }
}

void Inventory::GetItems(bool carried, InventoryEntry **items, s32 *count) {
    if (carried) {
        *items = mItems;
        *count = ItemCount();
    } else {
        *items = mStorage;
        *count = StorageCount();
    }
}

bool Inventory::FitsSlot(ItemType type, s32 slot, bool dualWield, bool arrow) {
    bool fits = false;
    switch (type) {
        case ITEM_KNIFE:
        case ITEM_1H_SWORD:
        case ITEM_1H_AX:
            if ((slot == SLOT_LEFT_HAND && dualWield) || slot == SLOT_RIGHT_HAND) {
                fits = true;
            }
            break;
        case ITEM_2H_SWORD:
        case ITEM_1H_SPEAR:
        case ITEM_2H_SPEAR:
        case ITEM_2H_AX:
        case ITEM_CLUB:
        case ITEM_ROD:
        case ITEM_BOW:
        case ITEM_KATAR:
        case ITEM_BOOK:
            if (slot == SLOT_RIGHT_HAND) {
                fits = true;
            }
            break;
        case ITEM_ARROW:
            if (slot == SLOT_LEFT_HAND && arrow) {
                fits = true;
            }
            break;
        case ITEM_SHIELD:
            if (slot == SLOT_LEFT_HAND && !arrow) {
                fits = true;
            }
            break;
        case ITEM_HELMET:
            if (slot == SLOT_HELMET) {
                fits = true;
            }
            break;
        case ITEM_ARMOR:
            if (slot == SLOT_ARMOR) {
                fits = true;
            }
            break;
        case ITEM_CLOAK:
            if (slot == SLOT_CLOAK) {
                fits = true;
            }
            break;
        case ITEM_SHOES:
            if (slot == SLOT_SHOES) {
                fits = true;
            }
            break;
        case ITEM_ACCESSORY:
            if (slot == SLOT_ACCESSORY_1 || slot == SLOT_ACCESSORY_2) {
                fits = true;
            }
            break;
    }
    return fits;
}

s32 Inventory::GetCount(ItemType type, bool carried) {
    switch (type) {
        case ITEM_CONSUMPTION:
            return carried ? mCounts[0] : mStorageCounts[0];
        case ITEM_SUNDRIES:
            return carried ? mCounts[1] : mStorageCounts[1];
        case ITEM_CARD:
            return mCounts[3];
        case ITEM_EVENT:
            return mCounts[4];
        default:
            return carried ? mCounts[2] : mStorageCounts[2];
    }
}

s32 Inventory::CheckItemAdd(ItemType type, s32 id, s32 quantity, s32 *excess, bool carried) {
    *excess = 0;
    switch (type) {
        case ITEM_CONSUMPTION:
        case ITEM_SUNDRIES:
            break;
        case ITEM_CARD: {
            s32 room = mStackLimit;
            s32 index;
            if (FindCard(id, &index)) {
                room -= mCards[index].mQuantity;
                if (room <= 0) {
                    *excess = quantity;
                    return 2;
                }
            }
            if ((u32) quantity > (u32) room) {
                *excess = quantity - room;
                return 2;
            }
            return 0;
        }
        case ITEM_EVENT:
            if (HasEventItem(id)) {
                *excess = quantity;
                return 2;
            }
            return 0;
        default:
            if (IsFull(carried)) {
                *excess = quantity;
                return 1;
            }
            return 0;
    }
    InventoryEntry *items;
    s32 count;
    GetItems(carried, &items, &count);
    s32 room = StackLimit(carried);
    s32 index;
    if (FindItem(type, id, items, count, &index)) {
        room -= items[index].mStack.mQuantity;
        if (room <= 0) {
            *excess = quantity;
            return 2;
        }
    } else if (IsFull(carried)) {
        *excess = quantity;
        return 1;
    }
    if ((u32) quantity > (u32) room) {
        *excess = quantity - room;
        return 2;
    }
    return 0;
}

s32 Inventory::MovableQuantity(bool carried, ItemType type, s32 index, s32 *outId, s32 *outCount) {
    if (outCount) {
        *outCount = 0;
    }
    bool dest = !carried;
    switch (type) {
        case ITEM_CONSUMPTION:
        case ITEM_SUNDRIES:
            break;
        case ITEM_CARD:
        case ITEM_EVENT:
            return 0;
        default:
            return IsFull(dest) ? 0 : 1;
    }
    InventoryEntry *items;
    s32 count;
    s32 position;
    GetItems(carried, &items, &count);
    index += GetStartIndex(carried, type);
    InventoryEntry *entry = &items[index];
    if (entry->mGroup >= InventoryEntry::EMPTY || entry->mGroup == InventoryEntry::EQUIPMENT) {
        return 0;
    }
    s32 id       = entry->mStack.mId;
    s32 quantity = entry->mStack.mQuantity;
    if (outCount) {
        *outCount = quantity;
    }
    s32 room = StackLimit(dest);
    GetItems(dest, &items, &count);
    if (FindItem(type, id, items, count, &position)) {
        room -= items[position].mStack.mQuantity;
        if (room <= 0) {
            return 0;
        }
    } else if (IsFull(dest)) {
        return 0;
    }
    s32 result = Min(quantity, room);
    if (outId) {
        *outId = id;
    }
    return result;
}

bool Inventory::AddItem(ItemType type, s32 id, s32 quantity, bool notify, bool carried) {
    switch (type) {
        case ITEM_CONSUMPTION:
        case ITEM_SUNDRIES:
            break;
        case ITEM_CARD:
            return AddCard(id, quantity, notify);
        case ITEM_EVENT:
            return AddEventItem(id, notify);
        default:
            return AddEquipment(type, id, notify);
    }
    InventoryEntry *items;
    s32 count;
    s32 index;
    GetItems(carried, &items, &count);
    s32 limit = StackLimit(carried);
    if (FindItem(type, id, items, count, &index)) {
        if (items[index].mStack.mQuantity >= limit) {
            return false;
        }
    } else {
        if (IsFull(carried)) {
            return false;
        }
        InsertItem(items, count, index, type, id);
        if (carried) {
            IncrementCount(type);
        } else {
            IncrementStorageCount(type);
        }
    }
    InventoryEntry *entry = &items[index];
    entry->Add(quantity, limit);
    if (carried) {
        if (notify) {
            MenuManager::GetInstance()->mNewItem = notify;
        }
        if (type == ITEM_CONSUMPTION) {
            ShortcutManager *shortcuts = ShortcutManager::GetInstance();
            u8 page, slot;
            if (shortcuts->Find(&page, &slot, 1, (u8) id)) {
                shortcuts->mSlots[page][slot].mCount = entry->mStack.mQuantity;
            }
        }
    }
    return true;
}

bool Inventory::RemoveAt(ItemType type, s32 index, s32 quantity, bool carried) {
    switch (type) {
        case ITEM_CONSUMPTION:
        case ITEM_SUNDRIES:
            break;
        case ITEM_CARD:
            return RemoveCard(index, quantity);
        case ITEM_EVENT:
        default:
            return false;
    }
    InventoryEntry *items;
    s32 count;
    GetItems(carried, &items, &count);
    index += GetStartIndex(carried, type);
    InventoryEntry *entry = &items[index];
    if (entry->mGroup >= InventoryEntry::EMPTY || entry->mGroup == InventoryEntry::EQUIPMENT) {
        return false;
    }
    if (entry->Remove(quantity)) {
        if (carried && type == ITEM_CONSUMPTION) {
            ShortcutManager *shortcuts = ShortcutManager::GetInstance();
            u8 page, slot;
            if (shortcuts->Find(&page, &slot, 1, entry->mStack.mId)) {
                shortcuts->Clear(page, slot);
            }
        }
        EraseItem(items, count, index);
        if (carried) {
            DecrementCount(type);
        } else {
            DecrementStorageCount(type);
        }
    } else if (carried && type == ITEM_CONSUMPTION) {
        ShortcutManager *shortcuts = ShortcutManager::GetInstance();
        u8 page, slot;
        if (shortcuts->Find(&page, &slot, 1, entry->mStack.mId)) {
            shortcuts->mSlots[page][slot].mCount = entry->mStack.mQuantity;
        }
    }
    return true;
}

bool Inventory::RemoveItem(ItemType type, s32 id, s32 quantity, bool carried) {
    switch (type) {
        case ITEM_CONSUMPTION:
        case ITEM_SUNDRIES:
            break;
        case ITEM_CARD:
            return RemoveCard(GetCardIndex(id), quantity);
        case ITEM_EVENT:
            return RemoveEventItem(id);
        default:
            return false;
    }
    InventoryEntry *items;
    s32 count;
    GetItems(carried, &items, &count);
    s32 index;
    if (!FindItem(type, id, items, count, &index)) {
        return false;
    }
    InventoryEntry *entry = &items[index];
    if (entry->mGroup >= InventoryEntry::EMPTY || entry->mGroup == InventoryEntry::EQUIPMENT) {
        return false;
    }
    if (entry->Remove(quantity)) {
        if (carried && type == ITEM_CONSUMPTION) {
            ShortcutManager *shortcuts = ShortcutManager::GetInstance();
            u8 page, slot;
            if (shortcuts->Find(&page, &slot, 1, entry->mStack.mId)) {
                shortcuts->Clear(page, slot);
            }
        }
        EraseItem(items, count, index);
        if (carried) {
            DecrementCount(type);
        } else {
            DecrementStorageCount(type);
        }
    } else if (carried && type == ITEM_CONSUMPTION) {
        ShortcutManager *shortcuts = ShortcutManager::GetInstance();
        u8 page, slot;
        if (shortcuts->Find(&page, &slot, 1, entry->mStack.mId)) {
            shortcuts->mSlots[page][slot].mCount = entry->mStack.mQuantity;
        }
    }
    return true;
}

bool Inventory::MoveItem(bool carried, ItemType type, s32 index, s32 requested) {
    // Fake match: the original loads and stores the quantity in the same argument slot before the switch. Without the cast,
    // the compiler reads it from the slot only where it is used.
    requested = (s32) requested;
    switch (type) {
        case ITEM_CONSUMPTION:
        case ITEM_SUNDRIES:
            break;
        case ITEM_CARD:
        case ITEM_EVENT:
            return false;
        default:
            return MoveEquipment(carried, index);
    }
    s32 id;
    s32 amount   = MovableQuantity(carried, type, index, &id, NULL);
    s32 quantity = Min(requested, amount);
    if (quantity <= 0) {
        return false;
    }
    AddItem(type, id, quantity, false, !carried);
    RemoveAt(type, index, quantity, carried);
    return true;
}

s32 Inventory::GetItemId(ItemType type, s32 index, bool carried) {
    switch (type) {
        case ITEM_CONSUMPTION:
        case ITEM_SUNDRIES:
            break;
        case ITEM_CARD:
            return GetCardId(index);
        case ITEM_EVENT:
        default:
            return 0;
    }
    InventoryEntry *items;
    s32 count;
    GetItems(carried, &items, &count);
    InventoryEntry *entry = &items[index + GetStartIndex(carried, type)];
    if (entry->mGroup >= InventoryEntry::EMPTY || entry->mGroup == InventoryEntry::EQUIPMENT) {
        return 0;
    }
    return entry->mStack.mId;
}

s32 Inventory::GetItemCount(ItemType type, s32 index, bool carried) {
    switch (type) {
        case ITEM_CONSUMPTION:
        case ITEM_SUNDRIES:
            break;
        case ITEM_CARD:
            return GetCardCount(index);
        case ITEM_EVENT:
        default:
            return 0;
    }
    InventoryEntry *items;
    s32 count;
    GetItems(carried, &items, &count);
    InventoryEntry *entry = &items[index + GetStartIndex(carried, type)];
    if (entry->mGroup >= InventoryEntry::EMPTY || entry->mGroup == InventoryEntry::EQUIPMENT) {
        return 0;
    }
    return entry->mStack.mQuantity;
}

s32 Inventory::GetQuantity(ItemType type, s32 id, bool carried) {
    switch (type) {
        case ITEM_CONSUMPTION:
        case ITEM_SUNDRIES:
            break;
        case ITEM_CARD:
            return GetCardQuantity(id);
        case ITEM_EVENT:
            return HasEventItem(id);
        default:
            return 0;
    }
    InventoryEntry *items;
    s32 count;
    GetItems(carried, &items, &count);
    s32 index;
    if (!FindItem(type, id, items, count, &index)) {
        return 0;
    }
    InventoryEntry *entry = &items[index];
    if (entry->mGroup >= InventoryEntry::EMPTY || entry->mGroup == InventoryEntry::EQUIPMENT) {
        return 0;
    }
    return entry->mStack.mQuantity;
}

s32 Inventory::GetNameId(ItemType type, s32 id) {
    switch (type) {
        case ITEM_CONSUMPTION:
            return id + 22;
        case ITEM_SUNDRIES:
            return id + 39;
        case ITEM_EVENT:
            return id + 75;
        case ITEM_CARD:
            return id + 66;
        default:
            return GetEquipmentNameId(type, id);
    }
}

s32 Inventory::GetPrice(ItemType type, s32 id) {
    return cItemDatabase::GetInstance()->GetItem(type, id)->GetPrice();
}

s32 Inventory::GetSellPrice(ItemType type, s32 id) {
    return cItemDatabase::GetInstance()->GetItem(type, id)->GetSellPrice();
}

s32 Inventory::GetMaxQuantity(ItemType type, s32 id, bool carried) {
    switch (type) {
        case ITEM_CONSUMPTION:
        case ITEM_SUNDRIES:
            return (s16) StackLimit(carried);
        case ITEM_CARD:
            return (s16) mStackLimit;
        case ITEM_EVENT:
            return 1;
        default:
            return cItemDatabase::GetInstance()->GetItem(type, id)->GetMaxQuantity();
    }
}

s32 Inventory::GetConsumptionEffect(s32 id) {
    return sConsumptionEffects[id].mEffect;
}

s32 Inventory::GetConsumptionType(s32 id) {
    cConsumptionItem *item = static_cast<cConsumptionItem *>(cItemDatabase::GetInstance()->GetItem(ITEM_CONSUMPTION, id));
    return item ? item->mConsumptionType : 14;
}

bool Inventory::UseItem(u16 slot, u16 rate, s32 id, bool show, s32 *hp, s32 *sp) {
    bool usable                 = true;
    bool result                 = false;
    bool checkOnly              = rate > 100;
    cCell3DCharacter *character = static_cast<cCell3DCharacter *>(gCharacterManager->GetCharacter(slot));
    s32 effect                  = GetConsumptionEffect(id);
    s32 type                    = GetConsumptionType(id);
    if (hp) {
        *hp = 0;
    }
    if (sp) {
        *sp = 0;
    }
    if (show && type != 9) {
        s16 variant = character->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY ? 1 : 0;
        EffectParams params;
        cVecFx32 offset(0, 0, 0);
        params.Init();
        params.mId             = effect + variant;
        params.mDepthOffset    = FX32_CONST(0.5);
        params.mFlags          = 0x1000;
        EffectManager *manager = EffectManager::GetInstance();
        manager->AttachEffect(&params, slot, offset, false);
    }
    cCondition *conditions = &character->mStats.mConditions;
    BOOL alive             = character->mStats.mSettings.mBits.mDead ? 0 : 1;
    bool dead              = alive == 0;
    if (dead == true || conditions->IsActive(cCondition::FREEZE) || conditions->IsActive(cCondition::PETRIFY)) {
        usable = false;
    }
    switch (type) {
        case 0:
            if (usable && character->mStats.GetHp() < character->mStats.GetMaxHp()) {
                if (!checkOnly) {
                    s32 level = character->mAbilities.GetSkillLevel(2);
                    u32 bonus = 0;
                    if (level != 255) {
                        bonus = cSkillDatabase::GetInstance()->GetSkill(2)->GetLevel(level - 1)->mValue2;
                    }
                    u16 amount = RecoveryAmount(rate, id);
                    amount += amount * (u32) character->mStats.GetVit() * 2 / 100;
                    amount += amount * bonus / 100;
                    character->mStats.AddHp(amount);
                    if (show) {
                        character->AddDamageNumber(amount, 2, 0);
                    }
                    if (hp) {
                        *hp = amount;
                    }
                }
                result = true;
            }
            break;
        case 1:
            if (usable && character->mStats.mBase.mSp < character->mStats.mBase.mMaxSp) {
                if (!checkOnly) {
                    u16 amount = RecoveryAmount(rate, id);
                    character->mStats.AddSp(amount);
                    if (show) {
                        character->AddDamageNumber(amount, 3, 0);
                    }
                    if (sp) {
                        *sp = amount;
                    }
                }
                result = true;
            }
            break;
        case 2:
            if (usable && (conditions->IsActive(cCondition::POISON))) {
                if (!checkOnly) {
                    if (show) {
                        conditions->RequestRemoval(cCondition::POISON);
                    } else {
                        conditions->Remove(cCondition::POISON);
                        cCharacter *copy = gCharacterManager->GetCharacter(slot + 29);
                        if (copy) {

                            copy->mStats.mConditions.RequestRemoval(cCondition::POISON);
                            copy->mStats.mConditions.Remove(cCondition::POISON);
                        }
                    }
                }
                result = true;
            }
            break;
        case 3:
            if (usable && (conditions->IsActive(cCondition::POISON) || conditions->IsActive(cCondition::SILENCE) ||
                           conditions->IsActive(cCondition::BLIND) || conditions->IsActive(cCondition::CONFUSION))) {
                if (!checkOnly) {
                    if (show) {
                        conditions->RequestRemoval(cCondition::POISON);
                        conditions->RequestRemoval(cCondition::SILENCE);
                        conditions->RequestRemoval(cCondition::BLIND);
                        conditions->RequestRemoval(cCondition::CONFUSION);
                    } else {
                        conditions->Remove(cCondition::POISON);
                        conditions->Remove(cCondition::SILENCE);
                        conditions->Remove(cCondition::BLIND);
                        conditions->Remove(cCondition::CONFUSION);
                        cCharacter *copy = gCharacterManager->GetCharacter(slot + 29);
                        if (copy) {
                            cCondition *other = &copy->mStats.mConditions;
                            other->RequestRemoval(cCondition::POISON);
                            other->RequestRemoval(cCondition::SILENCE);
                            other->RequestRemoval(cCondition::BLIND);
                            other->RequestRemoval(cCondition::CONFUSION);
                            other->Remove(cCondition::POISON);
                            other->Remove(cCondition::SILENCE);
                            other->Remove(cCondition::BLIND);
                            other->Remove(cCondition::CONFUSION);
                        }
                    }
                    character->ClearEffect();
                    if (!show) {
                        static_cast<cCell3DCharacter *>(gCharacterManager->GetCharacter(slot + 29))->ClearEffect();
                    }
                }
                result = true;
            }
            break;
        case 4:
            if (usable && (character->mStats.GetHp() != character->mStats.GetMaxHp() ||
                           character->mStats.mBase.mSp != character->mStats.mBase.mMaxSp)) {
                if (!checkOnly) {
                    character->mStats.AddHp(character->mStats.GetMaxHp() / 2);
                    character->mStats.AddSp(character->mStats.mBase.mMaxSp / 2);
                }
                result = true;
            }
            break;
        case 5:
            if (usable && (character->mStats.GetHp() != character->mStats.GetMaxHp() ||
                           character->mStats.mBase.mSp != character->mStats.mBase.mMaxSp)) {
                if (!checkOnly) {
                    character->mStats.AddHp(character->mStats.GetMaxHp());
                    character->mStats.AddSp(character->mStats.mBase.mMaxSp);
                }
                result = true;
            }
            break;
        case 6:
            if (character->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER) {
                if (dead == true) {
                    if (!checkOnly) {
                        character->Revive(1, true);
                    }
                    result = true;
                }
            } else if (character->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY) {
                result = true;
            }
            break;
        case 7:
            if (usable && (conditions->IsActive(cCondition::CURSE))) {
                if (!checkOnly) {
                    if (show) {
                        conditions->RequestRemoval(cCondition::CURSE);
                    } else {
                        conditions->Remove(cCondition::CURSE);
                        cCharacter *copy = gCharacterManager->GetCharacter(slot + 29);
                        if (copy) {

                            copy->mStats.mConditions.RequestRemoval(cCondition::CURSE);
                            copy->mStats.mConditions.Remove(cCondition::CURSE);
                        }
                    }
                }
                result = true;
            }
            break;

        case 8:
            if (!dead && (conditions->IsActive(cCondition::POISON) || conditions->IsActive(cCondition::SILENCE) ||
                          conditions->IsActive(cCondition::BLIND) || conditions->IsActive(cCondition::CURSE) ||
                          conditions->IsActive(cCondition::CONFUSION) || conditions->IsActive(cCondition::UNDEAD) ||
                          conditions->IsActive(cCondition::PETRIFY) || conditions->IsActive(cCondition::FREEZE) ||
                          conditions->IsActive(cCondition::STUN) || conditions->IsActive(cCondition::SLEEP))) {
                if (!checkOnly) {
                    for (s32 i = 1; i < 11; ++i) {
                        conditions->RequestRemoval(i);
                        if (!show) {
                            conditions->Remove(i);
                            cCharacter *copy = gCharacterManager->GetCharacter(slot + 29);
                            if (copy) {
                                copy->mStats.mConditions.RequestRemoval(i);
                                copy->mStats.mConditions.Remove(i);
                            }
                        }
                    }
                    character->ClearEffect();
                    if (!show) {
                        static_cast<cCell3DCharacter *>(gCharacterManager->GetCharacter((u32) slot + 29))->ClearEffect();
                    }
                }
                result = true;
            }
            break;
        case 9:
            if (id == 16 && usable && gGameData->CanUseButterfly()) {
                if (!checkOnly) {
                    MenuManager *menu = MenuManager::GetInstance();
                    menu->ClearButtons();
                    menu->SetButtonState(0, 1, 0);
                    menu->mTransition                                      = 8;
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 9;
                    MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 37;
                    MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                    FieldController *field                                 = gFieldController;
                    if (field->mMode) {
                        field->DeselectCharacter();
                    }
                    field->mMode     = FieldController::MODE_MENU;
                    gGameData->mMode = 6;
                    menu->SetCharacterSlot(0);
                    menu->SetMainPage(0);
                    menu->SetGuildPage(255);
                }
                result = true;
            } else if (id == 21 && usable && gGameData->CanUseFly()) {
                if (!checkOnly) {
                    MenuManager::GetInstance()->mWarpState = 4;
                }
                result = true;
            }
            break;
        case 10:
            if (usable) {
                if (!checkOnly) {
                    character->mStats.mConditions.Add(cCondition::ATTACK_SPEED_UP, FX32_CONST(3600), 10, 0);
                }
                result = true;
            }
            break;
        case 11:
            if (usable) {
                if (!checkOnly) {
                    character->mStats.mConditions.Add(cCondition::SPEED_UP, FX32_CONST(1200), 0, 0);
                }
                result = true;
            }
            break;
        case 12:
            if (usable) {
                if (!checkOnly) {
                    character->mStats.mConditions.Add(cCondition::ATTACK_UP, FX32_CONST(3600), 20, 0);
                }
                result = true;
            }
            break;
        case 13:
            if (usable) {
                if (!checkOnly) {
                    character->mStats.mConditions.Add(cCondition::MAGIC_ATTACK_UP, FX32_CONST(3600), 20, 0);
                }
                result = true;
            }
            break;
    }
    return result;
}

InventoryEntry *Inventory::GetEquipmentEntry(bool carried, s32 index) {
    InventoryEntry *items;
    s32 count;
    GetItems(carried, &items, &count);
    InventoryEntry *entry = &items[index + GetStartIndex(carried, ITEM_KNIFE)];
    if (entry->mGroup >= InventoryEntry::EMPTY || entry->mGroup != InventoryEntry::EQUIPMENT) {
        return NULL;
    }
    return entry;
}

bool Inventory::AddEquipment(ItemType type, s32 id, bool notify) {
    if (ItemCount() >= 100) {
        return false;
    }
    InventoryEntry *items;
    s32 count;
    s32 index;
    GetItems(1, &items, &count);
    FindItem(type, id, items, count, &index);
    InsertItem(items, count, index, type, id);
    IncrementCount(type);
    if (notify) {
        MenuManager::GetInstance()->mNewEquipment = notify;
    }
    return true;
}

bool Inventory::AddEquipment(const Equipment *equipment, bool carried) {
    ItemType type = (ItemType) equipment->mType;
    if (IsFull(carried)) {
        return false;
    }
    InventoryEntry *items;
    s32 count;
    s32 index;
    GetItems(carried, &items, &count);
    FindItem(type, equipment->mId, items, count, &index);
    InsertEquipment(items, count, index, equipment);
    if (carried) {
        IncrementCount(type);
    } else {
        IncrementStorageCount(type);
    }
    return true;
}

bool Inventory::RemoveEquipment(bool carried, s32 index) {
    InventoryEntry *items;
    s32 count;
    GetItems(carried, &items, &count);
    index += GetStartIndex(carried, ITEM_KNIFE);
    InventoryEntry *entry = &items[index];
    if (entry->mGroup >= InventoryEntry::EMPTY || entry->mGroup != InventoryEntry::EQUIPMENT) {
        return false;
    }
    EraseItem(items, count, index);
    if (carried) {
        DecrementCount(ITEM_KNIFE);
    } else {
        DecrementStorageCount(ITEM_KNIFE);
    }
    return true;
}

bool Inventory::MoveEquipment(bool carried, s32 index) {
    bool dest = !carried;
    if (IsFull(dest)) {
        return false;
    }
    InventoryEntry *entry = GetEquipmentEntry(carried, index);
    if (!entry) {
        return false;
    }
    AddEquipment(&entry->mEquipment, dest);
    RemoveEquipment(carried, index);
    return true;
}

s32 Inventory::CountEquipment(bool carried, s32 slot, bool dualWield, bool arrow) {
    s32 size = carried ? mCounts[2] : mStorageCounts[2];
    if (slot == 8) {
        return size;
    }
    InventoryEntry *items;
    s32 count;
    GetItems(carried, &items, &count);
    s32 found             = 0;
    InventoryEntry *entry = items + GetStartIndex(carried, ITEM_KNIFE);
    for (s32 i = 0; i < size; ++i, ++entry) {
        if (FitsSlot((ItemType) entry->mEquipment.mType, slot, dualWield, arrow)) {
            ++found;
        }
    }
    return found;
}

bool Inventory::CanEquipType(s32 slot, s32 job, ItemType type, s32 id, bool arrow) {
    if (slot == SLOT_ARROW) {
        if (type == ITEM_ARROW) {
            return arrow;
        }
    } else if (!FitsSlot(type, slot, job == 12, arrow)) {
        return false;
    }
    u32 mask = ~0u;
    if (type != ITEM_ARROW) {
        mask = cItemDatabase::GetInstance()->GetItem(type, id)->GetJobMask();
    }
    if (!(mask & (1u << job))) {
        return false;
    }
    return true;
}

bool Inventory::CanEquip(s32 unit, s32 slot, s32 job, ItemType type, s32 id) {
    bool bow = slot == SLOT_LEFT_HAND && mEquipment[unit].mItems[SLOT_RIGHT_HAND].mType == ITEM_BOW;
    return CanEquipType(slot, job, type, id, bow);
}

bool Inventory::Equip(s32 unit, EquipSlot slot, s32 job, s32 index) {
    ItemType type;
    s32 id;
    if (!GetEquipment(1, index, &type, &id)) {
        return false;
    }
    if (!CanEquip(unit, slot, job, type, id)) {
        return false;
    }
    Equipment *equipped = &mEquipment[unit].mItems[slot];
    s32 start           = GetStartIndex(1, ITEM_KNIFE);
    if (InRange(equipped->mType, ITEM_KNIFE, ITEM_ACCESSORY)) {
        Equipment selected = mItems[start + index].mEquipment;
        RemoveEquipment(1, index);
        AddEquipment(equipped, 1);
        *equipped = selected;
    } else {
        *equipped = mItems[start + index].mEquipment;
        RemoveEquipment(1, index);
    }
    return true;
}

bool Inventory::Equip(s32 unit, s32 slot, s32 job, const Equipment *equipment) {
    if (!InRange(equipment->mType, ITEM_KNIFE, ITEM_ACCESSORY)) {
        return false;
    }
    if (!CanEquip(unit, slot, job, (ItemType) equipment->mType, equipment->mId)) {
        return false;
    }
    mEquipment[unit].mItems[slot] = *equipment;
    return true;
}

void Inventory::CopyToLeader(s32 src) {
    CopyEquipmentSet(0, src);
}

void Inventory::CopyEquipmentSet(s32 dst, s32 src) {
    memcpy(&mEquipment[dst], &mEquipment[src], sizeof(EquipmentSet));
}

void Inventory::CopyEquipment(s32 src, s32 dst) {
    memcpy(&mEquipment[dst], &sRecruitEquipment[src - 22], sizeof(EquipmentSet));
}

void Inventory::TransferEquipment(s32 unit, s32 dst) {
    CopyEquipmentSet(dst, unit);
    memset(&mEquipment[unit], 0, sizeof(EquipmentSet));
    RemoveBonuses(unit);
}

void Inventory::ClearEquipment(s32 unit) {
    memset(&mEquipment[unit], 0, sizeof(EquipmentSet));
    RemoveBonuses(unit);
}

bool Inventory::Unequip(s32 unit, s32 slot) {
    Equipment *equipped = &mEquipment[unit].mItems[slot];
    if (!InRange(equipped->mType, ITEM_KNIFE, ITEM_ACCESSORY)) {
        return false;
    }
    if (!AddEquipment(equipped, 1)) {
        return false;
    }
    equipped->mType = 0;
    return true;
}

Equipment *Inventory::GetEquipmentData(bool carried, s32 index) {
    InventoryEntry *entry = GetEquipmentEntry(carried, index);
    return entry == NULL ? &sEmptyEquipment : &entry->mEquipment;
}

bool Inventory::GetEquipment(bool carried, s32 index, ItemType *type, s32 *id) {
    if (type) {
        *type = ITEM_TYPE_COUNT;
    }
    if (id) {
        *id = 0;
    }
    InventoryEntry *entry = GetEquipmentEntry(carried, index);
    if (!entry) {
        return false;
    }
    if (type) {
        *type = (ItemType) entry->mEquipment.mType;
    }
    if (id) {
        *id = entry->mEquipment.mId;
    }
    return true;
}

s32 Inventory::GetRefine(bool carried, s32 index) {
    InventoryEntry *entry = GetEquipmentEntry(carried, index);
    return entry == NULL ? 0 : entry->mEquipment.mRefine;
}

s32 Inventory::GetEquipmentSlotCount(bool carried, s32 index) {
    InventoryEntry *entry = GetEquipmentEntry(carried, index);
    return entry == NULL ? 0 : GetCardSlotCount((ItemType) entry->mEquipment.mType, entry->mEquipment.mId);
}

s32 Inventory::GetEquipmentCard(bool carried, s32 index, s32 slot) {
    InventoryEntry *entry = GetEquipmentEntry(carried, index);
    if (!entry) {
        return 0;
    }
    u8 card = entry->mEquipment.mCards[slot];
    if (card == 0xFF || card == 0xFE) {
        card = 66;
    }
    return card;
}

s32 Inventory::CountEquipmentCards(bool carried, s32 index) {
    InventoryEntry *entry = GetEquipmentEntry(carried, index);
    return entry == NULL ? 0 : entry->mEquipment.CountCards();
}

bool Inventory::HasEmptySlot(bool carried, s32 index) {
    InventoryEntry *entry = GetEquipmentEntry(carried, index);
    return entry == NULL ? false : entry->mEquipment.HasEmptySlot();
}

s32 Inventory::FindEquipment(bool carried, s32 slot, s32 index, bool dualWield, bool arrow) {
    InventoryEntry *items;
    s32 count;
    GetItems(carried, &items, &count);
    InventoryEntry *entry = items + GetStartIndex(carried, ITEM_KNIFE);
    bool all              = slot == 8;
    s32 n                 = 0;
    s32 result            = carried ? 100 : 200;
    s32 size              = carried ? mCounts[2] : mStorageCounts[2];
    for (s32 i = 0; i < size; ++i, ++entry) {
        if (all || FitsSlot((ItemType) entry->mEquipment.mType, slot, dualWield, arrow)) {
            if (n++ == index) {
                result = i;
                break;
            }
        }
    }
    return result;
}

Equipment *Inventory::GetEquippedData(s32 unit, s32 slot) {
    return &mEquipment[unit].mItems[slot];
}

bool Inventory::GetEquippedItem(s32 unit, EquipSlot slot, ItemType *type, s32 *id) {
    if (type) {
        *type = ITEM_TYPE_COUNT;
    }
    if (id) {
        *id = 0;
    }
    Equipment *equipment = &mEquipment[unit].mItems[slot];
    if (InRange(equipment->mType, ITEM_KNIFE, ITEM_ACCESSORY)) {
        if (type) {
            *type = (ItemType) (*equipment).mType;
        }
        if (id) {
            *id = (*equipment).mId;
        }
        return true;
    }
    return false;
}

u8 Inventory::GetEquippedRefine(s32 unit, s32 slot) {
    Equipment *equipment = &mEquipment[unit].mItems[slot];
    if (InRange(equipment->mType, ITEM_KNIFE, ITEM_ACCESSORY)) {
        return equipment->mRefine;
    }
    return 0;
}

bool Inventory::HasEmptyEquippedSlot(s32 unit, s32 slot) {
    Equipment *equipment = &mEquipment[unit].mItems[slot];
    return equipment->mType == 0 ? false : equipment->HasEmptySlot();
}

s32 Inventory::GetEquippedCard(s32 unit, s32 slot, s32 index) {
    Equipment *equipment = &mEquipment[unit].mItems[slot];
    if (InRange(equipment->mType, ITEM_KNIFE, ITEM_ACCESSORY)) {
        u8 card = equipment->mCards[index];
        if (card == 0xFF || card == 0xFE) {
            card = 66;
        }
        return card;
    }
    return 66;
}

s32 Inventory::CountEquippedCards(s32 unit, s32 slot) {
    Equipment *equipment = &mEquipment[unit].mItems[slot];
    if (InRange(equipment->mType, ITEM_KNIFE, ITEM_ACCESSORY)) {
        return equipment->CountCards();
    }
    return 0;
}

bool Inventory::InsertEquippedCard(s32 unit, s32 slot, s32 index) {
    if (!mCards[index].mQuantity) {
        return false;
    }
    Equipment *equipment = &mEquipment[unit].mItems[slot];
    if (InRange(equipment->mType, ITEM_KNIFE, ITEM_ACCESSORY) && equipment->AddCard(mCards[index].mId)) {
        RemoveCard(index, 1);
        return true;
    }
    return false;
}

s32 Inventory::GetRefineCost(s32 unit, s32 slot) {
    Equipment *equipment = &mEquipment[unit].mItems[slot];
    if (!InRange(equipment->mType, ITEM_KNIFE, ITEM_ACCESSORY)) {
        return 0;
    }
    s32 level = equipment->mRefine;
    if (level >= 3) {
        return 0;
    }
    ItemType type = (ItemType) equipment->mType;
    s32 id        = equipment->mId;
    u8 group      = cItemDatabase::GetInstance()->GetItem(type, id)->GetGrade();
    if (group == 0) {
        return 0;
    }
    switch (type) {
        case ITEM_KNIFE:
        case ITEM_1H_SWORD:
        case ITEM_1H_SPEAR:
        case ITEM_1H_AX:
        case ITEM_CLUB:
        case ITEM_ROD:
        case ITEM_KATAR:
        case ITEM_BOOK:
            group--;
            break;
        case ITEM_2H_SWORD:
        case ITEM_2H_SPEAR:
        case ITEM_2H_AX:
        case ITEM_BOW:
            group += 3;
            break;
        case ITEM_ARROW:
            return 0;
        case ITEM_SHIELD:
        case ITEM_HELMET:
        case ITEM_ARMOR:
        case ITEM_CLOAK:
        case ITEM_SHOES:
        case ITEM_ACCESSORY:
            group = 8;
            break;
    }
    return sRefineData[group].mCosts[level];
}

bool Inventory::Refine(s32 smith, s32 unit, s32 slot) {
    Equipment *equipment = &mEquipment[unit].mItems[slot];
    if (!InRange(equipment->mType, ITEM_KNIFE, ITEM_ACCESSORY)) {
        return false;
    }
    s32 level = equipment->mRefine;
    if (level >= 3) {
        return false;
    }
    ItemType type = (ItemType) equipment->mType;
    s32 id        = equipment->mId;
    u8 group      = cItemDatabase::GetInstance()->GetItem(type, id)->GetGrade();
    if (group == 0) {
        return false;
    }

    s32 bonus       = 0;
    Ability *skills = gGameData->mUnits[0].mAbilities;
    for (s32 i = 0; i < 26; ++i) {
        if (skills[i].mSkillId == 114) {
            bonus = 2 * skills[i].mLevel + 4;
            break;
        }
    }
    switch (type) {
        case ITEM_KNIFE:
        case ITEM_1H_SWORD:
        case ITEM_1H_SPEAR:
        case ITEM_1H_AX:
        case ITEM_CLUB:
        case ITEM_ROD:
        case ITEM_KATAR:
        case ITEM_BOOK:
            group--;
            break;
        case ITEM_2H_SWORD:
        case ITEM_2H_SPEAR:
        case ITEM_2H_AX:
        case ITEM_BOW:
            group += 3;
            break;
        case ITEM_ARROW:
            return false;
        case ITEM_SHIELD:
        case ITEM_HELMET:
        case ITEM_ARMOR:
        case ITEM_CLOAK:
        case ITEM_SHOES:
        case ITEM_ACCESSORY:
            group = 8;
            break;
    }

    s32 chance = 0;
    switch (smith) {
        case 2:
            chance = sRefineData[group].mRates[0][level];
            break;
        case 1:
            chance = sRefineData[group].mRates[1][level];
            break;
        case 3:
            chance = sRefineData[group].mRates[2][level];
            break;
    }
    switch (sRules.mRefineCycle[mRefineIndex]) {
        case 0:
            chance += bonus;
            if (chance >= 100) {
                chance = 100;
            }
            break;
        case 1:
            chance = chance + bonus + 5;
            if (chance >= 100) {
                chance = 100;
            }
            break;
        case 2:
            chance = chance + bonus + 10;
            if (chance >= 100) {
                chance = 100;
            }
            break;
    }
    mRefineIndex = (mRefineIndex + 1) % 16;
    if (RandomRangeInclusive(0, 99) < chance) {
        equipment->mRefine++;
        return true;
    }
    return false;
}

void Inventory::BreakEquipment(s32 unit, EquipSlot slot) {
    mEquipment[unit].mItems[slot].mType = 0;
}

bool Inventory::CanUnequipAll(s32 unit) {
    s32 n = mEquipment[unit].Count();
    return n <= 100 - ItemCount();
}

bool Inventory::HasArrows(s32 unit) {
    if ((u32) unit >= 19) {
        return true;
    }
    Equipment *items = mEquipment[unit].mItems;
    if (items[SLOT_RIGHT_HAND].mType != ITEM_BOW) {
        return true;
    }
    if (items[SLOT_LEFT_HAND].mType == ITEM_ARROW) {
        return true;
    }
    return false;
}

// The stack limit has a separate maximum function in the original.
static s32 MaxStackLimit(s32 a, s32 b);

void Inventory::UpdateStackLimit() {
    mStackLimit    = 20;
    GameData *game = gGameData;
    bool multi     = false;
    if (Multiplayer::GetInstance()) {
        multi = true;
        if (Multiplayer::GetInstance()->mMode != Multiplayer::MODE_LOCAL &&
            Multiplayer::GetInstance()->mMode != Multiplayer::MODE_WIFI) {
            multi = false;
        }
    }
    if (multi) {
        s32 player = 0;
        if (Multiplayer::GetInstance()) {
            player = Multiplayer::GetInstance()->GetLocalId();
        }
        mStackLimit = UnitStackLimit(game->mPartyIds[(u8) player]);
    } else {
        for (s32 i = 0; i < 3; ++i) {
            s32 unit = game->mPartyIds[(u8) i];
            if (unit != -1) {
                mStackLimit = MaxStackLimit(mStackLimit, UnitStackLimit(unit));
            }
        }
    }
}

static s32 MaxStackLimit(s32 a, s32 b) {
    return a < b ? b : a;
}

s32 Inventory::UnitStackLimit(s32 unit) {
    cUnit *data = GetGameData()->GetUnit(unit);
    u8 count    = data->mAbilityCount;
    s32 i;
    Ability *skills = data->mAbilities;
    for (i = 0; i < count; ++i) {
        if (skills[i].mSkillId == 108 && skills[i].mLevel != 255) {
            return sStackLimits[skills[i].mLevel - 1];
        }
    }
    return 20;
}

const char *Inventory::GetItemName(ItemType type, s32 id) {
    return cItemDatabase::GetInstance()->GetItem(type, id)->GetName();
}

s32 Inventory::GetEquipmentNameId(ItemType type, s32 id) {
    if (type >= ITEM_SHIELD && type <= ITEM_ACCESSORY) {
        id = (u32) id / 2;
    } else if (type >= ITEM_KNIFE && type <= ITEM_BOOK) {
        id = (u32) id / 5;
    }
    // Each group follows the names for every preceding item type.
    switch (type) {
        case ITEM_ACCESSORY:
            id += 8;
        case ITEM_SHOES:
            id += 8;
        case ITEM_CLOAK:
            id += 27;
        case ITEM_ARMOR:
            id += 31;
        case ITEM_HELMET:
            id += 5;
        case ITEM_SHIELD:
            id += 20;
        case ITEM_ARROW:
            id += 12;
        case ITEM_BOOK:
            id += 13;
        case ITEM_KATAR:
            id += 13;
        case ITEM_BOW:
            id += 10;
        case ITEM_ROD:
            id += 16;
        case ITEM_CLUB:
            id += 11;
        case ITEM_2H_AX:
            id += 5;
        case ITEM_1H_AX:
            id += 13;
        case ITEM_2H_SPEAR:
            id += 8;
        case ITEM_1H_SPEAR:
            id += 13;
        case ITEM_2H_SWORD:
            id += 26;
        case ITEM_1H_SWORD:
            id += 29;
    }
    return id;
}

u32 Inventory::GetCardSlotCount(ItemType type, s32 id) {
    return cItemDatabase::GetInstance()->GetItem(type, id)->GetCardSlots();
}

bool Inventory::AddEventItem(s32 id, bool notify) {
    if (mEventItems[id / 8] & sEventBits[id % 8]) {
        return false;
    }
    mEventItems[id / 8] |= sEventBits[id % 8];
    ++mCounts[4];
    if (notify) {
        MenuManager::GetInstance()->mNewItem = notify;
    }
    return true;
}

bool Inventory::RemoveEventItem(s32 id) {
    u8 mask = sEventBits[id % 8];
    if (!(mEventItems[id / 8] & mask)) {
        return false;
    }
    mEventItems[id / 8] &= ~mask;
    --mCounts[4];
    return true;
}

bool Inventory::HasEventItem(s32 id) {
    return (mEventItems[id / 8] & sEventBits[id % 8]) != 0;
}

s32 Inventory::ListEventItems(s32 *ids) {
    s32 count = 0;
    for (s32 i = 0; i < 75; i++) {
        if (HasEventItem(i)) {
            ids[count++] = i;
        }
    }
    return count;
}

bool Inventory::FindCard(s32 id, s32 *index) {
    s32 low  = 0;
    s32 high = mCounts[3] - 1;
    while (low <= high) {
        s32 mid = (low + high) / 2;
        if (mCards[mid].mId > (u8) id) {
            high = mid - 1;
        } else if (mCards[mid].mId < (u8) id) {
            low = mid + 1;
        } else {
            *index = mid;
            return true;
        }
    }
    *index = low;
    return false;
}

void Inventory::InsertCard(s32 index, s32 id) {
    for (s32 i = mCounts[3] - 1; i >= index; --i) {
        mCards[i + 1] = mCards[i];
    }
    mCards[index].mId       = id;
    mCards[index].mQuantity = 0;
}

void Inventory::EraseCard(s32 index) {
    s32 count = mCounts[3];
    for (s32 i = index + 1; i < count; ++i) {
        mCards[i - 1] = mCards[i];
    }
    if (count > 0) {
        mCards[count - 1].mId       = 0xFF;
        mCards[count - 1].mQuantity = 0;
    }
}

bool Inventory::AddCard(s32 id, s32 quantity, bool notify) {
    s32 limit = mStackLimit;
    s32 index;
    if (FindCard(id, &index)) {
        if (mCards[index].mQuantity >= limit) {
            return false;
        }
    } else {
        InsertCard(index, id);
        IncrementCount(ITEM_CARD);
    }
    mCards[index].Add(quantity, limit);
    if (notify) {
        MenuManager::GetInstance()->mNewCard = notify;
    }
    return true;
}

bool Inventory::RemoveCard(s32 index, s32 quantity) {
    if (mCards[index].mId == 0xff) {
        return false;
    }
    if (mCards[index].Remove(quantity)) {
        EraseCard(index);
        DecrementCount(ITEM_CARD);
    }
    return true;
}

s32 Inventory::GetCardId(s32 index) {
    if (index < mCounts[3]) {
        return mCards[index].mId;
    }
    return 66;
}

s32 Inventory::GetCardCount(s32 index) {
    return mCards[index].mQuantity;
}

s32 Inventory::GetCardIndex(s32 id) {
    s32 index;
    if (FindCard(id, &index)) {
        return index;
    }
    return 66;
}

s32 Inventory::GetCardQuantity(s32 id) {
    s32 index;
    if (FindCard(id, &index)) {
        return mCards[index].mQuantity;
    }
    return 0;
}

bool Inventory::InsertStoredCard(s32 cardIndex, s32 itemIndex) {
    if (!mCards[cardIndex].mQuantity) {
        return false;
    }
    InventoryEntry *items;
    s32 count;
    GetItems(1, &items, &count);
    InventoryEntry *entry = &items[itemIndex + GetStartIndex(1, ITEM_KNIFE)];
    if (entry->mGroup >= InventoryEntry::EMPTY || entry->mGroup != InventoryEntry::EQUIPMENT) {
        return false;
    }

    if (entry->mEquipment.AddCard(mCards[cardIndex].mId)) {
        RemoveCard(cardIndex, 1);
        return true;
    }
    return false;
}

s32 Inventory::ListCompatibleCards(ItemType type, s32 *indices) {
    s32 slot         = sSlotTypes[type];
    s32 count        = 0;
    CardStack *cards = mCards;
    for (s32 i = 0; i < mCounts[3]; ++i, ++cards) {
        u8 id        = cards->mId;
        s32 cardSlot = cItemDatabase::GetInstance()->GetItem(ITEM_CARD, id)->GetCardSlotType();
        if (cardSlot == slot) {
            indices[count++] = i;
        }
    }
    return count;
}

bool Inventory::RemoveBonuses(s32 unit) {
    for (s32 i = 0; i < 4; i++) {
        if (sBonuses[i].mUnit == unit) {
            sBonuses[i].mUnit = 19;
            sBonuses[i].Clear();
            return true;
        }
    }
    return false;
}

void Inventory::ClearInactiveBonuses() {
    s32 party[3];
    GameData *game = gGameData;
    for (s32 i = 0; i < 3; ++i) {
        party[i] = game->mPartyIds[(u8) i];
    }
    for (s32 i = 0; i < 4; ++i) {
        s32 unit = sBonuses[i].mUnit;
        if (unit == 19) {
            continue;
        }
        bool found = false;
        for (s32 j = 0; j < 3; ++j) {
            if (party[j] >= 0 && unit == party[j]) {
                found = true;
                break;
            }
        }
        if (!found) {
            sBonuses[i].mUnit = 19;
            sBonuses[i].Clear();
        }
    }
}

bool Inventory::UpdateBonuses(s32 unit, EquipmentSet *equipment) {
    if ((u32) unit >= 19) {
        return true;
    }
    s32 index = 4;
    if (!equipment) {
        ClearInactiveBonuses();
        for (s32 i = 0; i < 4; i++) {
            if (sBonuses[i].mUnit == unit) {
                sBonuses[i].Clear();
                index = i;
                break;
            }
        }
        if (index == 4) {
            for (s32 i = 0; i < 4; i++) {
                if (sBonuses[i].mUnit == 19) {
                    sBonuses[i].Clear();
                    index = i;
                    break;
                }
            }
        }
    } else {
        sBonuses[4].Clear();
    }
    sBonuses[index].mUnit = unit;
    s32 i;
    cItemDatabase *database = cItemDatabase::GetInstance();
    if (!equipment) {
        equipment = &mEquipment[unit];
    }
    for (i = 0; i < 8; i++) {
        Equipment *item = &equipment->mItems[i];
        if (InRange(item->mType, ITEM_KNIFE, ITEM_ACCESSORY)) {
            u32 bonus = database->GetItem((ItemType) item->mType, item->mId)->GetBonusId();
            if (bonus) {
                AddBonuses(index, bonus);
            }
            for (s32 j = 0; j < 4; j++) {
                u8 card = item->mCards[j];
                if (card == 0xff || card == 0xfe) {
                    continue;
                }
                bonus = database->GetItem(ITEM_CARD, card)->GetBonusId();
                if (bonus) {
                    AddBonuses(index, bonus);
                }
            }
        }
    }
    return true;
}

void Inventory::AddBonuses(s32 index, s32 bonus) {
    s16 values[3][2];
    GetBonusValues(bonus, values[0]);
    EquipmentBonuses *entry = &sBonuses[index];
    for (s32 i = 0; i < 3; i++) {
        if (values[i][0] == 0) {
            break;
        }
        entry->Add(values[i][0], values[i][1]);
    }
}

s32 Inventory::GetEquipmentBonus(s32 unit, s32 type, bool preview) {
    if ((u32) unit >= 19) {
        return 0;
    }
    if (preview) {
        return sBonuses[4].Get(type);
    }
    for (s32 i = 0; i < 4; ++i) {
        if (sBonuses[i].mUnit == unit) {
            return sBonuses[i].Get(type);
        }
    }
    return 0;
}

s32 Inventory::RecoveryAmount(s32 rate, s32 id) {
    s32 percent = sConsumptionEffects[id].mRate;
    return sConsumptionEffects[id].mBase + percent * rate / 100;
}

void Inventory::GetBonusValues(s32 bonus, s16 *values) {
    for (s32 i = 0; i < 6; ++i) {
        values[i] = sEquipmentBonuses[bonus][i];
    }
}

EquipmentBonuses::EquipmentBonuses() {
    mUnit = 19;
    Clear();
}
