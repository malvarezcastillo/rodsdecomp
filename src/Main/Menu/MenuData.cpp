#include "Character/JobData.hpp"
#include "Character/cCharacter.hpp"
#include "Character/cChrParam.hpp"
#include "Graphics/FadeManager.hpp"
#include "Item/Inventory.hpp"
#include "Item/cItemDatabase.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Network/Network.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "System/GameData.hpp"
#include "System/SaveData.hpp"

#include <stdio.h>
#include <string.h>

#pragma thumb on

struct Refinements {
    s8 mAttack[4][4];
};
static const Refinements sRefinements = {{{0, 10, 25, 50}, {0, 15, 30, 62}, {0, 20, 38, 80}, {0, 25, 43, 99}}};

MenuData::MenuData() :
    mMainBgPalette(true),
    mMainObjPalette(true),
    mSubBgPalette(false),
    mSubObjPalette(false),
    mJobMessage(24 * GetGameData()->GetTextCapacityMultiplier()),
    mMenuMessage(90 * GetGameData()->GetTextCapacityMultiplier()) {
    mStartTick     = OS_GetTick();
    mCharacterSlot = 0;
    mMainPage      = 0;
    mGuildPage     = 0;
    mUnk_E9C       = 5;
    mSkillId       = 255;
    mUnk_EA8       = -1;
    mShowLinkLevel = false;
    mUnk_EB9       = false;
    mStatsChanged  = false;
    mShowSkill     = 0;
    mUnk_1015      = 0;
    mTownIcons     = 0;
    mUnk_1017      = false;
    mUnk_EA0       = 0;
    mItemId        = 0;
    mCardIndex     = 0;
    mShortcutPage  = 0;
    mShortcutSlot  = 0;
    mEquipSlot     = 0;
    mUnk_EBA       = false;
    mEquipped      = false;
    for (u8 i = 0; i < 3; ++i) {
        mPartyEnabled[i] = 1;
        mUnk_EC0[i]      = 0;
        mUnk_EC3[i]      = 0;
        mUnk_EC6[i]      = 0;
    }
    mUnk_EC9       = false;
    mUnk_ECA       = false;
    mUnk_ECB       = false;
    mQuestView     = 0;
    mUnk_EBB       = false;
    mShowLinkLevel = false;
    mFieldTextId   = 0;
    mEditMessage   = 0;
    mUnk_1018      = 0;
    mReturnMenuId  = 255;
    mUnk_ED8       = false;
    mShopTown      = -1;
    mUnk_EDA[0]    = 0;
    mUnk_EDA[1]    = 0;
    mUnk_EDA[2]    = 0;
    mUnk_EEA       = false;
    mUnk_EDD       = 0;
    mUnk_EEC       = 0;
    this->InitVram(GX_VRAM_BG_64_E, GX_VRAM_OBJ_16_G, GX_VRAM_SUB_BG_32_H, GX_VRAM_SUB_OBJ_16_I);
    mMainBgPalette.Init(0);
    mMainObjPalette.Init(1);
    mSubBgPalette.Init(0);
    mSubObjPalette.Init(1);
}

void MenuManager::LoadMessages() {
    if (!mJobBuffer.mData) {
        mJobBuffer.func_02040528(GetGameData()->GetLocalizedPath("msg_job.msg", 0));
        mJobMessage.SetData(mJobBuffer.mData);
        mJobMessage.SetMessage(0);
        mJobMessage.mLineSpacing = 4;
    }
    if (!mMenuBuffer.mData) {
        mMenuBuffer.Read(GetGameData()->GetLocalizedPath("msg_menu.msg", 0));
        mMenuMessage.SetData(mMenuBuffer.mData);
        mMenuMessage.SetMessage(0);
        mMenuMessage.mLineSpacing = 4;
    }
}

void MenuManager::FreeMessages() {
    mJobBuffer.Free();
    mMenuBuffer.Free();
}

