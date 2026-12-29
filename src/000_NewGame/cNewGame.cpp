#include "Scene/cBase3DScene.hpp"
#include "Script/CFlag.hpp"
#include "Script/LuaScript.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/cTaskID.hpp"
#include "System/cTaskManager.hpp"

#include <string.h>

class cNewGame : public cBase3DScene {
public:
    /* 1D8 */ LuaScript mLua;
    /* 240 */

    cNewGame();
    virtual ~cNewGame();
    virtual s32 Init();
    virtual void Update();
    virtual void Draw();
    virtual s32 Exit();
};

void CreateNewGame() {
    cTaskManager::GetInstance()->mNextTask = new(0, NULL, 0) cNewGame();
}

cNewGame::cNewGame() {}

cNewGame::~cNewGame() {
    mLua.Close();
}

s32 cNewGame::Init() {
    this->MakeCurrent();
    this->InitGraphics();
    this->InitScene();
    this->LoadData();
    mLua.Open();
    lua_settop(mLua.mState, 0);
    mLua.RunFile("/script/event/dat_newgame.lbn");
    return 0;
}

s32 cNewGame::Exit() {
    return 0;
}

void cNewGame::Update() {
    gGameData->mPartyIds[0] = 0;
    gGameData->mPartyIds[1] = -1;
    gGameData->mPartyIds[2] = -1;
    gGameData->mSaveVersion = 0;
    strcpy(gGameData->mScript, mLua.GetStringField("%s%s", "NEWGAME_INFO", "FirstScript"));
    gGameData->mMapType  = mLua.GetIntField("%s%s", "NEWGAME_INFO", "MapType");
    gGameData->mMapNo    = mLua.GetIntField("%s%s", "NEWGAME_INFO", "MapNo");
    gGameData->mPosNo    = 0;
    gGameData->mProgress = 0;
    gGameData->mFlags->ClearAll();
    gGameData->InitFlags();
    gGameData->mFlags->Set(4003);
    gGameData->mFlags->Set(GameData::FLAG_NO_SPAWNS);
    gGameData->mFlags->Set(GameData::FLAG_NO_AI);
    cTaskManager::GetInstance()->mFrameCount = 0;
    cTaskID::GetInstance()->mNext            = 2;
    mRunning                                 = 0;
}

void cNewGame::Draw() {}
