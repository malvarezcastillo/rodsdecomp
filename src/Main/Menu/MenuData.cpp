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
    mStartTick      = OS_GetTick();
    mCharacterSlot  = 0;
    mMainPage       = 0;
    mGuildPage      = 0;
    mTransition     = 5;
    mSkillId        = 255;
    mActiveSkill    = -1;
    mShowLinkLevel  = false;
    mFromLobby      = false;
    mStatsChanged   = false;
    mShowSkill      = 0;
    mShowItem       = 0;
    mTownIcons      = 0;
    mFadeSubScreen  = false;
    mDetailCategory = 0;
    mItemId         = 0;
    mCardIndex      = 0;
    mShortcutPage   = 0;
    mShortcutSlot   = 0;
    mEquipSlot      = 0;
    mUnk_EBA        = false;
    mEquipped       = false;
    for (u8 i = 0; i < 3; ++i) {
        mPartyEnabled[i]   = 1;
        mPartyStatsUp[i]   = 0;
        mPartyStatsDown[i] = 0;
        mPartyEquipped[i]  = 0;
    }
    mNewItem            = false;
    mNewEquipment       = false;
    mNewCard            = false;
    mQuestView          = 0;
    mCanSelectCharacter = false;
    mShowLinkLevel      = false;
    mFieldTextId        = 0;
    mEditMessage        = 0;
    mWarpState          = 0;
    mReturnMenuId       = 255;
    mKeepSubMenu        = false;
    mShopTown           = -1;
    mHasEventPosition   = 0;
    mContinued          = 0;
    mHasDetails         = 0;
    mRestoreEquipment   = false;
    mSlotOverride       = 0;
    mCardMode           = 0;
    this->InitVram(GX_VRAM_BG_64_E, GX_VRAM_OBJ_16_G, GX_VRAM_SUB_BG_32_H, GX_VRAM_SUB_OBJ_16_I);
    mMainBgPalette.Init(0);
    mMainObjPalette.Init(1);
    mSubBgPalette.Init(0);
    mSubObjPalette.Init(1);
}

