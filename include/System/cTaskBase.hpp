#pragma once

#include "System/cTaskList.hpp"
#include "types.h"

class cTaskBase {
public:
    /* 00 (vtable) */
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0C */ bool mUnk_0C;
    /* 10 */ cTaskList mTasks;
    /* 28 */

    cTaskBase();
    virtual ~cTaskBase();

    virtual void UpdateTasks();
    virtual void WaitVBlank(int count);
    virtual int vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual int vfunc_1C();
    virtual void vfunc_20();
    virtual u32 vfunc_24();
};