void MenuData::InitVram(u32 bg, u32 obj, u32 subBg, u32 subObj) {
    mMainBg.Init(bg, 0, true);
    mMainObj.Init(obj, 16);
    mSubBg.Init(subBg, 0);
    mSubObj.Init(subObj, 16);
}

void MenuManager::SetMainPage(u8 value) {
    mMainPage = value;
}
u8 MenuManager::GetMainPage() {
    return mMainPage;
}
void MenuManager::SetGuildPage(u8 value) {
    mGuildPage = value;
}
u8 MenuManager::GetGuildPage() {
    return mGuildPage;
}
void MenuManager::SetCharacterSlot(u8 value) {
    mCharacterSlot = value;
}
u8 MenuManager::GetCharacterSlot() {
    return mCharacterSlot;
}

void MenuManager::SetJobMessage(s32 id) {
    mJobMessage.SetMessage(id);
}

void MenuManager::SetMenuMessage(s32 id) {
    mMenuMessage.SetMessage(id);
}

void MenuManager::func_02061d60() {
    if (!FadeManager::GetInstance()->mFading) {
        MenuManager *sub, *main;
        FadeManager *fade;
        switch (mUnk_E9C) {
            case 5:
                GetInstance()->SetSubMenuState(5);
                GetInstance()->SetMainMenuState(5);
                break;
            case 6:
                sub  = GetInstance();
                main = GetInstance();
                fade = FadeManager::GetInstance();
                fade->FadeIn(main->IsMainMenuState(6), sub->IsSubMenuState(6), 2);
                mUnk_E9C = 5;
                break;
            case 7:
                sub  = GetInstance();
                main = GetInstance();
                fade = FadeManager::GetInstance();
                fade->FadeOut(main->IsMainMenuState(7), sub->IsSubMenuState(7), 0, 2);
                mUnk_E9C = 6;
                break;
            case 8:
                sub  = GetInstance();
                main = GetInstance();
                fade = FadeManager::GetInstance();
                fade->FadeOut(main->IsMainMenuState(7), sub->IsSubMenuState(7), 0, 2);
                mUnk_E9C = 0;
                break;
            case 9:
                sub  = GetInstance();
                main = GetInstance();
                fade = FadeManager::GetInstance();
                fade->FadeOut(main->IsMainMenuState(7), sub->IsSubMenuState(7), 1, 2);
                mUnk_E9C = 0;
                break;
            case 0:
                GetInstance()->Update(FX32_ONE);
                GetInstance()->func_02060a70();
                mUnk_E9C = 6;
                break;
        }
    }
}

void MenuManager::ReadBaseStats() {
    data_020ddb08->GetCharacter(GetInstance()->GetCharacterSlot())->mStats.GetBase(&mStats);
}

void MenuManager::ReadBonuses() {
    data_020ddb08->GetCharacter(GetInstance()->GetCharacterSlot())->mStats.GetBonuses(&mBonuses);
}

void MenuManager::func_02061f24(bool useParty) {
    cCharacter *character = data_020ddb08->GetCharacter(GetInstance()->GetCharacterSlot());
    character->mStats.GetBase(&mStats);
    u8 slot           = character->GetId();
    cChrParam *params = cChrParam::GetInstance();
    params->func_0205cdb8(&mBonuses, slot, NULL, useParty, false, true);
    slot   = character->GetId();
    params = cChrParam::GetInstance();
    params->func_0205da28(&mRates, slot, 0, useParty);
    bool special = character->IsType4();
    slot         = character->GetId();
    params       = cChrParam::GetInstance();
    params->func_0205cbd4(&mStats, &mBonuses, &mRates, slot, special, 0);
}

