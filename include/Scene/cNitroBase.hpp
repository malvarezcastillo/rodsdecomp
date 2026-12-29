#pragma once

#include "System/cTaskBase.hpp"

class cNitroBase : public cTaskBase {
public:
    /* 28 */ bool mUnk_28;
    /* 2C */

    cNitroBase();
    virtual void vfunc_28();
    virtual void vfunc_2C();
    virtual bool vfunc_30() const;
    virtual void Sleep();
};
