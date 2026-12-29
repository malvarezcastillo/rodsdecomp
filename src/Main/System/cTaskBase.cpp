#include "System/cTaskBase.hpp"
#include "System/cTaskManager.hpp"

#pragma thumb on

cTaskBase::cTaskBase() :
    mUnk_04(0),
    mRunning(1) {
    mUnk_0C = false;
}

cTaskBase::~cTaskBase() {}

void cTaskBase::UpdateTasks() {
    if (cTaskManager::GetInstance()->mWaiting) {
        mTasks.Update();
    }
}

int cTaskBase::Init() {
    return 0;
}

void cTaskBase::Update() {}

void cTaskBase::Draw() {}

int cTaskBase::Exit() {
    return 0;
}

u32 cTaskBase::Execute() {
    this->Update();
    return mRunning;
}

void cTaskBase::vfunc_20() {}