void MenuManager::func_02061fd0(s32 slot, s32 unit, bool inParty) {
    ItemType left, right;
    cCharacter *character = data_020ddb08->GetCharacter(slot);
    if ((u32) unit <= 18 && (GetGameData()->GetUnit(unit)->mFlags & 1)) {
        Inventory::GetInstance()->GetEquippedItem(unit, SLOT_LEFT_HAND, &left, NULL);
        Inventory::GetInstance()->GetEquippedItem(unit, SLOT_RIGHT_HAND, &right, NULL);
    } else {
        left  = ITEM_TYPE_COUNT;
        right = ITEM_TYPE_COUNT;
    }
    character->mStats.GetBase(&mStats);
    cChrParam *params = cChrParam::GetInstance();
    params->func_0205cdb8(&mBonuses, slot, NULL, inParty, false, true);
    params = cChrParam::GetInstance();
    params->func_0205da28(&mRates, slot, 0, inParty);
    bool special = character->IsType4();
    s32 job      = character->mJob;
    params       = cChrParam::GetInstance();
    params->func_0205ccdc(&mStats, &mBonuses, &mRates, job, left, right, special, false);
}

void MenuManager::ApplyStats() {
    data_020ddb08->GetCharacter(GetInstance()->GetCharacterSlot())->mStats.SetBase(&mStats);
}

// Not matching yet: for the last copies, the original keeps the offsets 0x1e and 0x20 in registers, the compiler 0x1c and
// 0x1e.
void MenuManager::RecalculateStats(bool useParty) {
    StatModifiers bonuses, rates;
    cCharacter *character = data_020ddb08->GetCharacter(GetInstance()->GetCharacterSlot());
    u8 slot               = character->GetId();
    cChrParam *params     = cChrParam::GetInstance();
    params->func_0205cdb8(&bonuses, slot, NULL, useParty, false, true);
    slot   = character->GetId();
    params = cChrParam::GetInstance();
    params->func_0205da28(&rates, slot, 0, useParty);
    bool special = character->IsType4();
    slot         = character->GetId();
    params       = cChrParam::GetInstance();
    params->func_0205cbd4(&mStats, &bonuses, &rates, slot, special, 0);
    character->mStats.SetBase(&mStats);
    character->mStats.SetBonuses(&bonuses);
    character->mStats.SetRates(&rates);
    this->mBonuses = bonuses;
    this->mRates   = rates;
}

void MenuManager::SetBaseStats(const UnitStats *stats) {
    mStats = *stats;
}

void MenuManager::SetBonuses(const StatModifiers *bonuses) {
    mBonuses = *bonuses;
}

void MenuManager::SetRates(const StatModifiers *rates) {
    mRates = *rates;
}

void MenuManager::PreviewStats(u16 str, u16 agi, u16 vit, u16 intelligence, u16 dex, u16 luk) {
    StatModifiers bonuses, rates;
    mStats.mStr           = str;
    mStats.mAgi           = agi;
    mStats.mVit           = vit;
    mStats.mInt           = intelligence;
    mStats.mDex           = dex;
    mStats.mLuk           = luk;
    cCharacter *character = data_020ddb08->GetCharacter(GetInstance()->GetCharacterSlot());
    u8 slot               = character->GetId();
    cChrParam *params     = cChrParam::GetInstance();
    params->func_0205cdb8(&bonuses, slot, NULL, false, true, true);
    MI_CpuFill16(&rates, 100, sizeof(rates));
    CharacterAppearance appearance = character->GetAppearance();
    params                         = cChrParam::GetInstance();
    params->func_0205d954(&rates, appearance.mUnk_00, 0);
    bool special = character->IsType4();
    slot         = character->GetId();
    params       = cChrParam::GetInstance();
    params->func_0205cbd4(&mStats, &bonuses, &rates, slot, special, 0);
    mBonuses = bonuses;
}

void MenuManager::func_020626d0(const UnitStats *stats, const StatModifiers *modifiers) {
    mStats   = *stats;
    mBonuses = *modifiers;
}

s32 MenuManager::GetStatColor(s32 change) {
    if (mCharacterSlot < 3 && !mPartyEnabled[mCharacterSlot] && mUnk_EA0 == 1) {
        return 2;
    }
    if (change > 0) {
        return 3;
    }
    if (change < 0) {
        return 12;
    }
    return 0;
}

