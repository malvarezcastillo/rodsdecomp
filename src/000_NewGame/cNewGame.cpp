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
    data_020ddb30->mPartyIds[0] = 0;
    data_020ddb30->mPartyIds[1] = -1;
    data_020ddb30->mPartyIds[2] = -1;
    data_020ddb30->mSaveVersion = 0;
    strcpy(data_020ddb30->mScript, mLua.GetStringField("%s%s", "NEWGAME_INFO", "FirstScript"));
    data_020ddb30->mMapType  = mLua.GetIntField("%s%s", "NEWGAME_INFO", "MapType");
    data_020ddb30->mMapNo    = mLua.GetIntField("%s%s", "NEWGAME_INFO", "MapNo");
    data_020ddb30->mPosNo    = 0;
    data_020ddb30->mProgress = 0;
    data_020ddb30->mFlags->ClearAll();
    data_020ddb30->InitFlags();
    data_020ddb30->mFlags->Set(4003);
    data_020ddb30->mFlags->Set(GameData::FLAG_NO_SPAWNS);
    data_020ddb30->mFlags->Set(GameData::FLAG_NO_AI);
    cTaskManager::GetInstance()->mFrameCount = 0;
    cTaskID::GetInstance()->mNext            = 2;
    mRunning                                 = 0;
}

void cNewGame::Draw() {}
