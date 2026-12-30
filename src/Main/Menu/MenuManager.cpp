#include "Menu/MenuManager.hpp"
#include "058_FieldDetails/cFieldDetails.hpp"

#include "008_MainEffect/cMainEffect.hpp"
#include "010_MainGuildDataSave/cMainGuildDataSave.hpp"
#include "012_MainGuildDone/cMainGuildDone.hpp"
#include "013_MainGuildConfirm/cMainGuildConfirm.hpp"
#include "051_MainButterfly/cMainButterfly.hpp"
#include "052_MainPassword/cMainPassword.hpp"
#include "053_FieldMenu/cFieldMenu.hpp"
#include "054_FieldMenuMap/cFieldMenuMap.hpp"
#include "061_FieldButterfly/cFieldButterfly.hpp"
#include "Character/SharedTables.hpp"
#include "Map/FieldController.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/cOverlayManager.hpp"

#pragma thumb on

static MenuManager *sInstance;

// For menus whose definitions are still private to the overlays, only the allocation
// size and the constructor are known here. Sizes include the cFieldMenuMode base.
#define DECLARE_MENU(type, size, arg)       \
    class type : public cFieldMenuMode {    \
    public:                                 \
        /* 0020 */ u8 mUnk_20[size - 0x20]; \
        type(arg);                          \
    }

DECLARE_MENU(cMainCard, 0x6500, void);
DECLARE_MENU(cMainGuildKafraSelect, 0x62C0, void);
DECLARE_MENU(cMainGuildMemberData, 0x622C, void);
DECLARE_MENU(cMainGuildMenu, 0x629C, void);
DECLARE_MENU(cMainEquip, 0x6438, void);
DECLARE_MENU(cMainHave, 0x69BC, void);
DECLARE_MENU(cMainMenu, 0x65A8, void);
DECLARE_MENU(cMainShortcut, 0x6B78, void);
DECLARE_MENU(cMainSetShortcut, 0x633C, void);
DECLARE_MENU(cMainSkill, 0x6398, void);
DECLARE_MENU(cMainStatus, 0x6378, void);
DECLARE_MENU(cMainCheckCard, 0x6264, void);
DECLARE_MENU(cMainOption, 0x64D4, void);
DECLARE_MENU(cMainInterrupt, 0x6714, void);
DECLARE_MENU(cMainEquipSelect, 0x631C, void);
DECLARE_MENU(cMainQuest, 0x6314, void);
DECLARE_MENU(cMainGuild, 0x65EC, void);
DECLARE_MENU(cMainRestart, 0x671C, void);
DECLARE_MENU(cMainDataLoad, 0x69B0, void);
DECLARE_MENU(cMainMemo, 0x74DC, void);
DECLARE_MENU(cFieldShortcut, 0x61F4, void);
DECLARE_MENU(cFieldQuest, 0x62D8, void);
DECLARE_MENU(cFieldGuild, 0x61FC, void);

namespace ItemShop {
    DECLARE_MENU(cItemShop, 0x683C, void);
} // namespace ItemShop

namespace WeaponShop {
    DECLARE_MENU(cWeaponShop, 0x69AC, void);
} // namespace WeaponShop

namespace Smithy {
    DECLARE_MENU(cSmithy, 0x6420, void);
} // namespace Smithy

namespace ItemShopSell {
    DECLARE_MENU(cItemShopSell, 0x645C, s32);
} // namespace ItemShopSell

namespace MultiMenu {
    DECLARE_MENU(cMultiStart, 0x6498, void);
    DECLARE_MENU(cMultiLobby, 0x64A4, void);
    DECLARE_MENU(cMultiLobbySingle, 0x647C, void);
    DECLARE_MENU(cMultiLotin, 0x6898, void);
    DECLARE_MENU(cMultiLotinSingle, 0x6740, void);
    DECLARE_MENU(cMultiError, 0x6264, void);
    DECLARE_MENU(cMultiCharMake, 0x65E8, void);
    DECLARE_MENU(cMultiMsgEdit, 0x6368, void);
    DECLARE_MENU(cMultiWifiMenu, 0x647C, void);
    DECLARE_MENU(cMultiWifiFriend, 0x6708, void);
    class cMultiWifiSeting : public cFieldMenuMode {
    public:
        cMultiWifiSeting();
    };
    DECLARE_MENU(cMultiWifiStart, 0x6494, void);
    DECLARE_MENU(cMultiWifiLink, 0x62D4, s32);
    DECLARE_MENU(cMultiGameOverSingle, 0x64A0, void);
    DECLARE_MENU(cMultiGameOver, 0x64B8, void);
} // namespace MultiMenu

