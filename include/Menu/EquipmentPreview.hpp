#pragma once

#include "Character/cCharacter.hpp"
#include "Character/cChrParam.hpp"
#include "Item/Inventory.hpp"
#include "Menu/MenuManager.hpp"
#include "System/GameData.hpp"
#include <string.h>

// These menus each link their own copy. The menu type keeps the symbols distinct across overlays.
template <class Menu> class EquipmentPreview {
public:
    static bool CanEquip(u8 slot, ItemType type, s32 id);
    static void Preview(u8 slot, EquipSlot index, Equipment item, const EquipmentSet *current);
    static void Compare(u8 slot, EquipSlot index, Equipment item, bool *up, bool *down);
    static bool IsEquipped(u8 slot, ItemType type, u8 id);
    static EquipSlot ChooseSlot(u8 slot, ItemType type);
    static bool CanPreview(u8 slot, ItemType type);
    static u16 PreviewAttack(u8 slot, EquipSlot hand, Equipment item);
};

template <class Menu> bool EquipmentPreview<Menu>::CanEquip(u8 slot, ItemType type, s32 id) {
    cCharacter *character = data_020ddb08->GetCharacter(slot);
    if (type == ITEM_TYPE_COUNT || !character) {
        return false;
    }
    if (character->GetAppearance().mUnk_00 == 1 && type == ITEM_HELMET && data_020ddb30->mProgress < 1400) {
        return false;
    }
    bool arrow     = character->IsType4();
    s32 job        = character->mJob;
    Inventory *inv = Inventory::GetInstance();
    return inv->CanEquipType(SLOT_ARROW, job, type, id, arrow);
}

template <class Menu>
void EquipmentPreview<Menu>::Preview(u8 slot, EquipSlot index, Equipment item, const EquipmentSet *current) {
    UnitStats stats;
    EquipmentSet set;
    StatModifiers bonuses, rates;
    cCharacter *character = data_020ddb08->GetCharacter(slot);
    if (!character) {
        return;
    }
    memcpy(&set, current, sizeof(set));
    u32 unit = character->GetAppearance().mUnk_00;

    set.mItems[index] = item;
    if (item.mType == ITEM_2H_SWORD || item.mType == ITEM_2H_SPEAR || item.mType == ITEM_2H_AX || item.mType == ITEM_KATAR ||
        (item.mType == ITEM_BOW && set.mItems[SLOT_LEFT_HAND].mType != ITEM_ARROW)) {
        memset(&set.mItems[SLOT_LEFT_HAND], 0, sizeof(Equipment));
    }
    if (item.mType == ITEM_SHIELD) {
        u8 right = set.mItems[SLOT_RIGHT_HAND].mType;
        if (right == ITEM_2H_SWORD || right == ITEM_2H_SPEAR || right == ITEM_2H_AX || right == ITEM_BOW ||
            right == ITEM_KATAR) {
            memset(&set.mItems[SLOT_RIGHT_HAND], 0, sizeof(Equipment));
        }
    }

    Inventory *inventory = Inventory::GetInstance();
    inventory->func_02094860(unit, &set);

    u8 id                 = character->GetId();
    cChrParam *parameters = cChrParam::GetInstance();
    parameters->func_0205cdb8(&bonuses, id, &set, false, true, true);
    id         = character->GetId();
    parameters = cChrParam::GetInstance();
    parameters->func_0205da28(&rates, id, &set, false);
    character->mStats.GetBase(&stats);
    s32 job    = character->mJob;
    parameters = cChrParam::GetInstance();
    parameters->func_0205ccdc(&stats, &bonuses, &rates, job, set.mItems[SLOT_LEFT_HAND].mType,
                              set.mItems[SLOT_RIGHT_HAND].mType, set.mItems[SLOT_RIGHT_HAND].mType == ITEM_BOW, false);
    MenuManager::GetInstance()->SetBaseStats(&stats);
    MenuManager::GetInstance()->SetBonuses(&bonuses);
    MenuManager::GetInstance()->SetRates(&rates);
}

