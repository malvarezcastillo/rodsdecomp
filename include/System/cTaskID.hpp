#pragma once

#include "types.h"

class cTaskID {
public:
    /* 00 (vtable) */
    /* 04 */ u32 mCurrent;
    /* 08 */ u32 mNext;
    /* 0C */

    cTaskID();
    virtual ~cTaskID();

    static cTaskID *GetInstance();
    void Reset();
    void LoadNext();
};
