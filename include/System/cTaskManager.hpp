#pragma once

#include "System/cThread.hpp"

class cTaskBase;
class cThread;

class cThreadObj {
public:
    /* 00 (vtable) */
    /* 04 */ u8 mUnk_04[0xC8];
    /* CC */

    virtual ~cThreadObj();
    virtual cThread *vfunc_08(s32 priority, s32 heap, u32 stackSize);
    virtual void vfunc_0C();
    virtual cThread *vfunc_10();
};

class cTaskManager : public cThreadObj {
public:
    /* 0CC */ cTaskBase *mCurrentTask;
    /* 0D0 */ cTaskBase *mNextTask;
    /* 0D4 */ s32 mUnk_D4;
    /* 0D8 */ s32 mUnk_D8;
    /* 0DC */ s32 mUnk_DC;
    /* 0E0 */ s32 mUnk_E0;
    /* 0E4 */ bool mLcdOff;
    /* 0E8 */ u32 mUnk_E8;
    /* 0EC */ cThreadQueue mQueue;
    /* 0F8 */ bool mWaiting;
    /* 0F9 */ bool mResetTicks;
    /* 0FA */ bool mUnk_FA;
    /* 0FC */ u32 mFrameCount;
    /* 100 */ u32 mSampleCount;
    /* 104 */ fx32 mSamples[2];
    /* 10C */ OSTick mTicks[2];
    /* 11C */ s32 mTickCount;
    /* 120 */ u32 mUpdateCount;
    /* 124 */ bool mInputDisabled;
    /* 128 */

    cTaskManager();
    virtual ~cTaskManager();
    static cTaskManager *GetInstance();
    void Start();
    void EndFrame();
    void OnVBlank();
    void WaitVBlank();
    void SwapBuffersAndWaitVBlank();
    void Update();
    void func_0207b760();
    void CheckReset();
    virtual void Run();
    static void InitIrq();
    static bool IsInputDisabled();
};
