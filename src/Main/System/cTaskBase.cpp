#include "System/cTaskBase.hpp"
#include "System/cTaskManager.hpp"

#pragma thumb on

cTaskBase::cTaskBase() :
    mUnk_04(0),
    mUnk_08(1) {
    mUnk_0C = false;
}

cTaskBase::~cTaskBase() {}

void cTaskBase::UpdateTasks() {
    if (cTaskManager::GetInstance()->mWaiting) {
        mTasks.Update();
    }
}

int cTaskBase::vfunc_10() {
    return 0;
}

void cTaskBase::vfunc_14() {}

void cTaskBase::vfunc_18() {}

int cTaskBase::vfunc_1C() {
    return 0;
}

u32 cTaskBase::vfunc_24() {
    this->vfunc_14();
    return mUnk_08;
}

void cTaskBase::vfunc_20() {}
