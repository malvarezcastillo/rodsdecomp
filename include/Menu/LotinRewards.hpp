#pragma once

#include "Character/cCharacter.hpp"
#include "Item/Inventory.hpp"
#include "Menu/MenuManager.hpp"
#include "Script/CFlag.hpp"
#include "Script/LuaScript.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/Random.hpp"
#include "System/SaveData.hpp"
#include "System/SaveManager.hpp"

#include <stdio.h>
#include <string.h>

namespace MultiMenu {
    inline void SetPartyDisplay(MenuManager *menu, bool enabled) {
        menu->mPartyEnabled[0] = enabled;
        menu->mPartyEnabled[1] = enabled;
        menu->mPartyEnabled[2] = enabled;
    }

    inline void RestoreParty(bool networked) {
        u32 i;
        cCharacterManager *characters = gCharacterManager;
        for (i = 0; i < 32; ++i) {
            cCharacter *character = characters->GetCharacter(i);
            if (character) {
                if (character->IsDead()) {
                    character->Revive(9999, networked);
                }
                character->mStats.Refresh(0xFFFF, 0xFFFF);
            }
        }
        SetPartyDisplay(MenuManager::GetInstance(), true);
        for (u8 i = 0; i < 3; ++i) {
            MenuManager::GetInstance()->mPartyStatsUp[i]   = 0;
            MenuManager::GetInstance()->mPartyStatsDown[i] = 0;
            MenuManager::GetInstance()->mPartyEquipped[i]  = 0;
        }
        if (gGameData->mFloor == 15) {
            gGameData->mFlags->Set(GameData::FLAG_TOWER_15_CLEARED);
        } else if (gGameData->mFloor == 30) {
            gGameData->mFlags->Set(GameData::FLAG_TOWER_30_CLEARED);
        }
    }

    struct LotinItem {
        /* 00 */ ItemType mType;
        /* 04 */ u8 mId;
        /* 05 */ u8 mUnk_05;
        /* 06 */ s16 mRoll;
        /* 08 */ u8 mState;
        /* 09 */ u8 mUnk_09[3];
        /* 0C */

        enum {
            PENDING       = 0,
            PASS          = 1,
            ROLL_ONES     = 2,
            ROLL_TENS     = 3,
            ROLL_HUNDREDS = 4,
            PASSING       = 5,
            ROLLED        = 6,
            TAKE          = 7
        };
    };

    // The single-player and network versions each contain a copy of these routines.
    template <class Menu> struct LotinRewards {
        static void Collect(u8 count, LotinItem *items);
        static void Load(u8 group, LotinItem *items, u8 *count, s32 *baseExp, s32 *jobExp, u16 *types, u16 *ids);
        static u16 Draw(u8 group, u8 table, LotinItem *items, u16 next, u8 count);
        static s16 FindNext(LotinItem *items, s16 start, u16 count);
        static void AddBonus(ItemType type, u8 id);
        static bool SkipBonus(ItemType type, u8 id);
        static void OpenSave(s32 returnMenu);
    };

    template <class Menu> void LotinRewards<Menu>::Collect(u8 count, LotinItem *items) {
        for (u8 i = 0; i < count; ++i) {
            if (items[i].mState == LotinItem::TAKE) {
                ItemType type = items[i].mType;
                u8 id         = items[i].mId;
                if (type == ITEM_CONSUMPTION || type == ITEM_SUNDRIES || type == ITEM_EVENT) {
                    u16 quantity = Inventory::GetInstance()->GetQuantity(type, id, 1);
                    u16 limit    = Inventory::GetInstance()->mStackLimit;
                    if (limit > quantity && (!Inventory::GetInstance()->IsFull(1) || quantity != 0)) {
                        Inventory::GetInstance()->AddItem(type, id, 1, true, 1);
                    }
                } else if (type == ITEM_CARD) {
                    s32 limit = Inventory::GetInstance()->mStackLimit;
                    if (Inventory::GetInstance()->GetCardQuantity(id) < limit) {
                        Inventory::GetInstance()->AddCard(id, 1, true);
                    }
                } else if (!Inventory::GetInstance()->IsFull(1)) {
                    Inventory::GetInstance()->AddEquipment(type, id, true);
                }
            }
        }
    }