template <class Menu> void EquipmentPreview<Menu>::Compare(u8 slot, EquipSlot index, Equipment item, bool *up, bool *down) {
    u8 i;
    UnitStats base, newBase;
    StatModifiers mods, rates, rateBonuses, newRateBonuses, rawRates, newRates, newMods;
    EquipmentSet set;
    s32 hpSp[4];
    s16 values[14];
    s16 extra[6];
    cCharacter *character = data_020ddb08->GetCharacter(slot);
    if (!character) {
        return;
    }
    MenuManager::GetInstance();
    cChrParam *params = cChrParam::GetInstance();
    u32 unit          = character->GetAppearance().mUnk_00;
    for (i = 0; i < 8; ++i) {
        s32 id        = character->GetAppearance().mUnk_00;
        set.mItems[i] = *Inventory::GetInstance()->GetEquippedData(id, i);
    }

    set.mItems[index] = item;
    if (item.mType == ITEM_2H_SWORD || item.mType == ITEM_2H_SPEAR || item.mType == ITEM_2H_AX || item.mType == ITEM_KATAR ||
        (item.mType == ITEM_BOW && set.mItems[SLOT_LEFT_HAND].mType != ITEM_ARROW)) {
        memset(&set.mItems[SLOT_LEFT_HAND], 0, sizeof(Equipment));
    }
    if (item.mType == ITEM_SHIELD) {
        u8 right = set.mItems[SLOT_RIGHT_HAND].mType;
        if (right == ITEM_2H_SWORD || right == ITEM_2H_SPEAR || right == ITEM_2H_AX || right == ITEM_BOW ||
            right == ITEM_KATAR) {
            memset(&set.mItems[SLOT_RIGHT_HAND], 0, sizeof(Equipment));
        }
    }

    Inventory *inventory = Inventory::GetInstance();
    inventory->func_02094860(unit, &set);
    params->func_0205cdb8(&newMods, character->GetId(), &set, false, true, true);
    params->func_0205da28(&newRates, character->GetId(), &set, false);
    character->mStats.GetBase(&newBase);
    params->func_0205ccdc(&newBase, &newMods, &newRates, character->mJob, set.mItems[SLOT_LEFT_HAND].mType,
                          set.mItems[SLOT_RIGHT_HAND].mType, set.mItems[SLOT_RIGHT_HAND].mType == ITEM_BOW, false);
    character->mStats.GetBase(&base);
    character->mStats.GetBonuses(&mods);
    character->mStats.GetRates(&rates);
    params->func_0205cdb8(&mods, character->GetId(), NULL, false, true, true);
    params->func_0205da28(&rawRates, character->GetId(), NULL, false);
    // The preview uses the original base stats for both rate calculations.
    params->func_0205dae0(&base, &mods, &rawRates, &rateBonuses);
    params->func_0205dae0(&base, &newMods, &newRates, &newRateBonuses);
    params->func_0205cbd4(&base, &mods, &rates, character->GetId(), character->IsType4(), 0);

    hpSp[0]   = newBase.mHp - base.mHp;
    hpSp[1]   = (newBase.mMaxHp + newRateBonuses.mUnk_00) - (base.mMaxHp + rateBonuses.mUnk_00);
    hpSp[2]   = newBase.mSp - base.mSp;
    hpSp[3]   = (newBase.mMaxSp + newRateBonuses.mUnk_02) - (base.mMaxSp + rateBonuses.mUnk_02);
    values[0] = newBase.mStr - base.mStr;
    values[1] = newBase.mAgi - base.mAgi;
    values[2] = newBase.mVit - base.mVit;
    values[3] = newBase.mInt - base.mInt;
    values[4] = newBase.mDex - base.mDex;
    values[5] = newBase.mLuk - base.mLuk;
    values[6] =
        (newBase.mUnk_2C + newMods.mUnk_10 + newRateBonuses.mUnk_10) - (base.mUnk_2C + mods.mUnk_10 + rateBonuses.mUnk_10);
    values[7] = (newBase.mUnk_30 + newMods.mUnk_12 + newRateBonuses.mUnk_12 + newBase.mVit + newMods.mVit) -
                (base.mUnk_30 + mods.mUnk_12 + rateBonuses.mUnk_12 + base.mVit + mods.mVit);
    values[8] =
        (newBase.mUnk_32 + newMods.mUnk_14 + newRateBonuses.mUnk_14) - (base.mUnk_32 + mods.mUnk_14 + rateBonuses.mUnk_14);
    values[9] = (newBase.mUnk_36 + newMods.mUnk_18 + newRateBonuses.mUnk_18 + newBase.mInt + newMods.mInt) -
                (base.mUnk_36 + mods.mUnk_18 + rateBonuses.mUnk_18 + base.mInt + mods.mInt);
    values[10] =
        (newBase.mUnk_38 + newMods.mUnk_1A + newRateBonuses.mUnk_1A) - (base.mUnk_38 + mods.mUnk_1A + rateBonuses.mUnk_1A);
    values[11] =
        (newBase.mUnk_3A + newMods.mUnk_1C + newRateBonuses.mUnk_1C) - (base.mUnk_3A + mods.mUnk_1C + rateBonuses.mUnk_1C);
    values[12] =
        (newBase.mUnk_3E + newMods.mUnk_20 + newRateBonuses.mUnk_20) - (base.mUnk_3E + mods.mUnk_20 + rateBonuses.mUnk_20);
    values[13] =
        (newBase.mUnk_40 + newMods.mUnk_22 + newRateBonuses.mUnk_22) - (base.mUnk_40 + mods.mUnk_22 + rateBonuses.mUnk_22);
    extra[0] = (newMods.mUnk_04 + newRateBonuses.mUnk_04) - (mods.mUnk_04 + rateBonuses.mUnk_04);
    extra[1] = (newMods.mAgi + newRateBonuses.mAgi) - (mods.mAgi + rateBonuses.mAgi);
    extra[2] = (newMods.mVit + newRateBonuses.mVit) - (mods.mVit + rateBonuses.mVit);
    extra[3] = (newMods.mInt + newRateBonuses.mInt) - (mods.mInt + rateBonuses.mInt);
    extra[4] = (newMods.mDex + newRateBonuses.mDex) - (mods.mDex + rateBonuses.mDex);
    extra[5] = (newMods.mLuk + newRateBonuses.mLuk) - (mods.mLuk + rateBonuses.mLuk);

    bool increase = false, decrease = false;
    for (u8 i = 0; i < 4; ++i) {
        if (hpSp[i] > 0) {
            increase = true;
        }
        if (hpSp[i] < 0) {
            decrease = true;
        }
    }
    for (u8 i = 0; i < 14; ++i) {
        if (values[i] > 0) {
            increase = true;
        }
        if (values[i] < 0) {
            decrease = true;
        }
    }
    for (u8 i = 0; i < 6; ++i) {
        if (extra[i] > 0) {
            increase = true;
        }
        if (extra[i] < 0) {
            decrease = true;
        }
    }
    *up   = increase;
    *down = decrease;
}

