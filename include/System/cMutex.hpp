#pragma once

#define SDK_ARM9
#include <stddef.h>

#include <nitro/os/common/mutex.h>

class cMutex {
public:
    /* 00 (vtable) */
    /* 04 */ OSMutex mMutex;
    /* 1C */

    cMutex() {}
    virtual ~cMutex() {}

    void Init() {
        OS_InitMutex(&mMutex);
    }
    void Lock() {
        OS_LockMutex(&mMutex);
    }
    void Unlock() {
        OS_UnlockMutex(&mMutex);
    }
};