    template <class Menu>
    void LotinRewards<Menu>::Load(u8 group, LotinItem *items, u8 *count, s32 *baseExp, s32 *jobExp, u16 *types, u16 *ids) {
        LuaScript lua;
        char path[64];
        lua.Open();
        lua_settop(lua.mState, 0);
        sprintf(path, "/script/lotin/lotinInfo%02d.lbn", group);
        lua.RunFile(path);
        *baseExp   = lua.GetIntField("%s%s", "LotinInfo", "BaseExp");
        *jobExp    = lua.GetIntField("%s%s", "LotinInfo", "JobExp");
        u8 limit   = lua.GetIntField("%s%s", "LotinInfo", "ItemGetNum");
        u8 equMin  = lua.GetIntField("%s%s", "LotinInfo", "EquMin");
        u8 equMax  = lua.GetIntField("%s%s", "LotinInfo", "EquMax");
        u8 cardMin = lua.GetIntField("%s%s", "LotinInfo", "CardMin");
        u8 cardMax = lua.GetIntField("%s%s", "LotinInfo", "CardMax");
        u8 itemMin = lua.GetIntField("%s%s", "LotinInfo", "ItemMin");
        u8 itemMax = lua.GetIntField("%s%s", "LotinInfo", "ItemMax");
        u8 bonuses = lua.GetIntField("%s%s", "LotinInfo", "Num");
        for (u8 i = 0; i < 3; ++i) {
            if (i < bonuses) {
                types[i] = lua.GetIntField("%s%s%d%s", "LotinInfo", "Item", i + 1, "ItemType");
                ids[i]   = lua.GetIntField("%s%s%d%s", "LotinInfo", "Item", i + 1, "ItemID");
            } else {
                types[i] = 0xFF;
            }
        }
        u8 equipment = RandomRangeInclusive(equMin, equMax);
        u8 cards     = RandomRangeInclusive(cardMin, cardMax);
        u8 other     = RandomRangeInclusive(itemMin, itemMax);
        cards        = limit <= equipment + cards ? limit - equipment : cards;
        other        = limit <= equipment + cards + other ? limit - equipment - cards : other;
        lua.Close();
        u16 next          = Draw(group, 0, items, 0, equipment);
        next              = Draw(group, 2, items, next, cards);
        next              = Draw(group, 1, items, next, other);
        items[next].mType = (ItemType) 0xFF;
        items[next].mId   = 0;
        *count            = next;
    }

    template <class Menu> u16 LotinRewards<Menu>::Draw(u8 group, u8 table, LotinItem *items, u16 next, u8 count) {
        LuaScript lua;
        u16 weights[152];
        char path[64];
        lua.Open();
        lua_settop(lua.mState, 0);
        sprintf(path, "/script/lotin/lotin%02d%02d.lbn", group, table);
        lua.RunFile(path);
        u16 i;
        u16 size = lua.GetIntField("%s%s", "PayTable", "Num");
        for (i = 0; i < size; ++i) {
            weights[i] = lua.GetIntField("%s%d%s", "PayTable", i + 1, "Priority");
        }
        // Draw without replacement. Walk from the nearer end, then emit the chosen entries in table order.
        for (i = 0; i < count; ++i) {
            u32 total = 0;
            for (u16 j = 0; j < size; ++j) {
                total += weights[j];
            }
            s32 roll = RandomRangeInclusive(0, total);
            if (roll < total / 2) {
                for (u16 j = 0; j < size; ++j) {
                    roll -= weights[j];
                    if (roll <= 0 && weights[j] != 0) {
                        weights[j] = 0;
                        break;
                    }
                }
            } else {
                roll = total - roll;
                for (u16 j = size - 1;; --j) {
                    roll -= weights[j];
                    if (roll <= 0 && weights[j] != 0) {
                        weights[j] = 0;
                        break;
                    }
                }
            }
        }
        for (i = 0; i < size; ++i) {
            if (weights[i] == 0) {
                items[next].mType  = (ItemType) lua.GetIntField("%s%d%s", "PayTable", i + 1, "ItemType");
                items[next].mId    = lua.GetIntField("%s%d%s", "PayTable", i + 1, "ItemID");
                items[next].mState = LotinItem::PENDING;
                ++next;
            }
        }
        lua.Close();
        return next;
    }

