#include "System/cTaskID.hpp"
#include "System/Memory.hpp"
#include "System/cOverlayManager.hpp"

#pragma thumb on

void CreateNewGame();
void CreateField();
void CreateWorldMap();
void CreateNameEntry();
void CreateMenuTask();
void CreateTitle();
void CreateCredit();

static cTaskID *sInstance;

cTaskID::cTaskID() :
    mCurrent(9),
    mNext(9) {}

cTaskID::~cTaskID() {}

cTaskID *cTaskID::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) cTaskID();
    }
    return sInstance;
}

void cTaskID::func_0207b1dc() {
    mNext = 0;
}

void cTaskID::LoadNext() {
    mCurrent = mNext;
    switch (mCurrent) {
        case 0:
            mCurrent = 1;
            cOverlayManager::GetInstance()->Load(4);
            CreateTitle();
            break;
        case 1:
            cOverlayManager::GetInstance()->Load(4);
            CreateTitle();
            break;
        case 6:
            cOverlayManager::GetInstance()->Load(0);
            CreateNewGame();
            break;
        case 2:
            cOverlayManager::GetInstance()->Load(1);
            CreateField();
            break;
        case 4:
            cOverlayManager::GetInstance()->Load(2);
            CreateWorldMap();
            break;
        case 5:
            cOverlayManager::GetInstance()->Load(3);
            CreateNameEntry();
            break;
        case 3:
            cOverlayManager::GetInstance()->Load(6);
            CreateMenuTask();
            break;
        case 7:
            cOverlayManager::GetInstance()->Load(5);
            CreateCredit();
            break;
    }
}