s32 MenuManager::GetQuantityColor(s32 quantity, s32 limit) {
    return quantity < limit ? 0 : 12;
}

void MenuManager::ClearButtons() {
    for (s32 i = 0; i < 40; ++i) {
        mButtons[i].mEnabled = 0;
        mButtons[i].mPressed = 0;
        mButtons[i].mOffset  = 0;
        mButtons[i].mTarget  = 0;
    }
    GetInstance()->GetMainMenu()->vfunc_58();
}

void MenuManager::SetButtonState(u8 index, u8 enabled, u8 pressed) {
    mButtons[index].mEnabled = enabled;
    mButtons[index].mPressed = pressed;
}

u8 MenuManager::IsButtonEnabled(u8 index) {
    return mButtons[index].mEnabled;
}

s32 MenuManager::GetButtonState(u8 index) {
    return mButtons[index].mPressed;
}

void MenuManager::SlideButtons(s32 step) {
    for (s32 i = 0; i < 40; ++i) {
        if (this->IsButtonReady(i)) {
            continue;
        }
        s8 sign = mButtons[i].mTarget - mButtons[i].mOffset < 0 ? -1 : 1;
        mButtons[i].mOffset += step * sign;
        if (sign * mButtons[i].mOffset >= sign * mButtons[i].mTarget) {
            mButtons[i].mOffset = mButtons[i].mTarget;
        }
    }
}

void MenuManager::func_02062994() {
    mUnk_EFA = 0;
    if (Multiplayer::IsActive()) {
        mLocalId = Multiplayer::GetLocalPlayerId();
        mUnk_EF8 = 300;
    }
}

void MenuManager::func_020629ec() {
    if (!Multiplayer::IsActive()) {
        return;
    }
    if (mLocalId == 0) {
        if (GetInstance()->mUnk_EF6 == 301) {
            GetInstance()->mUnk_EF6 = 300;
            mStartTick              = OS_GetTick();
        }
        OSTick now     = OS_GetTick();
        OSTick elapsed = now < mStartTick ? now + mStartTick : now - mStartTick;
        Network::GetInstance()->func_020a1ac8(0, 300 - OS_TicksToSeconds(elapsed));
    } else if (GetInstance()->mUnk_EF6 == 301) {
        u32 packet = Network::GetInstance()->FindPacket(0, 13, NULL);
        if (packet) {
            u16 seconds             = Network::GetInstance()->func_020a1b08(packet);
            GetInstance()->mUnk_EF6 = seconds;
            mStartTick              = OS_GetTick();
        }
    }
    if (GetInstance()->mUnk_EF6 < 301) {
        OSTick now     = OS_GetTick();
        OSTick elapsed = now < mStartTick ? now + mStartTick : now - mStartTick;
        OSTick seconds = OS_TicksToSeconds(elapsed);
        if (seconds < GetInstance()->mUnk_EF6) {
            mUnk_EF8 = GetInstance()->mUnk_EF6 - seconds;
        } else if (mUnk_EF8) {
            mUnk_EF8 = 0;
        }
    }
}

void MenuManager::DrawTime(cMessage *message, void *text, u16 stride) {
    char buffer[16];
    message->SetMessage(177);
    GetInstance()->GetMainMenu()->DrawMessage(text, stride, 0, message, false, 197, 3, 0, 0);
    sprintf(buffer, "%d:%02d", mUnk_EF8 / 60, mUnk_EF8 % 60);
    GetInstance()->GetMainMenu()->DrawString(text, stride, 0, buffer, 224, 3, 0, 0);
}

void MenuManager::func_02062be8() {
    GetInstance()->GetSubMenu()->mNextMenuId  = 7;
    GetInstance()->GetSubMenu()->mState       = 7;
    GetInstance()->GetMainMenu()->mNextMenuId = 46;
    GetInstance()->GetMainMenu()->mState      = 7;
    mUnk_E9C                                  = 8;
    mUnk_EB9                                  = false;
}

