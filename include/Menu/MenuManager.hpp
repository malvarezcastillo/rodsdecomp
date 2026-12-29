#pragma once

#include "Character/cUnit.hpp"
#include "Graphics/cNtrVrm.hpp"
#include "Item/cItemBase.hpp"
#include "Menu/MenuOam.hpp"
#include "System/cBuffer.hpp"
#include "Text/cMessage.hpp"

class cFieldMenuMode;
struct SaveData;

class MenuData {
public:
    struct Button {
        /* 00 */ u8 mEnabled;
        /* 01 */ u8 mPressed;
        /* 02 */ s16 mOffset;
        /* 04 */ s16 mTarget;
        /* 06 */
    };

    /* 0000 */ cNtrBgVrmMngrA mMainBg;
    /* 0048 */ cNtrObjChrVrmMngrA mMainObj;
    /* 0074 */ cNtrPltRamMngr mMainBgPalette;
    /* 00A0 */ cNtrPltRamMngr mMainObjPalette;
    /* 00CC */ MenuOam mMainOam;
    /* 06D4 */ cNtrBgVrmMngrB mSubBg;
    /* 0710 */ cNtrObjChrVrmMngrB mSubObj;
    /* 073C */ cNtrPltRamMngr mSubBgPalette;
    /* 0768 */ cNtrPltRamMngr mSubObjPalette;
    /* 0794 */ MenuOam mSubOam;
    /* 0D9C */ cMessage mJobMessage;
    /* 0DC4 */ cBuffer mJobBuffer;
    /* 0DD0 */ cMessage mMenuMessage;
    /* 0DF8 */ cBuffer mMenuBuffer;
    /* 0E04 */ UnitStats mStats;
    /* 0E48 */ StatModifiers mBonuses;
    /* 0E6C */ StatModifiers mRates;
    /* 0E90 */ bool mStatsChanged;
    /* 0E91 */ u8 mMainPage;
    /* 0E92 */ u8 mGuildPage;
    /* 0E93 */ u8 mCharacterSlot;
    /* 0E94 */ u16 mItemId;
    /* 0E96 */ u16 mCardIndex;
    /* 0E98 */ u8 mShortcutPage;
    /* 0E99 */ u8 mShortcutSlot;
    /* 0E9A */ u8 mUnk_E9A[2];
    /* 0E9C */ s32 mUnk_E9C;
    /* 0EA0 */ s32 mUnk_EA0;
    /* 0EA4 */ s16 mSkillId;
    /* 0EA6 */ u8 mUnk_EA6[2];
    /* 0EA8 */ s32 mUnk_EA8;
    /* 0EAC */ s32 mUnk_EAC;
    /* 0EB0 */ s32 mUnk_EB0;
    /* 0EB4 */ s32 mEquipSlot;
    /* 0EB8 */ bool mShowCharacters;
    /* 0EB9 */ bool mUnk_EB9;
    /* 0EBA */ bool mUnk_EBA;
    /* 0EBB */ bool mUnk_EBB;
    /* 0EBC */ bool mEquipped;
    /* 0EBD */ u8 mPartyEnabled[3];
    /* 0EC0 */ u8 mUnk_EC0[3];
    /* 0EC3 */ u8 mUnk_EC3[3];
    /* 0EC6 */ u8 mUnk_EC6[3];
    /* 0EC9 */ bool mUnk_EC9;
    /* 0ECA */ bool mUnk_ECA;
    /* 0ECB */ bool mUnk_ECB;
    /* 0ECC */ s16 mQuestView;
    /* 0ECE */ u8 mFieldTextId;
    /* 0ECF */ bool mShowLinkLevel;
    /* 0ED0 */ u8 mEditMessage;
    /* 0ED1 */ u8 mUnk_ED1[3];
    /* 0ED4 */ s32 mReturnMenuId;
    /* 0ED8 */ bool mUnk_ED8;
    /* 0ED9 */ s8 mShopTown;
    /* 0EDA */ u8 mUnk_EDA[3];
    /* 0EDD */ s8 mUnk_EDD;
    /* 0EDE */ u8 mUnk_EDE[2];
    /* 0EE0 */ ItemType mDetailItemType;
    /* 0EE4 */ u8 mDetailItemId;
    /* 0EE5 */ u8 mUnk_EE5;
    /* 0EE6 */ u8 mSmithyResult;
    /* 0EE7 */ u8 mSmithyItemType;
    /* 0EE8 */ u8 mSmithyItemId;
    /* 0EE9 */ u8 mSmithyRefine;
    /* 0EEA */ bool mUnk_EEA;
    /* 0EEB */ u8 mUnk_EEB;
    /* 0EEC */ s32 mUnk_EEC;
    /* 0EF0 */ ItemType mUnk_EF0;
    /* 0EF4 */ u8 mLocalId;
    /* 0EF5 */ u8 mUnk_EF5;
    /* 0EF6 */ u16 mUnk_EF6;
    /* 0EF8 */ u16 mUnk_EF8;
    /* 0EFA */ u8 mUnk_EFA;
    /* 0EFC */ OSTick mStartTick;
    /* 0F04 */ char mLoginName[27];
    /* 0F1F */ u8 mUnk_F1F;
    /* 0F20 */ u8 mUnk_F20;
    /* 0F21 */ u8 mUnk_F21;
    /* 0F22 */ Button mButtons[40];
    /* 1012 */ u8 mPressedButton;
    /* 1013 */ bool mUnk_1013;
    /* 1014 */ u8 mShowSkill;
    /* 1015 */ u8 mUnk_1015;
    /* 1016 */ u8 mTownIcons;
    /* 1017 */ bool mUnk_1017;
    /* 1018 */ s16 mUnk_1018;
    /* 101A */ u8 mUnk_101A[2];
    /* 101C */

