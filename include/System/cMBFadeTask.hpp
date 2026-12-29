#pragma once

#include "System/cTaskList.hpp"
#include "types.h"

class cMBFadeTask : public cTask {
public:
    /* 10 */ int mScreen;
    /* 14 */ int mMode;
    /* 18 */ u16 mDuration;
    /* 1A */ u16 mFrame;
    /* 1C */

    cMBFadeTask(int screen) :
        mScreen(screen) {}
    void Start(int mode, u16 duration);
    virtual bool Update();
};

class BrightnessFade {
public:
    /* 00 */ cMBFadeTask mMain;
    /* 1C */ cMBFadeTask mSub;
    /* 38 */ int mMainTarget;
    /* 3C */ int mSubTarget;
    /* 40 */ cTaskList mTasks;
    /* 58 */ bool mActive;
    /* 5C */

    BrightnessFade();
    static BrightnessFade *GetInstance();
    void FadeIn(bool main, bool sub, u16 duration);
    void FadeOut(bool main, bool sub, bool white, u16 duration);
};