static inline bool IsBow(ItemType type) {
    return type == ITEM_BOW;
}

void MenuManager::CalculateSavedStats(const SaveData *save, UnitStats *stats, StatModifiers *modifiers) {
    if (!stats || !modifiers) {
        return;
    }
    const cUnit *unit      = (const cUnit *) save->mUnits[0];
    s32 job                = unit->mAppearance.mJob % 17;
    UnitStats base         = unit->mStats;
    s32 count              = unit->mAbilityCount;
    const Ability *ability = unit->mAbilities;
    StatModifiers bonuses, rates, extra;
    cChrAbility abilities;
    ItemType left, right;
    memset(&bonuses, 0, sizeof(bonuses));
    MI_CpuFill16(&rates, 100, sizeof(rates));
    memset(&extra, 0, sizeof(extra));
    for (s32 i = 0; i < count; ++i) {
        s32 order = gJobData.GetSkillIndex(job, ability[i].mSkillId);
        if (order != 255) {
            abilities.AddSkill(ability[i].mSkillId, ability[i].mLevel, order, unit->mUnk_208, job, ability[i].mUses);
        }
    }
    Inventory *inventory = (Inventory *) save->mInventory;
    inventory->func_02094860(0, NULL);
    cChrParam::GetInstance()->func_0205cffc(&bonuses, job, base.mJobLevel);
    cChrParam::GetInstance()->func_0205d19c(job, &bonuses, &abilities);
    this->AddSavedEquipmentBonuses(save, &bonuses);
    this->AddSavedEquipmentRates(save, &rates);
    inventory->GetEquippedItem(0, SLOT_LEFT_HAND, &left, NULL);
    inventory->GetEquippedItem(0, SLOT_RIGHT_HAND, &right, NULL);
    cChrParam *params = cChrParam::GetInstance();
    params->func_0205ccdc(&base, &bonuses, &rates, job, left, right, IsBow(right), false);
    cChrParam::GetInstance()->func_0205dae0(&base, &bonuses, &rates, &extra);
    bonuses.mUnk_00 += extra.mUnk_00;
    bonuses.mUnk_02 += extra.mUnk_02;
    bonuses.mUnk_04 += extra.mUnk_04;
    bonuses.mAgi += extra.mAgi;
    bonuses.mVit += extra.mVit;
    bonuses.mInt += extra.mInt;
    bonuses.mDex += extra.mDex;
    bonuses.mLuk += extra.mLuk;
    bonuses.mUnk_10 += extra.mUnk_10;
    bonuses.mUnk_12 += extra.mUnk_12;
    bonuses.mUnk_14 += extra.mUnk_14;
    bonuses.mUnk_16 += extra.mUnk_16;
    bonuses.mUnk_18 += extra.mUnk_18;
    bonuses.mUnk_1A += extra.mUnk_1A;
    bonuses.mUnk_1C += extra.mUnk_1C;
    bonuses.mUnk_1E += extra.mUnk_1E;
    bonuses.mUnk_20 += extra.mUnk_20;
    bonuses.mUnk_22 += extra.mUnk_22;
    *stats     = base;
    *modifiers = bonuses;
}