namespace TextInput {
    DECLARE_MENU(cMainTextInput, 0x6390, void);
} // namespace TextInput

namespace TownMenu {
    DECLARE_MENU(cTownMenu, 0x68FC, void);
    DECLARE_MENU(cTownMenuSub, 0x6244, void);
} // namespace TownMenu

namespace FieldText {
    DECLARE_MENU(cFieldText, 0x6228, void);
} // namespace FieldText

#undef DECLARE_MENU

MenuManager::MenuManager() {
    mMainMenu           = NULL;
    mSubMenu            = NULL;
    mMainLoaded         = false;
    mSubLoaded          = false;
    mPreviousMainMenuId = 255;
    mPreviousSubMenuId  = 255;
    mPreviousMode       = 0;
    mMode               = 0;
    mCharacterSource    = 0;
    mGuildCharacterSlot = 0;
    mGuildListIndex     = 0;
}

MenuManager *MenuManager::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) MenuManager();
    }
    return sInstance;
}

void MenuManager::LoadFieldMenus(bool sub, bool main) {
    this->LoadMessages();
    u8 category = gMapCategories[(u8) GetGameData()->mMapType];
    if (main) {
        this->UnloadMenu(false);
        cOverlayManager::GetInstance()->Load(8);
        this->SetMenu(false, new(0, NULL, 0) cMainEffect());
        mMainLoaded = true;
    }
    if (sub) {
        this->UnloadMenu(true);
        if (category != GameData::CATEGORY_GUILD || GetGameData()->mProgress == 506) {
            cOverlayManager::GetInstance()->Load(54);
            this->SetMenu(true, new(0, NULL, 0) cFieldMenuMap());
        } else {
            cOverlayManager::GetInstance()->Load(57);
            this->SetMenu(true, new(0, NULL, 0) cFieldGuild());
            GetInstance()->mTownIcons = 1;
        }
        mSubLoaded = true;
    }
}

void MenuManager::LoadStatusMenus() {
    this->LoadMessages();
    GetInstance()->mButtonsEnabled = true;
    this->UnloadMenu(false);
    cOverlayManager::GetInstance()->Load(15);
    this->SetMenu(false, new(0, NULL, 0) cMainStatus());
    mMainLoaded = true;
    this->UnloadMenu(true);
    cOverlayManager::GetInstance()->Load(58);
    this->SetMenu(true, new(0, NULL, 0) cFieldDetails());
    mSubLoaded = true;
}

void MenuManager::UnloadMenus() {
    if (mMainLoaded) {
        mMainMenu->Release();
    }
    if (mMainMenu) {
        delete mMainMenu;
        mMainMenu = NULL;
    }
    cOverlayManager::GetInstance()->Unload(1);
    mMainLoaded = false;
    if (mSubLoaded) {
        mSubMenu->Release();
    }
    if (mSubMenu) {
        delete mSubMenu;
        mSubMenu = NULL;
    }
    cOverlayManager::GetInstance()->Unload(2);
    mSubLoaded = false;
    this->FreeMessages();
}

void MenuManager::SetMenu(bool sub, cFieldMenuMode *menu) {
    if (sub) {
        mSubMenu = menu;
    } else {
        mMainMenu = menu;
    }
}

void MenuManager::UnloadMenu(bool sub) {
    if (sub) {
        if (mSubMenu) {
            mPreviousSubMenuId = mSubMenu->mMenuId;
            if (mSubMenu) {
                delete mSubMenu;
                mSubMenu = NULL;
            }
            cOverlayManager::GetInstance()->Unload(2);
        }
    } else {
        if (mMainMenu) {
            mPreviousMainMenuId = mMainMenu->mMenuId;
            if (mMainMenu) {
                delete mMainMenu;
                mMainMenu = NULL;
            }
            cOverlayManager::GetInstance()->Unload(1);
        }
    }
}

void MenuManager::InitMenu(bool sub) {
    if (sub) {
        mSubMenu->Init();
    } else {
        mMainMenu->Init();
    }
}

