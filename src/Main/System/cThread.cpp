#include "System/cThread.hpp"
#include "System/Memory.hpp"
#include "System/cTaskManager.hpp"

#pragma thumb on

static void ThreadMain(void *arg) {
    static_cast<cThreadObj *>(arg)->Run();
}

void cThread::Sleep() {
    OS_SleepThread(&cTaskManager::GetInstance()->mQueue.mQueue);
}

cThreadObj::cThreadObj() {}

cThreadObj::~cThreadObj() {}

cThread *cThreadObj::StartThread(u32 priority, int heap, u32 stackSize) {
    mThread.mStack = new(heap, NULL, 0) u8[stackSize];
    OS_CreateThread(&mThread.mThread, ThreadMain, this, mThread.mStack + stackSize, stackSize, priority);
    OS_WakeupThreadDirect(&mThread.mThread);
    return &mThread;
}
