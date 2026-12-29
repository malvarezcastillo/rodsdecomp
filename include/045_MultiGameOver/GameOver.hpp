#pragma once

#include "Graphics/FadeManager.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuMotion.hpp"
#include "Menu/MenuSave.hpp"
#include "Menu/MultiMenu.hpp"
#include "Network/Network.hpp"
#include "Script/CFlag.hpp"
#include "Sound/SoundManager.hpp"
#include "System/Memory.hpp"

namespace MultiMenu {
    static void OpenSaveMenu(s32 returnId) {
        u8 slot        = data_020ddb30->mSaveSlot;
        SaveData *save = new(0, NULL, 0) SaveData;
        memset(save, 0, sizeof(SaveData));
        data_020ddb30->mSaveData = save;
        s32 request              = slot == 0 ? 3 : 5;
        SaveManager::GetInstance()->Start(request);
        while (SaveManager::GetInstance()->mOperation != SaveManager::IDLE) {
            SaveManager::GetInstance()->Update();
        }
        SaveManager::Result result = SaveManager::GetInstance()->mResult;
        if (result == SaveManager::SUCCESS || result == SaveManager::INVALID) {
            MenuManager::GetInstance()->func_0206170c(28);
        } else if (result == SaveManager::EMPTY) {
            MenuManager::GetInstance()->func_0206170c(29);
        } else {
            MenuManager::GetInstance()->mReturnMenuId              = returnId;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 28;
            MenuManager::GetInstance()->mUnk_E9C                   = 8;
            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
            // As in the guild save menu, the game pairs scalar new with array delete.
            if (save) {
                delete[] save;
            }
            return;
        }
        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 25;
        MenuManager::GetInstance()->mUnk_E9C                   = 8;
        MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
        MenuManager::GetInstance()->mItemId                    = slot;
        MenuManager::GetInstance()->mReturnMenuId              = returnId;
        if (save) {
            delete[] save;
        }
    }
} // namespace MultiMenu
