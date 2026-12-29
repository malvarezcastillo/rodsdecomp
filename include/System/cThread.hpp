#pragma once

#include "System/Nitro.hpp"

class cThreadQueue {
public:
    /* 00 (vtable) */
    /* 04 */ OSThreadQueue mQueue;
    /* 0C */

    cThreadQueue() {
        OS_InitThreadQueue(&mQueue);
    }
    virtual ~cThreadQueue() {}
};

class cThread {
public:
    /* 00 (vtable) */
    /* 04 */ OSThread mThread;
    /* C4 */ u8 *mStack;
    /* C8 */

    cThread() :
        mStack(NULL) {}
    virtual ~cThread() {
        if (mStack) {
            // The game checks again on the array deletion path before clearing the pointer.
            if (mStack) {
                delete[] mStack;
                mStack = NULL;
            }
            OS_DestroyThread(&mThread);
        }
    }

    void Sleep();
};

class cThreadObj {
public:
    /* 00 (vtable) */
    /* 04 */ cThread mThread;
    /* CC */

    cThreadObj();
    virtual ~cThreadObj();
    virtual cThread *StartThread(u32 priority, int heap, u32 stackSize);
    virtual void Run() {}
    virtual cThread *GetThread() {
        return &mThread;
    }
};
