#pragma once

#include "System/cThread.hpp"

class cTaskBase;

class cTaskManager : public cThreadObj {
public:
    /* 0CC */ cTaskBase *mCurrentTask;
    /* 0D0 */ cTaskBase *mNextTask;
    /* 0D4 */ s32 mStarted;
    /* 0D8 */ s32 mTaskUpdated;
    /* 0DC */ s32 mResetLocks;
    /* 0E0 */ s32 mSleepLocks;
    /* 0E4 */ bool mLcdOff;
    /* 0E8 */ u32 mUnk_E8;
    /* 0EC */ cThreadQueue mQueue;
    /* 0F8 */ bool mWaiting;
    /* 0F9 */ bool mResetTicks;
    /* 0FA */ bool mHalfFrameRate;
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
    void Draw();
    void CheckReset();
    virtual void Run();
    static void InitIrq();
    static bool IsInputDisabled();
};