// Not matching yet: after GetEquippedRefine, the original stores the result before it loads the next item type, the
// compiler after.
void MenuManager::AddSavedEquipmentBonuses(const SaveData *save, StatModifiers *modifiers) {
    Refinements refineBonus = sRefinements;
    const cUnit *unit       = (const cUnit *) save->mUnits[0];
    u8 rightRate            = 50;
    u8 leftRate             = 30;
    u8 jobLevel;
    const Ability *abilities = unit->mAbilities;
    s32 count                = unit->mAbilityCount;
    for (s32 i = 0; i < count; ++i) {
        if (abilities[i].mSkillId == 97) {
            rightRate = cSkillDatabase::GetInstance()->GetSkill(97)->GetLevel(abilities[i].mLevel - 1)->mUnk_06;
        }
        if (abilities[i].mSkillId == 98) {
            leftRate = cSkillDatabase::GetInstance()->GetSkill(98)->GetLevel(abilities[i].mLevel - 1)->mUnk_06;
        }
    }
    jobLevel = unit->mStats.mJobLevel;
    ItemType type;
    s32 id;
    ItemType left, right;
    Inventory *inventory = (Inventory *) save->mInventory;
    bool dual            = false;
    inventory->GetEquippedItem(0, SLOT_LEFT_HAND, &left, NULL);
    inventory->GetEquippedItem(0, SLOT_RIGHT_HAND, &right, NULL);
    if (left >= ITEM_KNIFE && left <= ITEM_BOOK && right >= ITEM_KNIFE && right <= ITEM_BOOK) {
        dual = true;
    }
    for (u32 slot = 0; slot < 8; ++slot) {
        type = ITEM_TYPE_COUNT;
        id   = 0;
        inventory->GetEquippedItem(0, (EquipSlot) slot, &type, &id);
        s32 refine = inventory->GetEquippedRefine(0, slot);
        if (type >= ITEM_KNIFE && type <= ITEM_ARROW) {
            cItemBase *item = cItemDatabase::GetInstance()->GetItem(type, id);
            s32 attack      = item->GetAttack();
            s32 level       = item->vfunc_54();
            if (dual) {
                if (slot == SLOT_RIGHT_HAND) {
                    attack = attack * rightRate / 100;
                } else if (slot == SLOT_LEFT_HAND) {
                    attack = attack * leftRate / 100;
                }
            }
            modifiers->mUnk_10 += attack;
            if (level != 0) {
                modifiers->mUnk_10 += refineBonus.mAttack[level - 1][refine];
            }
        } else if (type >= ITEM_SHIELD && type <= ITEM_ACCESSORY) {
            cProtectorItem *item = static_cast<cProtectorItem *>(cItemDatabase::GetInstance()->GetItem(type, id));
            modifiers->mUnk_12 += item->mDefense;
            modifiers->mUnk_12 += refine;
            modifiers->mUnk_18 += item->mUnk_12;
        }
        if (type >= ITEM_KNIFE && type <= ITEM_ACCESSORY) {
            modifiers->mUnk_04 += cItemDatabase::GetInstance()->GetItem(type, id)->vfunc_30();
            modifiers->mInt += cItemDatabase::GetInstance()->GetItem(type, id)->vfunc_3C();
            modifiers->mVit += cItemDatabase::GetInstance()->GetItem(type, id)->vfunc_38();
            modifiers->mAgi += cItemDatabase::GetInstance()->GetItem(type, id)->vfunc_34();
            modifiers->mDex += cItemDatabase::GetInstance()->GetItem(type, id)->vfunc_40();
            modifiers->mLuk += cItemDatabase::GetInstance()->GetItem(type, id)->vfunc_44();
        }
    }
    modifiers->mUnk_04 += inventory->GetEquipmentBonus(0, 70, false);
    modifiers->mInt += inventory->GetEquipmentBonus(0, 73, false);
    modifiers->mVit += inventory->GetEquipmentBonus(0, 72, false);
    modifiers->mAgi += inventory->GetEquipmentBonus(0, 71, false);
    modifiers->mDex += inventory->GetEquipmentBonus(0, 74, false);
    modifiers->mLuk += inventory->GetEquipmentBonus(0, 75, false);
    modifiers->mUnk_00 += inventory->GetEquipmentBonus(0, 76, false);
    modifiers->mUnk_02 += inventory->GetEquipmentBonus(0, 78, false);
    modifiers->mUnk_10 += inventory->GetEquipmentBonus(0, 80, false);
    modifiers->mUnk_14 += inventory->GetEquipmentBonus(0, 81, false);
    modifiers->mUnk_12 += inventory->GetEquipmentBonus(0, 83, false);
    modifiers->mUnk_18 += inventory->GetEquipmentBonus(0, 85, false);
    modifiers->mUnk_1A += inventory->GetEquipmentBonus(0, 86, false);
    modifiers->mUnk_20 += inventory->GetEquipmentBonus(0, 87, false);
    modifiers->mUnk_1C += inventory->GetEquipmentBonus(0, 89, false);
    modifiers->mUnk_1E += inventory->GetEquipmentBonus(0, 91, false);
    modifiers->mUnk_22 += inventory->GetEquipmentBonus(0, 92, false);
    if (inventory->GetEquipmentBonus(0, 127, false) > 0) {
        modifiers->mUnk_00 += jobLevel * 3;
        modifiers->mUnk_02 += jobLevel * 2;
    }
}

