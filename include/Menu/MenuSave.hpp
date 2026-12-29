#pragma once

#include "System/GameData.hpp"
#include "System/SaveData.hpp"
#include "System/SaveManager.hpp"
#include "System/cTaskManager.hpp"

inline SaveManager::Result ReadMenuSave(SaveData *data, s32 request) {
    data_020ddb30->mSaveData = data;
    SaveManager::GetInstance()->Start(request);
    while (SaveManager::GetInstance()->mOperation != SaveManager::IDLE) {
        cTaskManager::GetInstance()->GetThread()->Sleep();
        SaveManager::GetInstance()->Update();
    }
    return SaveManager::GetInstance()->mResult;
}
