#include "Map/Collision.hpp"

bool BoundingBox::ContainsXZ(const VecFx32 &point) const {
    if (mMin.x > point.x || point.x > mMax.x) {
        return false;
    }
    if (mMin.z > point.z || point.z > mMax.z) {
        return false;
    }
    return true;
}

bool BoundingBox::OverlapsXZ(const Cylinder &area) const {
    if (mMin.x > area.mPosition.x + area.mRadius || area.mPosition.x - area.mRadius > mMax.x) {
        return false;
    }
    if (mMin.z > area.mPosition.z + area.mRadius || area.mPosition.z - area.mRadius > mMax.z) {
        return false;
    }
    return true;
}

static inline bool OverlapsMovementAxis(const fx32 &min, const fx32 &max, fx32 center, fx32 radius, fx32 delta) {
    fx32 low, high;
    if (delta < 0) {
        low  = delta + (center - radius);
        high = center + radius;
    } else {
        low  = center - radius;
        high = delta + (center + radius);
    }
    return !(min > high || low > max);
}

bool BoundingBox::OverlapsMovement(const Cylinder &area, const VecFx32 &delta) const {
    const VecFx32 &p = area.mPosition;
    fx32 radius      = area.mRadius;
    fx32 height      = area.mHeight;
    if (!OverlapsMovementAxis(mMin.x, mMax.x, p.x, radius, delta.x)) {
        return false;
    }
    fx32 low, high;
    if (delta.y < 0) {
        low  = delta.y + (p.y - height);
        high = p.y + height;
    } else {
        low  = p.y - height;
        high = delta.y + (p.y + height);
    }
    if (mMin.y > high || low > mMax.y) {
        return false;
    }
    if (!OverlapsMovementAxis(mMin.z, mMax.z, p.z, radius, delta.z)) {
        return false;
    }
    return true;
}

static inline bool OverlapsSegmentAxis(const fx32 &min, const fx32 &max, fx32 b, fx32 a) {
    fx32 high, low;
    if (b - a < 0) {
        low  = b;
        high = a;
    } else {
        low  = a;
        high = b;
    }
    return !(min > high || low > max);
}

bool BoundingBox::OverlapsSegmentBounds(const VecFx32 &start, const VecFx32 &end) const {
    if (!OverlapsSegmentAxis(mMin.x, mMax.x, end.x, start.x)) {
        return false;
    }
    if (!OverlapsSegmentAxis(mMin.y, mMax.y, end.y, start.y)) {
        return false;
    }
    if (!OverlapsSegmentAxis(mMin.z, mMax.z, end.z, start.z)) {
        return false;
    }
    return true;
}

static inline bool InsideEdge(fx32 x, fx32 z, fx32 ax, fx32 az, fx32 bx, fx32 bz) {
    return (s64) (bz - az) * (x - ax) - (s64) (bx - ax) * (z - az) >= 0;
}

static bool PointInTriangle(fx32 x, fx32 z, fx32 ax, fx32 az, fx32 bx, fx32 bz, fx32 cx, fx32 cz) {
    bool first  = InsideEdge(x, z, bx, bz, cx, cz);
    bool second = InsideEdge(x, z, cx, cz, ax, az);
    bool third  = InsideEdge(x, z, ax, az, bx, bz);
    return third && first && second;
}

static bool PointInTriangleXZ(fx32 x, fx32 z, const VecFx32 &a, const VecFx32 &b, const VecFx32 &c) {
    return PointInTriangle(x, z, a.x, a.z, b.x, b.z, c.x, c.z);
}

bool PointInTriangleXZ(const VecFx32 &point, const VecFx32 &a, const VecFx32 &b, const VecFx32 &c) {
    return PointInTriangleXZ(point.x, point.z, a, b, c);
}
