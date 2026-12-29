#pragma once

#include "types.h"

class cTaskBase;

class cTaskManager {
public:
    /* 000 */ u8 mUnk_00[0xCC];
    /* 0CC */ cTaskBase *mCurrentTask;
    /* 0D0 */ cTaskBase *mNextTask;
    /* 0D4 */ u8 mUnk_D4[0x28];
    /* 0FC */ u32 mFrameCount;
    /* 100 */ u8 mUnk_100[0x28];
    /* 128 */

    static cTaskManager *GetInstance();
};
