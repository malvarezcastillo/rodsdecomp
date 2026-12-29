#pragma once

#include "Menu/MenuManager.hpp"
#include "Menu/cFieldMenuMode.hpp"

inline void DrawShopPrompt(cFieldMenuMode &menu, void *tiles, s32 spacing, u8 yes, u8 no, s32 prompt) {
    MenuManager *labels = MenuManager::GetInstance();
    labels->SetMenuMessage(136);
    s32 y  = MenuManager::GetInstance()->GetButtonState(yes) ? 151 : 150;
    labels = MenuManager::GetInstance();
    menu.DrawMessage(tiles, 32, 0, &labels->mMenuMessage, false, 70, y, 0, spacing);
    labels = MenuManager::GetInstance();
    labels->SetMenuMessage(137);
    y      = MenuManager::GetInstance()->GetButtonState(no) ? 151 : 150;
    labels = MenuManager::GetInstance();
    menu.DrawMessage(tiles, 32, 0, &labels->mMenuMessage, false, 150, y, 0, 0);
    labels = MenuManager::GetInstance();
    labels->SetMenuMessage(prompt);
    labels = MenuManager::GetInstance();
    menu.DrawMessage(tiles, 32, 1, &labels->mMenuMessage, false, 33, 112, 0, 0);
}

inline void DrawShopQuantity(cFieldMenuMode &menu, void *tiles, char *text, const s8 &quantity) {
    text[1] = 0;
    text[0] = '0' + quantity / 10;
    menu.DrawString(tiles, 32, 0, text, 197, 91, 0, 0);
    text[0] = '0' + quantity % 10;
    menu.DrawString(tiles, 32, 0, text, 213, 91, 0, 0);
}
