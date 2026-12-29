#pragma once

#include "System/Nitro.hpp"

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