template <class Menu> bool EquipmentPreview<Menu>::IsEquipped(u8 slot, ItemType type, u8 id) {
    cCharacter *character = data_020ddb08->GetCharacter(slot);
    if (!character) {
        return false;
    }
    for (u8 i = 0; i < 8; ++i) {
        s32 unit           = character->GetAppearance().mUnk_00;
        Equipment equipped = *Inventory::GetInstance()->GetEquippedData(unit, i);
        if (equipped.mType == type && equipped.mId == id) {
            return true;
        }
    }
    return false;
}

template <class Menu> EquipSlot EquipmentPreview<Menu>::ChooseSlot(u8 slot, ItemType type) {
    // Called only for equippable item types.
    EquipSlot result;
    cCharacter *character = data_020ddb08->GetCharacter(slot);
    if (!character) {
        return SLOT_RIGHT_HAND;
    }
    s32 job = character->GetAppearance().mJob % 17;
    // A dual wielder with both hands full keeps the stronger of the two possible loadouts.
    if (job == 12 && (type == ITEM_KNIFE || type == ITEM_1H_SWORD || type == ITEM_1H_AX)) {
        Equipment right = *Inventory::GetInstance()->GetEquippedData(slot, SLOT_RIGHT_HAND);
        if (!right.mType || right.mType == ITEM_KATAR) {
            return SLOT_RIGHT_HAND;
        }
        Equipment left = *Inventory::GetInstance()->GetEquippedData(slot, SLOT_LEFT_HAND);
        if (!left.mType || right.mType == ITEM_SHIELD) {
            return SLOT_LEFT_HAND;
        }
        Equipment knife;
        knife.Init(ITEM_KNIFE, 0);
        u16 a = PreviewAttack(slot, SLOT_RIGHT_HAND, knife);
        u16 b = PreviewAttack(slot, SLOT_LEFT_HAND, knife);
        return a >= b ? SLOT_RIGHT_HAND : SLOT_LEFT_HAND;
    }
    switch (type) {
        case ITEM_KNIFE:
        case ITEM_1H_SWORD:
        case ITEM_2H_SWORD:
        case ITEM_1H_SPEAR:
        case ITEM_2H_SPEAR:
        case ITEM_1H_AX:
        case ITEM_2H_AX:
        case ITEM_CLUB:
        case ITEM_ROD:
        case ITEM_BOW:
        case ITEM_KATAR:
        case ITEM_BOOK:
            result = SLOT_RIGHT_HAND;
            break;
        case ITEM_ARROW:
        case ITEM_SHIELD:
            result = SLOT_LEFT_HAND;
            break;
        case ITEM_HELMET:
            result = SLOT_HELMET;
            break;
        case ITEM_ARMOR:
            result = SLOT_ARMOR;
            break;
        case ITEM_CLOAK:
            result = SLOT_CLOAK;
            break;
        case ITEM_SHOES:
            result = SLOT_SHOES;
            break;
        case ITEM_ACCESSORY: {
            Equipment accessory = *Inventory::GetInstance()->GetEquippedData(slot, SLOT_ACCESSORY_1);
            if (!accessory.mType) {
                result = SLOT_ACCESSORY_1;
            } else {
                accessory = *Inventory::GetInstance()->GetEquippedData(slot, SLOT_ACCESSORY_2);
                if (!accessory.mType) {
                    result = SLOT_ACCESSORY_2;
                } else {
                    result = SLOT_ACCESSORY_1;
                }
            }
            break;
        }
    }
    return result;
}

