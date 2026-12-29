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
    cVecFx32 &RotateX(u16 angle);
    cVecFx32 &RotateY(u16 angle);
    cVecFx32 &Normalize();
};

VecFx32 operator+(const VecFx32 &lhs, const VecFx32 &rhs);
VecFx32 operator-(const VecFx32 &lhs, const VecFx32 &rhs);
VecFx32 operator*(const VecFx32 &value, fx32 scale);
bool operator==(const VecFx32 &lhs, const VecFx32 &rhs);

void RotateX(VecFx32 &out, fx32 x, fx32 y, fx32 z, u16 angle);
void RotateY(VecFx16 &out, fx16 x, fx16 y, fx16 z, u16 angle);
void RotateY(VecFx32 &out, fx32 x, fx32 y, fx32 z, u16 angle);

// Round to the nearest eighth of a turn, breaking ties towards the lower angle.
inline int RoundDirection(int angle) {
    u16 direction = (angle + 0xFFF) & ~0x1FFF;
    // Fake match: returning direction directly removes a second pair of narrowing shifts in both callers.
    return direction & 0xFFFF;
}