void MenuManager::LoadMessages() {
    if (!mJobBuffer.mData) {
        mJobBuffer.LoadFile(GetGameData()->GetLocalizedPath("msg_job.msg", 0));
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

void MenuManager::UpdateTransition() {
    if (!FadeManager::GetInstance()->mFading) {
        MenuManager *sub, *main;
        FadeManager *fade;
        switch (mTransition) {
            case 5:
                GetInstance()->SetSubMenuState(5);
                GetInstance()->SetMainMenuState(5);
                break;
            case 6:
                sub  = GetInstance();
                main = GetInstance();
                fade = FadeManager::GetInstance();
                fade->FadeIn(main->IsMainMenuState(6), sub->IsSubMenuState(6), 2);
                mTransition = 5;
                break;
            case 7:
                sub  = GetInstance();
                main = GetInstance();
                fade = FadeManager::GetInstance();
                fade->FadeOut(main->IsMainMenuState(7), sub->IsSubMenuState(7), 0, 2);
                mTransition = 6;
                break;
            case 8:
                sub  = GetInstance();
                main = GetInstance();
                fade = FadeManager::GetInstance();
                fade->FadeOut(main->IsMainMenuState(7), sub->IsSubMenuState(7), 0, 2);
                mTransition = 0;
                break;
            case 9:
                sub  = GetInstance();
                main = GetInstance();
                fade = FadeManager::GetInstance();
                fade->FadeOut(main->IsMainMenuState(7), sub->IsSubMenuState(7), 1, 2);
                mTransition = 0;
                break;
            case 0:
                GetInstance()->Update(FX32_ONE);
                GetInstance()->InitMenus();
                mTransition = 6;
                break;
        }
    }
}

void MenuManager::ReadBaseStats() {
    gCharacterManager->GetCharacter(GetInstance()->GetCharacterSlot())->mStats.GetBase(&mStats);
}

void MenuManager::ReadBonuses() {
    gCharacterManager->GetCharacter(GetInstance()->GetCharacterSlot())->mStats.GetBonuses(&mBonuses);
}

void MenuManager::CalculateStats(bool useParty) {
    cCharacter *character = gCharacterManager->GetCharacter(GetInstance()->GetCharacterSlot());
    character->mStats.GetBase(&mStats);
    u8 slot           = character->GetId();
    cChrParam *params = cChrParam::GetInstance();
    params->CalcBonuses(&mBonuses, slot, NULL, useParty, false, true);
    slot   = character->GetId();
    params = cChrParam::GetInstance();
    params->CalcRates(&mRates, slot, 0, useParty);
    bool special = character->UsesBow();
    slot         = character->GetId();
    params       = cChrParam::GetInstance();
    params->CalcCharacterStats(&mStats, &mBonuses, &mRates, slot, special, 0);
}

void MenuManager::CalculateMemberStats(s32 slot, s32 unit, bool inParty) {
    ItemType left, right;
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    if ((u32) unit <= 18 && (GetGameData()->GetUnit(unit)->mFlags & 1)) {
        Inventory::GetInstance()->GetEquippedItem(unit, SLOT_LEFT_HAND, &left, NULL);
        Inventory::GetInstance()->GetEquippedItem(unit, SLOT_RIGHT_HAND, &right, NULL);
    } else {
        left  = ITEM_TYPE_COUNT;
        right = ITEM_TYPE_COUNT;
    }
    character->mStats.GetBase(&mStats);
    cChrParam *params = cChrParam::GetInstance();
    params->CalcBonuses(&mBonuses, slot, NULL, inParty, false, true);
    params = cChrParam::GetInstance();
    params->CalcRates(&mRates, slot, 0, inParty);
    bool special = character->UsesBow();
    s32 job      = character->mJob;
    params       = cChrParam::GetInstance();
    params->CalcStats(&mStats, &mBonuses, &mRates, job, left, right, special, false);
}

void MenuManager::ApplyStats() {
    gCharacterManager->GetCharacter(GetInstance()->GetCharacterSlot())->mStats.SetBase(&mStats);
}

void MenuManager::RecalculateStats(bool useParty) {
    StatModifiers bonuses, rates;
    cCharacter *character = gCharacterManager->GetCharacter(GetInstance()->GetCharacterSlot());
    CharacterStats &stats = character->mStats;
    u8 slot               = character->GetId();
    cChrParam *params     = cChrParam::GetInstance();
    params->CalcBonuses(&bonuses, slot, NULL, useParty, false, true);
    slot   = character->GetId();
    params = cChrParam::GetInstance();
    params->CalcRates(&rates, slot, 0, useParty);
    bool special = character->UsesBow();
    slot         = character->GetId();
    params       = cChrParam::GetInstance();
    params->CalcCharacterStats(&mStats, &bonuses, &rates, slot, special, 0);
    stats.SetBase(&mStats);
    stats.SetBonuses(&bonuses);
    stats.SetRates(&rates);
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
    cCharacter *character = gCharacterManager->GetCharacter(GetInstance()->GetCharacterSlot());
    u8 slot               = character->GetId();
    cChrParam *params     = cChrParam::GetInstance();
    params->CalcBonuses(&bonuses, slot, NULL, false, true, true);
    MI_CpuFill16(&rates, 100, sizeof(rates));
    CharacterAppearance appearance = character->GetAppearance();
    params                         = cChrParam::GetInstance();
    params->AddEquipmentRates(&rates, appearance.mUnitId, 0);
    bool special = character->UsesBow();
    slot         = character->GetId();
    params       = cChrParam::GetInstance();
    params->CalcCharacterStats(&mStats, &bonuses, &rates, slot, special, 0);
    mBonuses = bonuses;
}

void MenuManager::SetStats(const UnitStats *stats, const StatModifiers *modifiers) {
    mStats   = *stats;
    mBonuses = *modifiers;
}

s32 MenuManager::GetStatColor(s32 change) {
    if (mCharacterSlot < 3 && !mPartyEnabled[mCharacterSlot] && mDetailCategory == 1) {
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
    GetInstance()->GetMainMenu()->ResetButtons();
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

void MenuManager::ResetTime() {
    mUnk_EFA = 0;
    if (Multiplayer::IsActive()) {
        mLocalId  = Multiplayer::GetLocalPlayerId();
        mTimeLeft = 300;
    }
}

void MenuManager::UpdateTime() {
    if (!Multiplayer::IsActive()) {
        return;
    }
    if (mLocalId == 0) {
        if (GetInstance()->mTimeLimit == 301) {
            GetInstance()->mTimeLimit = 300;
            mStartTick                = OS_GetTick();
        }
        OSTick now     = OS_GetTick();
        OSTick elapsed = now < mStartTick ? now + mStartTick : now - mStartTick;
        Network::GetInstance()->SendMenuTimeLeft(0, 300 - OS_TicksToSeconds(elapsed));
    } else if (GetInstance()->mTimeLimit == 301) {
        u32 packet = Network::GetInstance()->FindPacket(0, Network::PACKET_MENU_TIME_LEFT, NULL);
        if (packet) {
            u16 seconds               = Network::GetInstance()->ReadMenuTimeLeft(packet);
            GetInstance()->mTimeLimit = seconds;
            mStartTick                = OS_GetTick();
        }
    }
    if (GetInstance()->mTimeLimit < 301) {
        OSTick now     = OS_GetTick();
        OSTick elapsed = now < mStartTick ? now + mStartTick : now - mStartTick;
        OSTick seconds = OS_TicksToSeconds(elapsed);
        if (seconds < GetInstance()->mTimeLimit) {
            mTimeLeft = GetInstance()->mTimeLimit - seconds;
        } else if (mTimeLeft) {
            mTimeLeft = 0;
        }
    }
}

void MenuManager::DrawTime(cMessage *message, void *text, u16 stride) {
    char buffer[16];
    message->SetMessage(177);
    GetInstance()->GetMainMenu()->DrawMessage(text, stride, 0, message, false, 197, 3, 0, 0);
    sprintf(buffer, "%d:%02d", mTimeLeft / 60, mTimeLeft % 60);
    GetInstance()->GetMainMenu()->DrawString(text, stride, 0, buffer, 224, 3, 0, 0);
}

void MenuManager::ReturnToLobby() {
    GetInstance()->GetSubMenu()->mNextMenuId  = 7;
    GetInstance()->GetSubMenu()->mState       = 7;
    GetInstance()->GetMainMenu()->mNextMenuId = 46;
    GetInstance()->GetMainMenu()->mState      = 7;
    mTransition                               = 8;
    mFromLobby                                = false;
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
            abilities.AddSkill(ability[i].mSkillId, ability[i].mLevel, order, unit->mPerson, job, ability[i].mUses);
        }
    }
    Inventory *inventory = (Inventory *) save->mInventory;
    inventory->UpdateBonuses(0, NULL);
    cChrParam::GetInstance()->SetJobBonuses(&bonuses, job, base.mJobLevel);
    cChrParam::GetInstance()->AddSkillBonuses(job, &bonuses, &abilities);
    this->AddSavedEquipmentBonuses(save, &bonuses);
    this->AddSavedEquipmentRates(save, &rates);
    inventory->GetEquippedItem(0, SLOT_LEFT_HAND, &left, NULL);
    inventory->GetEquippedItem(0, SLOT_RIGHT_HAND, &right, NULL);
    cChrParam *params = cChrParam::GetInstance();
    params->CalcStats(&base, &bonuses, &rates, job, left, right, IsBow(right), false);
    cChrParam::GetInstance()->CalcRateBonuses(&base, &bonuses, &rates, &extra);
    bonuses.mMaxHp += extra.mMaxHp;
    bonuses.mMaxSp += extra.mMaxSp;
    bonuses.mStr += extra.mStr;
    bonuses.mAgi += extra.mAgi;
    bonuses.mVit += extra.mVit;
    bonuses.mInt += extra.mInt;
    bonuses.mDex += extra.mDex;
    bonuses.mLuk += extra.mLuk;
    bonuses.mAttack += extra.mAttack;
    bonuses.mDefense += extra.mDefense;
    bonuses.mMagicAttack += extra.mMagicAttack;
    bonuses.mMaxMagicAttack += extra.mMaxMagicAttack;
    bonuses.mMagicDefense += extra.mMagicDefense;
    bonuses.mHit += extra.mHit;
    bonuses.mFlee += extra.mFlee;
    bonuses.mPerfectDodge += extra.mPerfectDodge;
    bonuses.mCritical += extra.mCritical;
    bonuses.mAttackSpeed += extra.mAttackSpeed;
    *stats     = base;
    *modifiers = bonuses;
}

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
            rightRate = cSkillDatabase::GetInstance()->GetSkill(97)->GetLevel(abilities[i].mLevel - 1)->mValue;
        }
        if (abilities[i].mSkillId == 98) {
            leftRate = cSkillDatabase::GetInstance()->GetSkill(98)->GetLevel(abilities[i].mLevel - 1)->mValue;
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
        u8 refine = inventory->GetEquippedRefine(0, slot);
        if (type >= ITEM_KNIFE && type <= ITEM_ARROW) {
            cWeaponItem *weapon = static_cast<cWeaponItem *>(cItemDatabase::GetInstance()->GetItem(type, id));
            s32 attack          = weapon->GetAttack();
            s32 level           = weapon->GetGrade();
            if (dual) {
                if (slot == SLOT_RIGHT_HAND) {
                    attack = attack * rightRate / 100;
                } else if (slot == SLOT_LEFT_HAND) {
                    attack = attack * leftRate / 100;
                }
            }
            modifiers->mAttack += attack;
            if (level != 0) {
                modifiers->mAttack += refineBonus.mAttack[level - 1][refine];
            }
        } else if (type >= ITEM_SHIELD && type <= ITEM_ACCESSORY) {
            cProtectorItem *item = static_cast<cProtectorItem *>(cItemDatabase::GetInstance()->GetItem(type, id));
            modifiers->mDefense += item->mDefense;
            modifiers->mDefense += refine;
            modifiers->mMagicDefense += item->mMagicDefense;
        }
        if (type >= ITEM_KNIFE && type <= ITEM_ACCESSORY) {
            modifiers->mStr += cItemDatabase::GetInstance()->GetItem(type, id)->GetStr();
            modifiers->mInt += cItemDatabase::GetInstance()->GetItem(type, id)->GetInt();
            modifiers->mVit += cItemDatabase::GetInstance()->GetItem(type, id)->GetVit();
            modifiers->mAgi += cItemDatabase::GetInstance()->GetItem(type, id)->GetAgi();
            modifiers->mDex += cItemDatabase::GetInstance()->GetItem(type, id)->GetDex();
            modifiers->mLuk += cItemDatabase::GetInstance()->GetItem(type, id)->GetLuk();
        }
    }
    modifiers->mStr += inventory->GetEquipmentBonus(0, 70, false);
    modifiers->mInt += inventory->GetEquipmentBonus(0, 73, false);
    modifiers->mVit += inventory->GetEquipmentBonus(0, 72, false);
    modifiers->mAgi += inventory->GetEquipmentBonus(0, 71, false);
    modifiers->mDex += inventory->GetEquipmentBonus(0, 74, false);
    modifiers->mLuk += inventory->GetEquipmentBonus(0, 75, false);
    modifiers->mMaxHp += inventory->GetEquipmentBonus(0, 76, false);
    modifiers->mMaxSp += inventory->GetEquipmentBonus(0, 78, false);
    modifiers->mAttack += inventory->GetEquipmentBonus(0, 80, false);
    modifiers->mMagicAttack += inventory->GetEquipmentBonus(0, 81, false);
    modifiers->mDefense += inventory->GetEquipmentBonus(0, 83, false);
    modifiers->mMagicDefense += inventory->GetEquipmentBonus(0, 85, false);
    modifiers->mHit += inventory->GetEquipmentBonus(0, 86, false);
    modifiers->mCritical += inventory->GetEquipmentBonus(0, 87, false);
    modifiers->mFlee += inventory->GetEquipmentBonus(0, 89, false);
    modifiers->mPerfectDodge += inventory->GetEquipmentBonus(0, 91, false);
    modifiers->mAttackSpeed += inventory->GetEquipmentBonus(0, 92, false);
    if (inventory->GetEquipmentBonus(0, 127, false) > 0) {
        modifiers->mMaxHp += jobLevel * 3;
        modifiers->mMaxSp += jobLevel * 2;
    }
}