void MenuManager::InitMenus() {
    bool subPalette  = false;
    bool mainPalette = false;
    if ((mPreviousMainMenuId == 24 && mMainMenu->mMenuId == 13) || (mPreviousMainMenuId == 24 && mMainMenu->mMenuId == 30) ||
        (mPreviousMainMenuId == 24 && mMainMenu->mMenuId == 22) || (mPreviousMainMenuId == 24 && mMainMenu->mMenuId == 28) ||
        (mPreviousMainMenuId == 23 && mMainMenu->mMenuId == 27 && GetGameData()->mMode == 9)) {
        subPalette = true;
    }
    if ((mPreviousMainMenuId == 13 && mMainMenu->mMenuId == 24) || (mPreviousMainMenuId == 30 && mMainMenu->mMenuId == 24) ||
        (mPreviousMainMenuId == 22 && mMainMenu->mMenuId == 24) || (mPreviousMainMenuId == 28 && mMainMenu->mMenuId == 24) ||
        (mPreviousMainMenuId == 27 && mMainMenu->mMenuId == 23 && GetGameData()->mMode == 9) ||
        GetInstance()->GetPreviousMode() == 26) {
        mainPalette = true;
    }
    if (subPalette) {
        DisableVramBanks();
        GX_SetBankForTex(GX_VRAM_TEX_01_AB);
        GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_0_F);
        GX_SetBankForBG(GX_VRAM_BG_128_D);
        GX_SetBankForOBJ(GX_VRAM_OBJ_16_G);
        GX_SetBankForSubBG(GX_VRAM_SUB_BG_128_C);
        GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_16_I);
        GX_SetBankForSubBGExtPltt(GX_VRAM_SUB_BGEXTPLTT_0123_H);
        GetInstance()->InitVram(GX_VRAM_BG_128_D, GX_VRAM_OBJ_16_G, GX_VRAM_SUB_BG_128_C, GX_VRAM_SUB_OBJ_16_I);
    } else if (mainPalette) {
        DisableVramBanks();
        GX_SetBankForTex(GX_VRAM_TEX_01_AB);
        GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_0_F);
        GX_SetBankForBG(GX_VRAM_BG_128_D);
        GX_SetBankForOBJ(GX_VRAM_OBJ_16_G);
        GX_SetBankForSubBG(GX_VRAM_SUB_BG_32_H);
        GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_16_I);
        GX_SetBankForBGExtPltt(GX_VRAM_BGEXTPLTT_0123_E);
        GetInstance()->InitVram(GX_VRAM_BG_128_D, GX_VRAM_OBJ_16_G, GX_VRAM_SUB_BG_32_H, GX_VRAM_SUB_OBJ_16_I);
    }
    mMainMenu->Init();
    mSubMenu->Init();
}

void MenuManager::ReleaseMenus(bool sub, bool main) {
    if (main) {
        mMainMenu->Release();
    }
    if (sub) {
        mSubMenu->Release();
    }
}

