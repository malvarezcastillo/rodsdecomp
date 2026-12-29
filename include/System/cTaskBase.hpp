#pragma once

#include "System/cTaskList.hpp"
#include "types.h"

class cTaskBase {
public:
    /* 00 (vtable) */
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mRunning;
    /* 0C */ bool mUnk_0C;
    /* 10 */ cTaskList mTasks;
    /* 28 */

    cTaskBase();
    virtual ~cTaskBase();

    virtual void UpdateTasks();
    virtual void WaitVBlank(int count);
    virtual int Init();
    virtual void Update();
    virtual void Draw();
    virtual int Exit();
    virtual void vfunc_20();
    virtual u32 Execute();
};