void MenuManager::AddSavedEquipmentRates(const SaveData *save, StatModifiers *modifiers) {
    Inventory *inventory = (Inventory *) save->mInventory;
    modifiers->mMaxHp += inventory->GetEquipmentBonus(0, 77, false);
    modifiers->mMaxSp += inventory->GetEquipmentBonus(0, 79, false);
    modifiers->mMagicAttack += inventory->GetEquipmentBonus(0, 82, false);
    modifiers->mDefense += inventory->GetEquipmentBonus(0, 84, false);
    modifiers->mCritical += inventory->GetEquipmentBonus(0, 88, false);
    modifiers->mFlee += inventory->GetEquipmentBonus(0, 90, false);
    modifiers->mAttackSpeed += inventory->GetEquipmentBonus(0, 93, false);
    if (inventory->GetEquippedData(0, SLOT_RIGHT_HAND)->mType == ITEM_KATAR) {
        modifiers->mCritical *= 2;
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
        cCharacter *character = gCharacterManager->GetCharacter(i);
        if (character) {
            bool special                   = character->UsesBow();
            s32 job                        = character->mJob;
            Inventory *inventory           = Inventory::GetInstance();
            bool canEquip                  = inventory->CanEquipType(SLOT_ARROW, job, (ItemType) type, id, special);
            CharacterAppearance appearance = character->GetAppearance();
            if (appearance.mUnitId == 1 && type == ITEM_HELMET && GetGameData()->mProgress < 1400) {
                canEquip = false;
            }
            mPartyEnabled[i] = canEquip;
        }
    }
}

