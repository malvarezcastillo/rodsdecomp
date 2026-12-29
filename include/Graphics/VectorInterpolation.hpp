#pragma once

#include "Graphics/cVecFx32.hpp"

struct VectorInterpolation {
    /* 00 */ cVecFx32 mStart;
    /* 10 */ cVecFx32 mEnd;
    /* 20 */ cVecFx32 mValue;
    /* 30 */ fx32 mTime;
    /* 34 */ fx32 mDuration;
    /* 38 */

    VectorInterpolation();
    void Start(const VecFx32 &end, fx32 duration);
    void Update(fx32 elapsed);
};