void MenuManager::LoadMenu(bool sub, s32 id) {
    cFieldMenuMode *menu = NULL;
    this->UnloadMenu(sub);
    switch (id) {
        case 0:
            cOverlayManager::GetInstance()->Load(54);
            menu = new(0, NULL, 0) cFieldMenuMap();
            break;
        case 1:
            cOverlayManager::GetInstance()->Load(53);
            menu = new(0, NULL, 0) cFieldMenu();
            break;
        case 2:
            cOverlayManager::GetInstance()->Load(55);
            menu = new(0, NULL, 0) cFieldShortcut();
            break;
        case 4:
            cOverlayManager::GetInstance()->Load(56);
            menu = new(0, NULL, 0) cFieldQuest();
            break;
        case 5:
            cOverlayManager::GetInstance()->Load(57);
            menu = new(0, NULL, 0) cFieldGuild();
            break;
        case 6:
            cOverlayManager::GetInstance()->Load(58);
            menu = new(0, NULL, 0) cFieldDetails();
            break;
        case 7:
            cOverlayManager::GetInstance()->Load(59);
            menu = new(0, NULL, 0) FieldText::cFieldText();
            break;
        case 8:
            cOverlayManager::GetInstance()->Load(60);
            menu = new(0, NULL, 0) TownMenu::cTownMenuSub();
            break;
        case 9:
            cOverlayManager::GetInstance()->Load(61);
            menu = new(0, NULL, 0) cFieldButterfly();
            break;
        case 10:
            cOverlayManager::GetInstance()->Load(8);
            menu = new(0, NULL, 0) cMainEffect();
            break;
        case 11:
            cOverlayManager::GetInstance()->Load(11);
            menu = new(0, NULL, 0) cMainMenu();
            break;
        case 12:
            cOverlayManager::GetInstance()->Load(15);
            menu = new(0, NULL, 0) cMainStatus();
            break;
        case 13:
            cOverlayManager::GetInstance()->Load(10);
            menu = new(0, NULL, 0) cMainHave();
            break;
        case 17:
            cOverlayManager::GetInstance()->Load(9);
            menu = new(0, NULL, 0) cMainEquip();
            break;
        case 18:
            cOverlayManager::GetInstance()->Load(19);
            menu = new(0, NULL, 0) cMainEquipSelect();
            break;
        case 20:
            cOverlayManager::GetInstance()->Load(7);
            menu = new(0, NULL, 0) cMainCard();
            break;
        case 21:
            cOverlayManager::GetInstance()->Load(16);
            menu = new(0, NULL, 0) cMainCheckCard();
            break;
        case 16:
            cOverlayManager::GetInstance()->Load(14);
            menu = new(0, NULL, 0) cMainSkill();
            break;
        case 14:
            cOverlayManager::GetInstance()->Load(12);
            menu = new(0, NULL, 0) cMainShortcut();
            break;
        case 15:
            cOverlayManager::GetInstance()->Load(13);
            menu = new(0, NULL, 0) cMainSetShortcut();
            break;
        case 22:
            cOverlayManager::GetInstance()->Load(20);
            menu = new(0, NULL, 0) cMainQuest();
            break;
        case 23:
            cOverlayManager::GetInstance()->Load(21);
            menu = new(0, NULL, 0) cMainGuild();
            break;
        case 24:
            cOverlayManager::GetInstance()->Load(26);
            menu = new(0, NULL, 0) cMainGuildMenu();
            break;
        case 25:
            cOverlayManager::GetInstance()->Load(27);
            menu = new(0, NULL, 0) cMainGuildConfirm();
            break;
        case 26:
            cOverlayManager::GetInstance()->Load(28);
            menu = new(0, NULL, 0) cMainGuildDone();
            break;
        case 27:
            cOverlayManager::GetInstance()->Load(29);
            menu = new(0, NULL, 0) cMainGuildMemberData();
            break;
        case 28:
            cOverlayManager::GetInstance()->Load(30);
            menu = new(0, NULL, 0) cMainGuildDataSave();
            break;
        case 29:
            cOverlayManager::GetInstance()->Load(31);
            menu = new(0, NULL, 0) cMainGuildKafraSelect();
            break;
        case 30:
            cOverlayManager::GetInstance()->Load(25);
            menu = new(0, NULL, 0) ItemShopSell::cItemShopSell(3);
            break;
        case 31:
            cOverlayManager::GetInstance()->Load(17);
            menu = new(0, NULL, 0) cMainOption();
            break;
        case 32:
            cOverlayManager::GetInstance()->Load(18);
            menu = new(0, NULL, 0) cMainInterrupt();
            break;
        case 33:
            cOverlayManager::GetInstance()->Load(47);
            menu = new(0, NULL, 0) cMainRestart();
            break;
        case 34:
            cOverlayManager::GetInstance()->Load(48);
            menu = new(0, NULL, 0) cMainDataLoad();
            break;
        case 35:
            cOverlayManager::GetInstance()->Load(49);
            menu = new(0, NULL, 0) cMainMemo();
            break;
        case 36:
            cOverlayManager::GetInstance()->Load(46);
            menu = new(0, NULL, 0) TextInput::cMainTextInput();
            break;
        case 37:
            cOverlayManager::GetInstance()->Load(51);
            menu = new(0, NULL, 0) cMainButterfly();
            break;
        case 38:
            cOverlayManager::GetInstance()->Load(52);
            menu = new(0, NULL, 0) cMainPassword();
            break;
        case 39:
            cOverlayManager::GetInstance()->Load(50);
            menu = new(0, NULL, 0) TownMenu::cTownMenu();
            break;
        case 40:
            cOverlayManager::GetInstance()->Load(25);
            menu = new(0, NULL, 0) ItemShopSell::cItemShopSell(0);
            break;
        case 41:
            cOverlayManager::GetInstance()->Load(22);
            menu = new(0, NULL, 0) ItemShop::cItemShop();
            break;
        case 42:
            cOverlayManager::GetInstance()->Load(25);
            menu = new(0, NULL, 0) ItemShopSell::cItemShopSell(1);
            break;
        case 43:
            cOverlayManager::GetInstance()->Load(23);
            menu = new(0, NULL, 0) WeaponShop::cWeaponShop();
            break;
        case 44:
            cOverlayManager::GetInstance()->Load(24);
            menu = new(0, NULL, 0) Smithy::cSmithy();
            break;
        case 45:
            cOverlayManager::GetInstance()->Load(32);
            menu = new(0, NULL, 0) MultiMenu::cMultiStart();
            break;
        case 46:
            if (GetGameData()->mMultiplayerMode) {
                cOverlayManager::GetInstance()->Load(33);
                menu = new(0, NULL, 0) MultiMenu::cMultiLobby();
            } else {
                cOverlayManager::GetInstance()->Load(34);
                menu = new(0, NULL, 0) MultiMenu::cMultiLobbySingle();
            }
            break;
        case 47:
            if (GetGameData()->mMultiplayerMode) {
                cOverlayManager::GetInstance()->Load(35);
                menu = new(0, NULL, 0) MultiMenu::cMultiLotin();
            } else {
                cOverlayManager::GetInstance()->Load(36);
                menu = new(0, NULL, 0) MultiMenu::cMultiLotinSingle();
            }
            break;
        case 48:
            cOverlayManager::GetInstance()->Load(37);
            menu = new(0, NULL, 0) MultiMenu::cMultiError();
            break;
        case 49:
            cOverlayManager::GetInstance()->Load(38);
            menu = new(0, NULL, 0) MultiMenu::cMultiCharMake();
            break;
        case 50:
            cOverlayManager::GetInstance()->Load(39);
            menu = new(0, NULL, 0) MultiMenu::cMultiMsgEdit();
            break;
        case 51:
            cOverlayManager::GetInstance()->Load(40);
            menu = new(0, NULL, 0) MultiMenu::cMultiWifiMenu();
            break;
        case 52:
            cOverlayManager::GetInstance()->Load(44);
            menu = new(0, NULL, 0) MultiMenu::cMultiWifiLink(0);
            break;
        case 53:
            cOverlayManager::GetInstance()->Load(44);
            menu = new(0, NULL, 0) MultiMenu::cMultiWifiLink(1);
            break;
        case 54:
            cOverlayManager::GetInstance()->Load(44);
            menu = new(0, NULL, 0) MultiMenu::cMultiWifiLink(2);
            break;
        case 56:
            cOverlayManager::GetInstance()->Load(43);
            menu = new(0, NULL, 0) MultiMenu::cMultiWifiStart();
            break;
        case 57:
            cOverlayManager::GetInstance()->Load(41);
            menu = new(0, NULL, 0) MultiMenu::cMultiWifiFriend();
            break;
        case 58:
            cOverlayManager::GetInstance()->Load(42);
            menu = new(0, NULL, 0) MultiMenu::cMultiWifiSeting();
            break;
        case 59:
            cOverlayManager::GetInstance()->Load(45);
            if (GetGameData()->mMultiplayerMode) {
                menu = new(0, NULL, 0) MultiMenu::cMultiGameOver();
            } else {
                menu = new(0, NULL, 0) MultiMenu::cMultiGameOverSingle();
            }
            break;
    }
    if (sub) {
        this->SetMenu(sub, menu);
        mSubMenu->mState = 0;
    } else {
        this->SetMenu(sub, menu);
        mMainMenu->ResetButtons();
        mMainMenu->mState = 0;
    }
}