void MenuManager::AddSavedEquipmentRates(const SaveData *save, StatModifiers *modifiers) {
    Inventory *inventory = (Inventory *) save->mInventory;
    modifiers->mUnk_00 += inventory->GetEquipmentBonus(0, 77, false);
    modifiers->mUnk_02 += inventory->GetEquipmentBonus(0, 79, false);
    modifiers->mUnk_14 += inventory->GetEquipmentBonus(0, 82, false);
    modifiers->mUnk_12 += inventory->GetEquipmentBonus(0, 84, false);
    modifiers->mUnk_20 += inventory->GetEquipmentBonus(0, 88, false);
    modifiers->mUnk_1C += inventory->GetEquipmentBonus(0, 90, false);
    modifiers->mUnk_22 += inventory->GetEquipmentBonus(0, 93, false);
    if (inventory->GetEquippedData(0, SLOT_RIGHT_HAND)->mType == ITEM_KATAR) {
        modifiers->mUnk_20 *= 2;
    }
}

void MenuManager::UpdateEquipEligibility(u8 type, u8 id) {
    if (type == ITEM_TYPE_COUNT) {
        for (s32 i = 0; i < 3; ++i) {
            mPartyEnabled[i] = 0;
        }
        return;
    }
    if ((u32) type <= ITEM_CARD) {
        for (s32 i = 0; i < 3; ++i) {
            mPartyEnabled[i] = 1;
        }
        return;
    }
    for (s32 i = 0; i < 3; ++i) {
        mPartyEnabled[i]      = 0;
        cCharacter *character = data_020ddb08->GetCharacter(i);
        if (character) {
            bool special                   = character->IsType4();
            s32 job                        = character->mJob;
            Inventory *inventory           = Inventory::GetInstance();
            bool canEquip                  = inventory->CanEquipType(SLOT_ARROW, job, (ItemType) type, id, special);
            CharacterAppearance appearance = character->GetAppearance();
            if (appearance.mUnk_00 == 1 && type == ITEM_HELMET && GetGameData()->mProgress < 1400) {
                canEquip = false;
            }
            mPartyEnabled[i] = canEquip;
        }
    }
}

s8 MenuManager::GetTownIndex(s32 mapType) {
    switch (mapType) {
        case 0:
        case 36:
        case 37:
        case 38:
        case 71:
        case 82:
        case 88:
        case 90:
            return 0;
        case 1:
        case 39:
        case 40:
        case 41:
        case 42:
        case 83:
        case 91:
            return 1;
        case 2:
        case 43:
        case 44:
        case 45:
        case 46:
        case 47:
        case 54:
        case 55:
        case 56:
        case 57:
        case 58:
        case 59:
        case 64:
        case 72:
        case 92:
            return 2;
        case 3:
        case 48:
        case 49:
        case 50:
        case 84:
        case 85:
        case 93:
            return 3;
        case 4:
        case 51:
        case 52:
        case 53:
        case 86:
        case 89:
        case 94:
            return 4;
    }
    return -1;
}
