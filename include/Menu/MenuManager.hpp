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
    /* 0E9C */ s32 mTransition;
    // 0 consumption, 1 equipment, 2 sundries, 3 event item, 4 shop item, 5 card, 6 skill of the shortcut, 7 skill, 8 status.
    /* 0EA0 */ s32 mDetailCategory;
    /* 0EA4 */ s16 mSkillId;
    /* 0EA6 */ u8 mUnk_EA6[2];
    /* 0EA8 */ s32 mActiveSkill;
    /* 0EAC */ s32 mNoticeTime;
    /* 0EB0 */ s32 mNotice;
    /* 0EB4 */ s32 mEquipSlot;
    /* 0EB8 */ bool mShowCharacters;
    /* 0EB9 */ bool mFromLobby;
    /* 0EBA */ bool mUnk_EBA;
    /* 0EBB */ bool mCanSelectCharacter;
    /* 0EBC */ bool mEquipped;
    /* 0EBD */ u8 mPartyEnabled[3];
    /* 0EC0 */ u8 mPartyStatsUp[3];
    /* 0EC3 */ u8 mPartyStatsDown[3];
    /* 0EC6 */ u8 mPartyEquipped[3];
    /* 0EC9 */ bool mNewItem;
    /* 0ECA */ bool mNewEquipment;
    /* 0ECB */ bool mNewCard;
    /* 0ECC */ s16 mQuestView;
    /* 0ECE */ u8 mFieldTextId;
    /* 0ECF */ bool mShowLinkLevel;
    /* 0ED0 */ u8 mEditMessage;
    /* 0ED1 */ u8 mUnk_ED1[3];
    /* 0ED4 */ s32 mReturnMenuId;
    /* 0ED8 */ bool mKeepSubMenu;
    /* 0ED9 */ s8 mShopTown;
    /* 0EDA */ u8 mHasEventPosition;
    /* 0EDB */ u8 mContinued;
    /* 0EDC */ u8 mHasDetails;
    /* 0EDD */ s8 mSlotOverride;
    /* 0EDE */ u8 mUnk_EDE[2];
    /* 0EE0 */ ItemType mDetailItemType;
    /* 0EE4 */ u8 mDetailItemId;
    /* 0EE5 */ u8 mDetailRefine;
    /* 0EE6 */ u8 mSmithyResult;
    /* 0EE7 */ u8 mSmithyItemType;
    /* 0EE8 */ u8 mSmithyItemId;
    /* 0EE9 */ u8 mSmithyRefine;
    /* 0EEA */ bool mRestoreEquipment;
    /* 0EEB */ u8 mUnk_EEB;
    /* 0EEC */ s32 mCardMode;
    /* 0EF0 */ ItemType mCardItemType;
    /* 0EF4 */ u8 mLocalId;
    /* 0EF5 */ u8 mUnk_EF5;
    /* 0EF6 */ u16 mTimeLimit;
    /* 0EF8 */ u16 mTimeLeft;
    /* 0EFA */ u8 mUnk_EFA;
    /* 0EFC */ OSTick mStartTick;
    /* 0F04 */ char mLoginName[27];
    /* 0F1F */ u8 mCharacterGender;
    /* 0F20 */ u8 mCharacterFace;
    /* 0F21 */ u8 mCharacterColor;
    /* 0F22 */ Button mButtons[40];
    /* 1012 */ u8 mPressedButton;
    /* 1013 */ bool mButtonsEnabled;
    /* 1014 */ u8 mShowSkill;
    /* 1015 */ u8 mShowItem;
    /* 1016 */ u8 mTownIcons;
    /* 1017 */ bool mFadeSubScreen;
    /* 1018 */ s16 mWarpState;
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
    /* 1034 */ u8 mGuildCharacterSlot;
    /* 1035 */ u8 mGuildListIndex;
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

    void SetDetailItem(ItemType type, u8 id, u8 refine) {
        mDetailItemType = type;
        mDetailItemId   = id;
        mDetailRefine   = refine;
    }

    void LoadFieldMenus(bool sub, bool main);
    void LoadStatusMenus();
    void UnloadMenus();
    void SetMenu(bool sub, cFieldMenuMode *menu);
    void UnloadMenu(bool sub);
    void InitMenu(bool sub);
    void InitMenus();
    void ReleaseMenus(bool sub, bool main);
    void LoadMenu(bool sub, s32 id);
    void Draw();
    void Update(fx32 step);
    void VBlank(s32 arg);
    bool IsSubMenuState(s32 state);
    void SetSubMenuState(s32 state);
    bool IsMainMenuState(s32 state);
    void SetMainMenuState(s32 state);
    void RefreshFieldMenus();
    void RedrawFieldMenu();
    void SetMode(s32 mode);
    void CancelShortcutSkill(s32 stop);
    void UpdateFieldMenu();
    bool IsFieldMenuFading();
    void ChangeMenus(s32 mainMenu, s32 subMenu);
    void CancelSkill(bool stop);
    s32 GetMode();
    s32 GetPreviousMode();
    void UpdateTransition();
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
    void CalculateStats(bool useParty);
    void CalculateMemberStats(s32 slot, s32 unit, bool inParty);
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
    void SetStats(const UnitStats *stats, const StatModifiers *modifiers);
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
        return mNoticeTime > 0;
    }
    bool TickMessage() {
        if (mNoticeTime > 0) {
            --mNoticeTime;
        }
        return mNoticeTime == 0;
    }
    void ClearNotice() {
        mNoticeTime = 0;
        mNotice     = 0;
    }
    void SlideButtons(s32 step);
    void ResetTime();
    void UpdateTime();
    void DrawTime(cMessage *message, void *text, u16 stride);
    void ReturnToLobby();
    void SetButtonState(u8 index, u8 enabled, u8 pressed);
    u8 IsButtonEnabled(u8 index);
    s32 GetButtonState(u8 index);
};