s8 MenuManager::GetTownIndex(s32 mapType) {
    switch (mapType) {
        case GameData::MAP_GEFFEN:
        case GameData::MAP_GEFFEN_HOTEL:
        case GameData::MAP_GEFFEN_ITEM_SHOP:
        case GameData::MAP_GEFFEN_WEAPON_SHOP:
        case 71:
        case GameData::MAP_GEFFEN_BAR:
        case 88:
        case GameData::MAP_GEFFEN_MENU:
            return 0;
        case GameData::MAP_MOROCC:
        case GameData::MAP_MOROCC_HOTEL:
        case GameData::MAP_MOROCC_WEAPON_SHOP:
        case GameData::MAP_MOROCC_SMITHY:
        case GameData::MAP_MOROCC_BAR:
        case GameData::MAP_MOROCC_ITEM_SHOP:
        case GameData::MAP_MOROCC_MENU:
            return 1;
        case GameData::MAP_PRONTERA:
        case GameData::MAP_PRONTERA_HOTEL:
        case GameData::MAP_PRONTERA_ITEM_SHOP:
        case GameData::MAP_PRONTERA_WEAPON_SHOP:
        case GameData::MAP_PRONTERA_SMITHY:
        case GameData::MAP_PRONTERA_BAR:
        case GameData::MAP_SWORDSMAN_GUILD:
        case GameData::MAP_MAGICIAN_GUILD:
        case GameData::MAP_ARCHER_GUILD:
        case GameData::MAP_ACOLYTE_GUILD:
        case GameData::MAP_THIEF_GUILD:
        case GameData::MAP_MERCHANT_GUILD:
        case 64:
        case GameData::MAP_TAEKWON_GUILD:
        case GameData::MAP_PRONTERA_MENU:
            return 2;
        case GameData::MAP_JUNO:
        case GameData::MAP_JUNO_ITEM_SHOP:
        case GameData::MAP_JUNO_WEAPON_SHOP:
        case GameData::MAP_JUNO_SMITHY:
        case GameData::MAP_JUNO_HOTEL:
        case GameData::MAP_JUNO_BAR:
        case GameData::MAP_JUNO_MENU:
            return 3;
        case GameData::MAP_LIGHTHALZEN:
        case GameData::MAP_LIGHTHALZEN_HOTEL:
        case GameData::MAP_LIGHTHALZEN_ITEM_SHOP:
        case GameData::MAP_LIGHTHALZEN_WEAPON_SHOP:
        case GameData::MAP_LIGHTHALZEN_BAR:
        case 89:
        case GameData::MAP_LIGHTHALZEN_MENU:
            return 4;
    }
    return -1;
}
