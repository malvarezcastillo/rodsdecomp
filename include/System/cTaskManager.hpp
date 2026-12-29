#pragma once

#include "types.h"

class cTaskBase;

class cThreadObj {
public:
    /* 00 (vtable) */
    /* 04 */ u8 mUnk_04[0xC8];
    /* CC */

    virtual ~cThreadObj();
};

class cTaskManager : public cThreadObj {
public:
    /* 0CC */ cTaskBase *mCurrentTask;
    /* 0D0 */ cTaskBase *mNextTask;
    /* 0D4 */ s32 mUnk_D4;
    /* 0D8 */ s32 mUnk_D8;
    /* 0DC */ s32 mUnk_DC;
    /* 0E0 */ s32 mUnk_E0;
    /* 0E4 */ u8 mUnk_E4[0x16];
    /* 0FA */ bool mUnk_FA;
    /* 0FC */ u32 mFrameCount;
    /* 100 */ u8 mUnk_100[0x28];
    /* 128 */

    virtual ~cTaskManager();
    static cTaskManager *GetInstance();
    static bool IsInputDisabled();
    void WaitVBlank();
    void SwapBuffersAndWaitVBlank();
};