template <class Menu> bool EquipmentPreview<Menu>::CanPreview(u8 slot, ItemType type) {
    return true;
}

template <class Menu> u16 EquipmentPreview<Menu>::PreviewAttack(u8 slot, EquipSlot hand, Equipment item) {
    UnitStats stats;
    EquipmentSet set;
    StatModifiers bonuses, rates;
    cCharacter *character = data_020ddb08->GetCharacter(slot);
    for (u8 i = 0; i < 8; ++i) {
        s32 id        = character->GetAppearance().mUnk_00;
        set.mItems[i] = *Inventory::GetInstance()->GetEquippedData(id, i);
    }
    u32 unit         = character->GetAppearance().mUnk_00;
    set.mItems[hand] = item;
    if (item.mType == ITEM_2H_SWORD || item.mType == ITEM_2H_SPEAR || item.mType == ITEM_2H_AX || item.mType == ITEM_BOW ||
        item.mType == ITEM_KATAR) {
        memset(&set.mItems[SLOT_LEFT_HAND], 0, sizeof(Equipment));
    }

    Inventory *inventory = Inventory::GetInstance();
    inventory->func_02094860(unit, &set);

    u8 id                 = character->GetId();
    cChrParam *parameters = cChrParam::GetInstance();
    parameters->func_0205cdb8(&bonuses, id, &set, false, true, true);
    id         = character->GetId();
    parameters = cChrParam::GetInstance();
    parameters->func_0205da28(&rates, id, &set, false);
    character->mStats.GetBase(&stats);
    s32 job    = character->mJob;
    parameters = cChrParam::GetInstance();
    parameters->func_0205ccdc(&stats, &bonuses, &rates, job, set.mItems[SLOT_LEFT_HAND].mType,
                              set.mItems[SLOT_RIGHT_HAND].mType, set.mItems[SLOT_RIGHT_HAND].mType == ITEM_BOW, false);
    return stats.mUnk_2C + bonuses.mUnk_10 + rates.mUnk_10;
}
