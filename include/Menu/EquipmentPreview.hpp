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
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    if (type == ITEM_TYPE_COUNT || !character) {
        return false;
    }
    if (character->GetAppearance().mUnitId == 1 && type == ITEM_HELMET && gGameData->mProgress < 1400) {
        return false;
    }
    bool arrow     = character->UsesBow();
    s32 job        = character->mJob;
    Inventory *inv = Inventory::GetInstance();
    return inv->CanEquipType(SLOT_ARROW, job, type, id, arrow);
}

template <class Menu>
void EquipmentPreview<Menu>::Preview(u8 slot, EquipSlot index, Equipment item, const EquipmentSet *current) {
    UnitStats stats;
    EquipmentSet set;
    StatModifiers bonuses, rates;
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    if (!character) {
        return;
    }
    memcpy(&set, current, sizeof(set));
    u32 unit = character->GetAppearance().mUnitId;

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
    inventory->UpdateBonuses(unit, &set);

    u8 id                 = character->GetId();
    cChrParam *parameters = cChrParam::GetInstance();
    parameters->CalcBonuses(&bonuses, id, &set, false, true, true);
    id         = character->GetId();
    parameters = cChrParam::GetInstance();
    parameters->CalcRates(&rates, id, &set, false);
    character->mStats.GetBase(&stats);
    s32 job    = character->mJob;
    parameters = cChrParam::GetInstance();
    parameters->CalcStats(&stats, &bonuses, &rates, job, set.mItems[SLOT_LEFT_HAND].mType, set.mItems[SLOT_RIGHT_HAND].mType,
                          set.mItems[SLOT_RIGHT_HAND].mType == ITEM_BOW, false);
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
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    if (!character) {
        return;
    }
    MenuManager::GetInstance();
    cChrParam *params = cChrParam::GetInstance();
    u32 unit          = character->GetAppearance().mUnitId;
    for (i = 0; i < 8; ++i) {
        s32 id        = character->GetAppearance().mUnitId;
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
    inventory->UpdateBonuses(unit, &set);
    params->CalcBonuses(&newMods, character->GetId(), &set, false, true, true);
    params->CalcRates(&newRates, character->GetId(), &set, false);
    character->mStats.GetBase(&newBase);
    params->CalcStats(&newBase, &newMods, &newRates, character->mJob, set.mItems[SLOT_LEFT_HAND].mType,
                      set.mItems[SLOT_RIGHT_HAND].mType, set.mItems[SLOT_RIGHT_HAND].mType == ITEM_BOW, false);
    character->mStats.GetBase(&base);
    character->mStats.GetBonuses(&mods);
    character->mStats.GetRates(&rates);
    params->CalcBonuses(&mods, character->GetId(), NULL, false, true, true);
    params->CalcRates(&rawRates, character->GetId(), NULL, false);
    // The preview uses the original base stats for both rate calculations.
    params->CalcRateBonuses(&base, &mods, &rawRates, &rateBonuses);
    params->CalcRateBonuses(&base, &newMods, &newRates, &newRateBonuses);
    params->CalcCharacterStats(&base, &mods, &rates, character->GetId(), character->UsesBow(), 0);

    hpSp[0]   = newBase.mHp - base.mHp;
    hpSp[1]   = (newBase.mMaxHp + newRateBonuses.mMaxHp) - (base.mMaxHp + rateBonuses.mMaxHp);
    hpSp[2]   = newBase.mSp - base.mSp;
    hpSp[3]   = (newBase.mMaxSp + newRateBonuses.mMaxSp) - (base.mMaxSp + rateBonuses.mMaxSp);
    values[0] = newBase.mStr - base.mStr;
    values[1] = newBase.mAgi - base.mAgi;
    values[2] = newBase.mVit - base.mVit;
    values[3] = newBase.mInt - base.mInt;
    values[4] = newBase.mDex - base.mDex;
    values[5] = newBase.mLuk - base.mLuk;
    values[6] = (newBase.mMinAttack + newMods.mAttack + newRateBonuses.mAttack) -
                (base.mMinAttack + mods.mAttack + rateBonuses.mAttack);
    values[7] = (newBase.mDefense + newMods.mDefense + newRateBonuses.mDefense + newBase.mVit + newMods.mVit) -
                (base.mDefense + mods.mDefense + rateBonuses.mDefense + base.mVit + mods.mVit);
    values[8] = (newBase.mMinMagicAttack + newMods.mMagicAttack + newRateBonuses.mMagicAttack) -
                (base.mMinMagicAttack + mods.mMagicAttack + rateBonuses.mMagicAttack);
    values[9] = (newBase.mMagicDefense + newMods.mMagicDefense + newRateBonuses.mMagicDefense + newBase.mInt + newMods.mInt) -
                (base.mMagicDefense + mods.mMagicDefense + rateBonuses.mMagicDefense + base.mInt + mods.mInt);
    values[10] = (newBase.mHit + newMods.mHit + newRateBonuses.mHit) - (base.mHit + mods.mHit + rateBonuses.mHit);
    values[11] = (newBase.mFlee + newMods.mFlee + newRateBonuses.mFlee) - (base.mFlee + mods.mFlee + rateBonuses.mFlee);
    values[12] = (newBase.mCritical + newMods.mCritical + newRateBonuses.mCritical) -
                 (base.mCritical + mods.mCritical + rateBonuses.mCritical);
    values[13] = (newBase.mAttackSpeed + newMods.mAttackSpeed + newRateBonuses.mAttackSpeed) -
                 (base.mAttackSpeed + mods.mAttackSpeed + rateBonuses.mAttackSpeed);
    extra[0] = (newMods.mStr + newRateBonuses.mStr) - (mods.mStr + rateBonuses.mStr);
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
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    if (!character) {
        return false;
    }
    for (u8 i = 0; i < 8; ++i) {
        s32 unit           = character->GetAppearance().mUnitId;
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
    cCharacter *character = gCharacterManager->GetCharacter(slot);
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
        // Original bug: this tests the right hand, but only the left one can hold a shield.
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
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    for (u8 i = 0; i < 8; ++i) {
        s32 id        = character->GetAppearance().mUnitId;
        set.mItems[i] = *Inventory::GetInstance()->GetEquippedData(id, i);
    }
    u32 unit         = character->GetAppearance().mUnitId;
    set.mItems[hand] = item;
    if (item.mType == ITEM_2H_SWORD || item.mType == ITEM_2H_SPEAR || item.mType == ITEM_2H_AX || item.mType == ITEM_BOW ||
        item.mType == ITEM_KATAR) {
        memset(&set.mItems[SLOT_LEFT_HAND], 0, sizeof(Equipment));
    }

    Inventory *inventory = Inventory::GetInstance();
    inventory->UpdateBonuses(unit, &set);

    u8 id                 = character->GetId();
    cChrParam *parameters = cChrParam::GetInstance();
    parameters->CalcBonuses(&bonuses, id, &set, false, true, true);
    id         = character->GetId();
    parameters = cChrParam::GetInstance();
    parameters->CalcRates(&rates, id, &set, false);
    character->mStats.GetBase(&stats);
    s32 job    = character->mJob;
    parameters = cChrParam::GetInstance();
    parameters->CalcStats(&stats, &bonuses, &rates, job, set.mItems[SLOT_LEFT_HAND].mType, set.mItems[SLOT_RIGHT_HAND].mType,
                          set.mItems[SLOT_RIGHT_HAND].mType == ITEM_BOW, false);
    return stats.mMinAttack + bonuses.mAttack + rates.mAttack;
}
