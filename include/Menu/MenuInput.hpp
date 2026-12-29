#pragma once

#include "Character/cCharacter.hpp"
#include "Map/FieldController.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "System/GameData.hpp"

inline CharacterAppearance::UnitId GetMenuUnitId() {
    u8 slot                               = MenuManager::GetInstance()->GetCharacterSlot();
    const CharacterAppearance &appearance = gCharacterManager->GetCharacter(slot)->GetAppearance();
    return appearance.mUnitId;
}

inline void ReturnToFieldMenu(s32 transition = 7, s32 mode = 7) {
    MenuManager::GetInstance()->mTransition                = transition;
    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 0;
    MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 10;
    MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
    gFieldController->SetMode(FieldController::MODE_FIELD);
    gGameData->mMode = mode;
}

inline void ChangeMainMenu(s32 id) {
    MenuManager::GetInstance()->mTransition                = 8;
    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = id;
    MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
}

inline void EnableMenuButton(u8 index) {
    MenuManager *menu = MenuManager::GetInstance();
    menu->SetButtonState(index, 1, 0);
}

inline bool CheckMenuButton(cFieldMenuMode &menu, MenuTouch *touch, u8 index, u8 *result) {
    if (menu.HitButton(touch, index)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(index, 1, 1);
            MenuManager::GetInstance()->mPressedButton = index;
            *result                                    = 1;
        }
        if ((touch->flags & 4) && index == MenuManager::GetInstance()->mPressedButton) {
            MenuManager::GetInstance()->SetButtonState(index, 1, 0);
            return true;
        }
    }
    return false;
}

inline bool HitMenuButton(const MenuRect *buttons, MenuTouch *touch, u8 index) {
    if (index != 0xFF && touch->x >= buttons[index].left && touch->x <= buttons[index].right &&
        touch->y >= buttons[index].top && touch->y <= buttons[index].bottom) {
        return true;
    }
    return false;
}

inline bool CancelMenuButton(cFieldMenuMode &menu, const MenuRect *buttons, MenuTouch *touch, u8 index) {
    if (index != 0xFF && (touch->flags & 2) &&
        (touch->x < buttons[index].left || touch->x > buttons[index].right || touch->y < buttons[index].top ||
         touch->y > buttons[index].bottom)) {
        menu.ResetButtons();
        return true;
    }
    return false;
}
