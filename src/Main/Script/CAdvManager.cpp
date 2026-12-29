#include "Script/CAdvManager.hpp"
#include "Character/cCharacter.hpp"
#include "Character/cCharacterManager.hpp"
#include "Script/CAdvMessage.hpp"
#include "Script/CAdvPrimitive.hpp"
#include "Script/CAdvScript.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/cTaskID.hpp"
#include "System/cTaskManager.hpp"

#include <string.h>

#pragma thumb on

static CAdvManager *sInstance;

CAdvManager::CAdvManager() {
    mUnk_04    = 1 << 12;
    mMessage   = NULL;
    mPrimitive = NULL;
    mScript    = NULL;
    mUnk_08    = 0;
}

CAdvManager::~CAdvManager() {
    if (mMessage) {
        delete mMessage;
        mMessage = NULL;
    }
    if (mPrimitive) {
        delete mPrimitive;
        mPrimitive = NULL;
    }
    if (mScript) {
        delete mScript;
        mScript = NULL;
    }
}

CAdvManager *CAdvManager::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) CAdvManager();
    }
    return sInstance;
}

void CAdvManager::Init() {
    mMessage   = new(0, NULL, 0) CAdvMessage();
    mScript    = new(0, NULL, 0) CAdvScript();
    mPrimitive = new(0, NULL, 0) CAdvPrimitive();
    mMessage->Init();
    mPrimitive->Init();
    mScript->Init();
    memset(mScriptFile, 0, sizeof(mScriptFile));
}

void CAdvManager::Update() {
    bool wasRunning = GetInstance()->mScript->IsRunning();
    mScript->Update();
    mMessage->Update();
    mPrimitive->Update();

    if (wasRunning && !GetInstance()->mScript->IsRunning()) {
        s32 id = data_020ddb30->mMapType;
        if ((id < 67 || id > 69) && id != 74) {
            for (s32 i = 0; i < 3; ++i) {
                cCharacter *character = data_020ddb08->GetCharacter(i);
                if (character) {
                    character->mEventMoveState = 0;
                }
                data_020ddb30->RestoreConditions(i);
            }
        }
        if (cTaskID::GetInstance()->mCurrent == 2) {
            cTaskManager::GetInstance()->mHalfFrameRate = true;
        } else {
            cTaskManager::GetInstance()->mHalfFrameRate = false;
        }
        lua_gc(GetInstance()->mScript->mLua.mState, LUA_GCCOLLECT, 0);
        s32 initial        = GetInstance()->mScript->mInitialMemory;
        CAdvScript *script = GetInstance()->mScript;
        s32 usage          = script->mLua.GetMemoryUsage();
        if (usage != initial) {
            GetInstance()->mScript->Reset();
        }
        GetInstance()->mMessage->ClearTalkInfo();
        mUnk_08 = 0;
        memset(mScriptFile, 0, sizeof(mScriptFile));
    }
}
