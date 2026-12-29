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
