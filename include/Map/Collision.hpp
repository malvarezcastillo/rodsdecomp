#pragma once

#include "Graphics/cVecFx32.hpp"

struct Cylinder {
    // CheckTraps copies these 16 bytes together before assigning the height.
    struct {
        /* 00 */ VecFx32 mPosition;
        /* 0C */ fx32 mRadius;
    };
    /* 10 */ fx32 mHeight;
    /* 14 */

    bool Intersects(const Cylinder &other) const;
    void Draw(GXRgb color, bool lit) const;
};

struct BoundingBox {
    /* 00 */ VecFx32 mMin;
    /* 0C */ VecFx32 mMax;
    /* 18 */

    bool ContainsXZ(const VecFx32 &point) const;
    bool OverlapsXZ(const Cylinder &area) const;
    bool OverlapsMovement(const Cylinder &area, const VecFx32 &delta) const;
    bool OverlapsSegmentBounds(const VecFx32 &start, const VecFx32 &end) const;
};

bool PointInTriangleXZ(const VecFx32 &point, const VecFx32 &a, const VecFx32 &b, const VecFx32 &c);