    MenuData();
    void InitVram(u32 bg, u32 obj, u32 subBg, u32 subObj);
};

class MenuManager : public MenuData {
public:
    /* 101C */ bool mSubLoaded;
    /* 101D */ bool mMainLoaded;
    /* 1020 */ s32 mPreviousSubMenuId;
    /* 1024 */ s32 mPreviousMainMenuId;
    /* 1028 */ s32 mPreviousMode;
    /* 102C */ s32 mMode;
    /* 1030 */ s32 mCharacterSource;
    /* 1034 */ u8 mUnk_1034;
    /* 1035 */ u8 mUnk_1035;
    /* 1038 */ cFieldMenuMode *mSubMenu;
    /* 103C */ cFieldMenuMode *mMainMenu;
    /* 1040 */

    MenuManager();
    static MenuManager *GetInstance();

    cFieldMenuMode *GetMainMenu() {
        return mMainMenu;
    }

    cFieldMenuMode *GetSubMenu() {
        return mSubMenu;
    }

    cNtrBgVrmMngrA *GetMainBg() {
        return &mMainBg;
    }
    cNtrObjChrVrmMngrA *GetMainObj() {
        return &mMainObj;
    }
    cNtrPltRamMngr *GetMainBgPalette() {
        return &mMainBgPalette;
    }
    cNtrPltRamMngr *GetMainObjPalette() {
        return &mMainObjPalette;
    }
    MenuOam *GetMainOam() {
        return &mMainOam;
    }

    cNtrBgVrmMngrB *GetSubBg() {
        return &mSubBg;
    }

    cNtrObjChrVrmMngrB *GetSubObj() {
        return &mSubObj;
    }

    cNtrPltRamMngr *GetSubBgPalette() {
        return &mSubBgPalette;
    }

    cNtrPltRamMngr *GetSubObjPalette() {
        return &mSubObjPalette;
    }

    MenuOam *GetSubOam() {
        return &mSubOam;
    }

