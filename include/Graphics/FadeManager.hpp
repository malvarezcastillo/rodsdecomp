#pragma once

#include "System/cMBFadeTask.hpp"

class FadeManager {
public:
    /* 00 */ cMBFadeTask mMain;
    /* 1C */ cMBFadeTask mSub;
    /* 38 */ int mMainTarget;
    /* 3C */ int mSubTarget;
    /* 40 */ cTaskList mTasks;
    /* 58 */ bool mFading;
    /* 5C */

    FadeManager();
    static FadeManager *GetInstance();
    void FadeIn(bool main, bool sub, u16 duration);
    void FadeOut(bool main, bool sub, bool white, u16 duration);
    bool IsFaded() const;
    void Update();
    void ApplyTargets();
};