void MenuManager::Draw() {
    if (mMainMenu) {
        mMainMenu->Draw();
    }
    if (mSubMenu) {
        mSubMenu->Draw();
    }
}

void MenuManager::Update(fx32 step) {
    if (mMainMenu && mMainMenu->Update(step) == 60) {
        this->LoadMenu(false, mMainMenu->mNextMenuId);
    }
    if (mSubMenu && mSubMenu->Update(step) == 60) {
        this->LoadMenu(true, mSubMenu->mNextMenuId);
    }
}

void MenuManager::VBlank(s32 arg) {
    if (mMainMenu) {
        mMainMenu->VBlank(arg);
    }
    if (mSubMenu) {
        mSubMenu->VBlank(arg);
    }
}

bool MenuManager::IsSubMenuState(s32 state) {
    if (mSubMenu) {
        return state == mSubMenu->mState;
    }
    return false;
}

void MenuManager::SetSubMenuState(s32 state) {
    mSubMenu->mState = state;
}

bool MenuManager::IsMainMenuState(s32 state) {
    if (mMainMenu) {
        return state == mMainMenu->mState;
    }
    return false;
}

void MenuManager::SetMainMenuState(s32 state) {
    mMainMenu->mState = state;
}

void MenuManager::SetMode(s32 mode) {
    mPreviousMode = mMode;
    mMode         = mode;
}

