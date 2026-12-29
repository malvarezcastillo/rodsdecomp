#pragma once

#include "System/Nitro.hpp"

class cVecFx32 : public VecFx32 {
public:
    /* 00 (vtable) */
    /* 04 (VecFx32) */
    /* 10 */

    cVecFx32();
    explicit cVecFx32(fx32 value);
    cVecFx32(fx32 x, fx32 y, fx32 z);
    cVecFx32(const VecFx32 &value);
    virtual ~cVecFx32();

    cVecFx32 &Set(fx32 value);
    cVecFx32 &Set(fx32 x, fx32 y, fx32 z);
    cVecFx32 &Set(const VecFx32 &value);
    cVecFx32 &Add(fx32 x, fx32 y, fx32 z);
    cVecFx32 &Add(const VecFx32 &value);
    cVecFx32 &Subtract(fx32 x, fx32 y, fx32 z);
    cVecFx32 &Subtract(const VecFx32 &value);
    cVecFx32 &operator*=(fx32 scale);
    cVecFx32 &operator/=(fx32 scale);
};
