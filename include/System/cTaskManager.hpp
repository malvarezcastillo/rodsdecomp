#pragma once

#include "types.h"

class cTaskBase;

class cTaskManager {
public:
    /* 000 */ u8 mUnk_00[0xCC];
    /* 0CC */ cTaskBase *mCurrentTask;
    /* 0D0 */ cTaskBase *mNextTask;
    /* 0D4 */ s32 mUnk_D4;
    /* 0D8 */ s32 mUnk_D8;
    /* 0DC */ u8 mUnk_DC[0x1E];
    /* 0FA */ bool mUnk_FA;
    /* 0FC */ u32 mFrameCount;
    /* 100 */ u8 mUnk_100[0x28];
    /* 128 */

    static cTaskManager *GetInstance();
    void WaitVBlank();
    void SwapBuffersAndWaitVBlank();
};