s32 MenuManager::GetMode() {
    return mMode;
}

s32 MenuManager::GetPreviousMode() {
    return mPreviousMode;
}

void MenuManager::RefreshFieldMenus() {
    if (mSubMenu && mSubMenu->mMenuId == 0) {
        static_cast<cFieldMenuMap *>(GetInstance()->GetSubMenu())->Refresh();
    }
    if (mMainMenu && mMainMenu->mMenuId == 10) {
        static_cast<cMainEffect *>(GetInstance()->GetMainMenu())->Refresh();
    }
}

void MenuManager::RedrawFieldMenu() {
    if (mSubMenu && mSubMenu->mMenuId == 0) {
        GetInstance()->GetSubMenu()->mRedraw = true;
    }
}

void MenuManager::CancelSkill(bool stop) {
    if (mMainMenu && mMainMenu->mMenuId == 10) {
        static_cast<cMainEffect *>(GetInstance()->GetMainMenu())->CancelSkill(stop);
    }
}

void MenuManager::CancelShortcutSkill(s32 stop) {
    if (mMainMenu && mMainMenu->mMenuId == 10) {
        gFieldController->SetMode(FieldController::MODE_FIELD);
        static_cast<cMainEffect *>(GetInstance()->GetMainMenu())->CancelSkill(stop);
        GetInstance()->mShortcutSlot = 4;
    }
}

void MenuManager::UpdateFieldMenu() {
    if (!mSubMenu || !mSubLoaded) {
        return;
    }
    u8 mapNo;
    u8 type     = GetGameData()->mMapType;
    u8 category = gMapCategories[type];
    if (category != GameData::CATEGORY_GUILD || (category == GameData::CATEGORY_GUILD && GetGameData()->mProgress == 506)) {
        if (mSubMenu->mMenuId != 0) {
            this->UnloadMenu(true);
            cOverlayManager::GetInstance()->Load(54);
            this->SetMenu(true, new(0, NULL, 0) cFieldMenuMap());
            this->InitMenu(true);
        } else {
            mapNo = GetGameData()->mMapNo;
            static_cast<cFieldMenuMap *>(GetInstance()->GetSubMenu())->LoadMap(type, mapNo, false);
            GetInstance()->GetSubMenu()->mRedraw = true;
        }
    } else if (mSubMenu->mMenuId != 5) {
        this->UnloadMenu(true);
        cOverlayManager::GetInstance()->Load(57);
        this->SetMenu(true, new(0, NULL, 0) cFieldGuild());
        GetInstance()->mTownIcons = 1;
        this->InitMenu(true);
    }
}

void MenuManager::ChangeMenus(s32 mainMenu, s32 subMenu) {
    mTransition            = 8;
    mSubMenu->mNextMenuId  = subMenu;
    mSubMenu->mState       = 7;
    mMainMenu->mNextMenuId = mainMenu;
    mMainMenu->mState      = 7;
    gFieldController->SetMode(FieldController::MODE_MENU);
    GetGameData()->mMode = 6;
}

bool MenuManager::IsFieldMenuFading() {
    if (mSubMenu->mMenuId == 6) {
        cFieldDetails *details = dynamic_cast<cFieldDetails *>(mSubMenu);
        if (details && details->IsFading()) {
            return true;
        }
    } else if (mSubMenu->mMenuId == 1) {
        cFieldMenu *menu = dynamic_cast<cFieldMenu *>(mSubMenu);
        if (menu && menu->IsFading()) {
            return true;
        }
    }
    return false;
}
