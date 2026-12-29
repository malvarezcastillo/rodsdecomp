#include "Graphics/VectorInterpolation.hpp"

VectorInterpolation::VectorInterpolation() {
    mTime = mDuration = 0;
}

void VectorInterpolation::Start(const VecFx32 &end, fx32 duration) {
    mStart = mValue;
    mEnd.Set(end);
    mTime = 0;
    if (duration > 0) {
        mDuration = duration;
    } else {
        mDuration = 0;
        mValue.Set(end);
    }
}

void VectorInterpolation::Update(fx32 elapsed) {
    mTime += elapsed;
    if (mTime < mDuration) {
        cVecFx32 delta(mEnd - mStart);
        fx32 t = FX_Div(mTime, mDuration);
        VEC_MultAdd(t, &delta, &mStart, &mValue);
    } else {
        mTime  = mDuration;
        mValue = mEnd;
    }
}