    void SetDetailItem(ItemType type, u8 id, u8 arg) {
        mDetailItemType = type;
        mDetailItemId   = id;
        mUnk_EE5        = arg;
    }

    void LoadFieldMenus(bool sub, bool main);
    void LoadStatusMenus();
    void UnloadMenus();
    void SetMenu(bool sub, cFieldMenuMode *menu);
    void UnloadMenu(bool sub);
    void InitMenu(bool sub);
    void func_02060a70();
    void ReleaseMenus(bool sub, bool main);
    void LoadMenu(bool sub, s32 id);
    void Draw();
    void Update(fx32 step);
    void func_02061684(s32 arg);
    bool IsSubMenuState(s32 state);
    void SetSubMenuState(s32 state);
    bool IsMainMenuState(s32 state);
    void SetMainMenuState(s32 state);
    void func_02061738();
    void RedrawFieldMenu();
    void func_0206170c(s32 arg);
    void func_020617c8(s32 arg);
    void UpdateFieldMenu();
    bool IsFieldMenuFading();
    void func_02061914(s32 menu, s32 arg);
    void func_020617a0(bool arg);
    s32 GetMode();
    s32 GetPreviousMode();
    void func_02061d60();
    void LoadMessages();
    void FreeMessages();
    void ReadBaseStats();
    void ReadBonuses();
    void SetSmithyResult(u8 result, u8 type, u8 id, u8 refine) {
        mSmithyResult   = result;
        mSmithyItemType = type;
        mSmithyItemId   = id;
        mSmithyRefine   = refine;
    }
    void func_02061f24(bool useParty);
    void func_02061fd0(s32 slot, s32 unit, bool inParty);
    s8 GetTownIndex(s32 mapType);
    void SetMainPage(u8 value);
    u8 GetMainPage();
    void SetGuildPage(u8 value);
    u8 GetGuildPage();
    void ApplyStats();
    void RecalculateStats(bool useParty);
    void SetBaseStats(const UnitStats *stats);
    void SetBonuses(const StatModifiers *bonuses);
    void SetRates(const StatModifiers *rates);
    UnitStats *GetStats() {
        return &mStats;
    }
    void SetCharacterSlot(u8 value);
    u8 GetCharacterSlot();
    void SetJobMessage(s32 id);
    void SetMenuMessage(s32 id);
    void PreviewStats(u16 str, u16 agi, u16 vit, u16 intelligence, u16 dex, u16 luk);
    void func_020626d0(const UnitStats *stats, const StatModifiers *modifiers);
    void CalculateSavedStats(const SaveData *save, UnitStats *stats, StatModifiers *modifiers);
    void AddSavedEquipmentBonuses(const SaveData *save, StatModifiers *modifiers);
    void AddSavedEquipmentRates(const SaveData *save, StatModifiers *modifiers);
    void UpdateEquipEligibility(u8 type, u8 id);
    s32 GetStatColor(s32 change);
    s32 GetQuantityColor(s32 quantity, s32 limit);
    void ClearButtons();
    void SetButtonOffset(u8 index, s16 offset, s16 target) {
        mButtons[index].mOffset = offset;
        mButtons[index].mTarget = target;
    }
    bool IsButtonReady(u8 index) const {
        return mButtons[index].mTarget == mButtons[index].mOffset;
    }
    bool HasMessage() const {
        return mUnk_EAC > 0;
    }
    bool TickMessage() {
        if (mUnk_EAC > 0) {
            --mUnk_EAC;
        }
        return mUnk_EAC == 0;
    }
    void ClearNotice() {
        mUnk_EAC = 0;
        mUnk_EB0 = 0;
    }
    void SlideButtons(s32 step);
    void func_02062994();
    void func_020629ec();
    void DrawTime(cMessage *message, void *text, u16 stride);
    void func_02062be8();
    void SetButtonState(u8 index, u8 enabled, u8 pressed);
    u8 IsButtonEnabled(u8 index);
    s32 GetButtonState(u8 index);
};