    template <class Menu> s16 LotinRewards<Menu>::FindNext(LotinItem *items, s16 start, u16 count) {
        for (u16 i = 0; i < count; ++i) {
            s16 index = (start + i) % count;
            if (items[index].mState == LotinItem::PENDING) {
                return index;
            }
        }
        return -1;
    }

    template <class Menu> void LotinRewards<Menu>::AddBonus(ItemType type, u8 id) {
        if (type == ITEM_CONSUMPTION || type == ITEM_SUNDRIES || type == ITEM_EVENT) {
            s32 quantity = Inventory::GetInstance()->GetQuantity(type, id, 1);
            if (quantity < Inventory::GetInstance()->GetMaxQuantity(type, id, 1)) {
                Inventory::GetInstance()->AddItem(type, id, 1, true, 1);
            }
        } else if (type == ITEM_CARD) {
            s32 limit = Inventory::GetInstance()->mStackLimit;
            if (Inventory::GetInstance()->GetCardQuantity(id) < limit) {
                Inventory::GetInstance()->AddCard(id, 1, true);
            }
        } else if (!Inventory::GetInstance()->IsFull(1)) {
            Inventory::GetInstance()->AddEquipment(type, id, true);
        }
    }

    template <class Menu> bool LotinRewards<Menu>::SkipBonus(ItemType type, u8 id) {
        if (type == ITEM_CONSUMPTION || type == ITEM_SUNDRIES || type == ITEM_EVENT) {
            if (!Inventory::GetInstance()->GetQuantity(type, id, 1) && !Inventory::GetInstance()->IsFull(1)) {
                return false;
            }
        } else if (type == ITEM_CARD) {
            if (!Inventory::GetInstance()->GetCardQuantity(id) && !Inventory::GetInstance()->IsFull(1)) {
                return false;
            }
        } else if (!Inventory::GetInstance()->IsFull(1)) {
            return false;
        }
        return true;
    }

    template <class Menu> void LotinRewards<Menu>::OpenSave(s32 returnMenu) {
        u8 slot        = gGameData->mSaveSlot;
        SaveData *save = new(0, NULL, 0) SaveData;
        memset(save, 0, sizeof(SaveData));
        gGameData->mSaveData = save;
        s32 request          = slot == 0 ? 3 : 5;
        SaveManager::GetInstance()->Start(request);
        while (SaveManager::GetInstance()->mOperation != SaveManager::IDLE) {
            SaveManager::GetInstance()->Update();
        }
        SaveManager::Result result = SaveManager::GetInstance()->mResult;
        if (result == SaveManager::SUCCESS || result == SaveManager::INVALID) {
            MenuManager::GetInstance()->SetMode(28);
        } else if (result == SaveManager::EMPTY) {
            MenuManager::GetInstance()->SetMode(29);
        } else {
            MenuManager::GetInstance()->mReturnMenuId              = returnMenu;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 28;
            MenuManager::GetInstance()->mTransition                = 8;
            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
            // Original bug: this uses the array deallocator for a save image that is not an array.
            if (save) {
                delete[] save;
            }
            return;
        }
        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 25;
        MenuManager::GetInstance()->mTransition                = 8;
        MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
        MenuManager::GetInstance()->mItemId                    = slot;
        MenuManager::GetInstance()->mReturnMenuId              = returnMenu;
        if (save) {
            delete[] save;
        }
    }
} // namespace MultiMenu
