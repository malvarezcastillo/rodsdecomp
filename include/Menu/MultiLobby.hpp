#pragma once

#include "Menu/MenuInput.hpp"
#include "Menu/MultiMenu.hpp"

namespace MultiMenu {
    inline void OpenLobbyEquipment() {
        MenuManager::GetInstance()->mUnk_EB9                  = true;
        MenuManager::GetInstance()->mUnk_E9C                  = 8;
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
        MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 11;
        MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
        MenuManager::GetInstance()->ClearButtons();
        MenuManager::GetInstance()->ClearNotice();
    }
    inline void SelectStartingFloor(s32 option) {
        switch (option) {
            case 0:
                data_020ddb30->mFloor = 0;
                break;
            case 1:
                data_020ddb30->mFloor = 15;
                break;
            case 2:
                data_020ddb30->mFloor = 30;
                break;
        }
    }
    inline void EnterDungeon() {
        ReturnToFieldMenu();
        data_020ddb30->mMapType = data_020ddb30->mDungeonType;
        data_020ddb30->mMapNo   = data_020ddb30->mAreas[data_020ddb30->mDungeonNo];
        data_020ddb30->mUnk_3A  = 0;
    }
    template <class T> inline void DrawLobbyActions(T &menu) {
        if (menu.mMotion.mSlots[0].type != 4) {
            menu.mMessage.SetMessage(14);
            menu.DrawMessage(menu.mText, 32, 0, &menu.mMessage, false, 70, 70, 0, 0);
        }
        if (menu.mMotion.mSlots[1].type != 4) {
            menu.mMessage.SetMessage(15);
            menu.DrawMessage(menu.mText, 32, 0, &menu.mMessage, false, 70, 102, 0, 0);
        }
    }
    template <class T> inline void DrawFloorOptions(T &menu, s16 x) {
        if (menu.mMotion.mSlots[0].type != 4) {
            menu.mMessage.SetMessage(11);
            menu.DrawMessage(menu.mText, 32, 0, &menu.mMessage, false, x, 54, 0, 0);
        }
        if (menu.mMotion.mSlots[1].type != 4) {
            menu.mMessage.SetMessage(12);
            menu.DrawMessage(menu.mText, 32, 0, &menu.mMessage, false, x, 86, 0, 0);
        }
        if (menu.mMotion.mSlots[2].type != 4) {
            menu.mMessage.SetMessage(13);
            menu.DrawMessage(menu.mText, 32, 0, &menu.mMessage, false, x, 118, 0, 0);
        }
    }
    inline void ShowLobbyActions(MenuMotion &motion) {
        motion.MoveY(4, -16, 6, 0, 0, true);
        motion.MoveY(4, -48, 6, 0, 1, true);
        MenuManager::GetInstance()->mFieldTextId = 5;
    }
    inline void ShowFloorOptions(MenuMotion &motion) {
        motion.MoveY(4, 0, 6, 0, 0, true);
        motion.MoveY(4, -32, 6, 0, 1, true);
        motion.MoveY(4, -64, 6, 0, 2, true);
        MenuManager::GetInstance()->mFieldTextId = 6;
    }
} // namespace MultiMenu
