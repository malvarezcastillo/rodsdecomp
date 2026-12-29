#pragma once

#include "Map/FieldController.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "System/GameData.hpp"

inline void ReturnToFieldMenu() {
    MenuManager::GetInstance()->mUnk_E9C                   = 7;
    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 0;
    MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 10;
    MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
    data_020ddbbc->SetMode(0);
    data_020ddb30->mMode = 7;
}

inline void ChangeMainMenu(s32 id) {
    MenuManager::GetInstance()->mUnk_E9C                   = 8;
    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = id;
    MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
}

inline bool CheckMenuButton(cFieldMenuMode &menu, MenuTouch *touch, u8 index, u8 *result) {
    if (menu.vfunc_60(touch, index)) {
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
