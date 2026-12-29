#include "Map/cApf.hpp"

cApfBin::cApfBin() {
    mHeader       = NULL;
    mVertices     = NULL;
    mNormals      = NULL;
    mPlanes       = NULL;
    mBlockOffsets = NULL;
}

cApfBin::~cApfBin() {}

void cApfBin::SetData(const void *data) {
    if (data) {
        const u8 *base       = static_cast<const u8 *>(data);
        const Header *header = static_cast<const Header *>(data);
        mHeader              = header;
        mVertices            = (const VecFx32 *) (base + header->mVertices);
        mNormals             = (const VecFx16 *) (base + header->mNormals);
        mPlanes              = (const Plane *) (base + header->mPlanes);
        mBlockOffsets        = (const u32 *) (base + header->mBlocks);
    } else {
        mHeader       = NULL;
        mVertices     = NULL;
        mNormals      = NULL;
        mPlanes       = NULL;
        mBlockOffsets = NULL;
    }
}

bool cApfBin::IsLoaded() const {
    return mHeader != NULL;
}

const cApfBin::Header *cApfBin::GetHeader() const {
    return mHeader;
}

const VecFx32 *cApfBin::GetVertex(u32 index) const {
    const Header *header = this->GetHeader();
    if (header && index < header->mVertexCount) {
        return mVertices + index;
    }
    return NULL;
}

const cApfBin::Block *cApfBin::GetBlock(u16 index) const {
    const Header *header = this->GetHeader();
    if (!header) {
        return NULL;
    }
    return (const Block *) ((const u8 *) header + mBlockOffsets[index]);
}

void cApfBin::GetBlockData(BlockData *out, u16 index) const {
    const Block *block = this->GetBlock(index);
    out->mWalls        = (const Wall *) (block + 1);
    out->mFloors       = (const Floor *) (out->mWalls + block->mWallCount);
    out->mUnk_08       = out->mFloors + block->mFloorCount;
}

void cApfBin::GetPlane(PlaneData *out, u32 index) const {
    const Plane &plane = mPlanes[index];
    out->mNormal       = mNormals + plane.mNormal;
    out->mOffset       = plane.mOffset;
}

static inline fx32 LengthXZ(fx32 x, fx32 z) {
    CP_SetSqrt64((s64) x * x + (s64) z * z);
    return CP_GetSqrtResult32();
}

// Start the edge length calculation while computing the signed area.
static inline fx32 WallEdgeCross(fx32 ax, fx32 ay, fx32 bx, fx32 by, fx32 along, fx32 height) {
    fx32 dx = bx - ax;
    fx32 dy = by - ay;
    CP_SetSqrt64((s64) dx * dx + (s64) dy * dy);
    fx32 cross = FX_MUL(dx, height - ay) - FX_MUL(dy, along - ax);
    return cross;
}

bool cApfBin::ResolveMovement(VecFx32 *out, const Cylinder &area, const VecFx32 &delta) const {
    if (!this->IsLoaded()) {
        return false;
    }
    VecFx32 movement = delta;
    bool hit;
    fx32 y;
    fx32 height;
    s64 radiusSq;
    fx32 radius          = area.mRadius;
    radiusSq             = (s64) radius * radius;
    fx32 x               = area.mPosition.x;
    y                    = area.mPosition.y;
    fx32 z               = area.mPosition.z;
    height               = area.mHeight;
    hit                  = false;
    const Header *header = this->GetHeader();
    for (u16 i = 0; i < header->mBlockCount; ++i) {
        const Block *block = this->GetBlock(i);
        if (!block->mWallCount || !block->mBounds.OverlapsMovement(area, movement)) {
            continue;
        }
        BlockData data;
        this->GetBlockData(&data, i);
        for (u16 j = 0; j < block->mWallCount; ++j) {
            const Wall &wall = data.mWalls[j];
            PlaneData plane;
            this->GetPlane(&plane, wall.mPlane);
            // Work in the wall plane, measuring distance along the normal and along the wall.
            fx32 nx            = plane.mNormal->x;
            fx32 nz            = plane.mNormal->z;
            fx32 distance      = wall.mDistance;
            fx32 endX          = x + movement.x;
            fx32 endZ          = z + movement.z;
            fx32 endDistance   = FX_MUL(endX, nx) + FX_MUL(endZ, nz) - distance;
            fx32 startDistance = FX_MUL(x, nx) + FX_MUL(z, nz) - distance;
            if (endDistance - startDistance >= 0 || endDistance <= -radius || radius <= endDistance) {
                continue;
            }
            fx32 min   = wall.mAlong[0];
            fx32 max   = wall.mAlong[2];
            fx32 along = FX_MUL(endX, nz) - FX_MUL(endZ, nx);
            fx32 left  = along - radius;
            fx32 right = along + radius;
            if (right <= min || max <= left) {
                continue;
            }
            fx32 bottom = y + movement.y;
            fx32 top    = bottom + height;
            fx32 minY   = wall.mMinY;
            fx32 maxY   = wall.mMaxY;
            if (top <= minY || maxY <= bottom) {
                continue;
            }
            fx32 ax = wall.mAlong[wall.mOrder[0]];
            fx32 ay = mVertices[wall.mVertices[0]].y;
            fx32 bx = wall.mAlong[wall.mOrder[1]];
            fx32 by = mVertices[wall.mVertices[1]].y;
            fx32 cx = wall.mAlong[wall.mOrder[2]];
            fx32 cy = mVertices[wall.mVertices[2]].y;
            if (bottom >= minY) {
                if (bx - ax < 0) {
                    fx32 cross = WallEdgeCross(ax, ay, bx, by, along, bottom + radius);
                    if (cross < 0) {
                        fx32 length = CP_GetSqrtResult32();
                        if (-cross >= FX_MUL(length, radius)) {
                            continue;
                        }
                    }
                }
                if (cx - bx < 0) {
                    fx32 cross = WallEdgeCross(bx, by, cx, cy, along, bottom + radius);
                    if (cross < 0) {
                        fx32 length = CP_GetSqrtResult32();
                        if (-cross >= FX_MUL(length, radius)) {
                            continue;
                        }
                    }
                }
                if (ax - cx < 0) {
                    fx32 cross = WallEdgeCross(cx, cy, ax, ay, along, bottom + radius);
                    if (cross < 0) {
                        fx32 length = CP_GetSqrtResult32();
                        if (-cross >= FX_MUL(length, radius)) {
                            continue;
                        }
                    }
                }
            } else if (top <= maxY) {
                if (bx - ax > 0) {
                    fx32 cross = WallEdgeCross(ax, ay, bx, by, along, top - radius);
                    if (cross < 0) {
                        fx32 length = CP_GetSqrtResult32();
                        if (-cross >= FX_MUL(length, radius)) {
                            continue;
                        }
                    }
                }
                if (cx - bx > 0) {
                    fx32 cross = WallEdgeCross(bx, by, cx, cy, along, top - radius);
                    if (cross < 0) {
                        fx32 length = CP_GetSqrtResult32();
                        if (-cross >= FX_MUL(length, radius)) {
                            continue;
                        }
                    }
                }
                if (ax - cx > 0) {
                    fx32 cross = WallEdgeCross(cx, cy, ax, ay, along, top - radius);
                    if (cross < 0) {
                        fx32 length = CP_GetSqrtResult32();
                        if (-cross >= FX_MUL(length, radius)) {
                            continue;
                        }
                    }
                }
            }
            // At either end, project onto a circle about the endpoint.
            fx32 normal;
            if (min <= along && along <= max) {
                normal = radius;
            } else if (along < min) {
                fx32 diff   = min - along;
                s64 squared = (s64) diff * diff + (s64) endDistance * endDistance;
                if (squared > radiusSq) {
                    continue;
                }
                CP_SetSqrt64(squared);
                fx64c scale = FX_DivFx64c(radius, CP_GetSqrtResult32());
                along       = min - FX_MUL32x64C(diff, scale);
                normal      = FX_MUL32x64C(endDistance, scale);
            } else {
                fx32 diff   = along - max;
                s64 squared = (s64) diff * diff + (s64) endDistance * endDistance;
                if (squared > radiusSq) {
                    continue;
                }
                CP_SetSqrt64(squared);
                fx64c scale = FX_DivFx64c(radius, CP_GetSqrtResult32());
                along       = max + FX_MUL32x64C(diff, scale);
                normal      = FX_MUL32x64C(endDistance, scale);
            }
            normal += distance;
            hit        = true;
            movement.x = FX_MUL(along, nz) + FX_MUL(normal, nx) - x;
            movement.z = FX_MUL(along, -nx) + FX_MUL(normal, nz) - z;
        }
    }
    if (hit) {
        out->x = movement.x;
        out->y = movement.y;
        out->z = movement.z;
    }
    return hit;
}

static inline fx32 Interpolate(fx32 first, fx32 last, fx32 t) {
    fx32 delta = last - first;
    return first + FX_MUL(delta, t);
}

bool cApfBin::IntersectWalls(WallHit *out, const VecFx32 &start, const VecFx32 &end) const {
    if (!this->IsLoaded()) {
        return false;
    }
    if (start.x == end.x && start.z == end.z) {
        return false;
    }
    VecFx32 a            = start;
    VecFx32 b            = end;
    fx32 dx              = b.x - a.x;
    fx32 dz              = b.z - a.z;
    fx32 length          = LengthXZ(dx, dz);
    fx32 nearest         = length;
    const Header *header = this->GetHeader();
    u16 i;
    const Block *block;
    fx32 min;
    fx32 max;
    fx32 fraction;
    fx32 hitAlong;
    fx32 hitDistance;
    const VecFx16 *hitNormal;
    u16 j;
    for (i = 0; i < header->mBlockCount; i++) {
        block = this->GetBlock(i);
        if (!block->mWallCount || !block->mBounds.OverlapsSegmentBounds(a, b)) {
            continue;
        }
        BlockData data;
        this->GetBlockData(&data, i);
        for (j = 0; j < block->mWallCount; j++) {
            const Wall &wall = data.mWalls[j];
            PlaneData plane;
            this->GetPlane(&plane, wall.mPlane);
            fx32 nx = plane.mNormal->x;
            fx32 nz = plane.mNormal->z;
            fx32 da = FX_MUL(a.x, nx) + FX_MUL(a.z, nz) - wall.mDistance;
            fx32 db = FX_MUL(b.x, nx) + FX_MUL(b.z, nz) - wall.mDistance;
            if (da <= 0 || db > 0) {
                continue;
            }
            fx32 sa    = FX_MUL(a.x, nz) - FX_MUL(a.z, nx);
            fx32 sb    = FX_MUL(b.x, nz) - FX_MUL(b.z, nx);
            min        = wall.mAlong[0];
            max        = wall.mAlong[2];
            fx32 t     = FX_Div(-da, db - da);
            fx32 along = Interpolate(sa, sb, t);
            if (along < min || max < along) {
                continue;
            }
            fx32 distance = LengthXZ(along - sa, da);
            if (distance < nearest) {
                nearest = distance;
                if (out) {
                    hitAlong    = along;
                    fraction    = t;
                    hitDistance = wall.mDistance;
                    hitNormal   = plane.mNormal;
                }
                b.x = Interpolate(a.x, b.x, t);
                b.z = Interpolate(a.z, b.z, t);
            }
        }
    }
    if (nearest < length) {
        if (out) {
            fx32 nx        = hitNormal->x;
            fx32 nz        = hitNormal->z;
            out->mLength   = length;
            out->mFraction = fraction;
            out->mDistance = nearest;
            out->mX        = FX_MUL(hitAlong, nz) + FX_MUL(hitDistance, nx);
            out->mZ        = FX_MUL(hitAlong, -nx) + FX_MUL(hitDistance, nz);
            out->mNormal   = *hitNormal;
        }
        return true;
    }
    return false;
}

bool cApfBin::GetGround(Ground *out, const VecFx32 &position) const {
    if (!this->IsLoaded()) {
        return false;
    }
    u16 i;
    u16 j;
    bool hit = false;
    // The test below uses the previous best height to decide when to stop accepting new floors.
    const VecFx16 *normal = NULL;
    u8 surface            = 0;
    fx32 limit            = position.y;
    fx32 best             = FX32_MIN;
    const Header *header  = this->GetHeader();
    for (i = 0; i < header->mBlockCount; i++) {
        const Block *block = this->GetBlock(i);
        if (!block->mBounds.ContainsXZ(position)) {
            continue;
        }
        BlockData data;
        this->GetBlockData(&data, i);
        const Floor *floor = data.mFloors;
        for (j = 0; j < block->mFloorCount; floor++, j++) {
            const Plane &plane = mPlanes[floor->mPlane];
            if (!PointInTriangleXZ(position, mVertices[floor->mVertices[0]], mVertices[floor->mVertices[1]],
                                   mVertices[floor->mVertices[2]])) {
                continue;
            }
            const VecFx16 *n = mNormals + plane.mNormal;
            fx32 height;
            if (n->y == FX16_ONE) {
                height = -plane.mOffset;
            } else {
                height = FX_Div(-(plane.mOffset + (FX_MUL(n->x, position.x) + FX_MUL(n->z, position.z))), n->y);
            }
            if (height > best && best < limit) {
                best    = height;
                hit     = true;
                normal  = n;
                surface = floor->mSurface;
            }
        }
    }
    if (hit) {
        out->mHeight  = best;
        out->mNormal  = *normal;
        out->mSurface = surface;
    }
    return hit;
}

static inline bool InsideFloorEdge(fx32 x, fx32 z, const VecFx32 &origin, fx32 dx, fx32 dz) {
    return (s64) dz * (x - origin.x) - (s64) dx * (z - origin.z) >= 0;
}

static inline bool WithinRadius(fx32 x, fx32 z, const VecFx32 &v, s64 radiusSq) {
    fx32 dx = x - v.x;
    fx32 dz = z - v.z;
    return (s64) dx * dx + (s64) dz * dz < radiusSq;
}

static inline void FloorEdgeHeight(const VecFx32 &a, const VecFx32 &b, fx32 dx, fx32 dz, const u8 *flags, int first,
                                   int second, fx32 x, fx32 z, fx32 radius, s64 radiusSq, fx32 limit, fx32 &height) {
    s64 edgeSq;
    s64 det;
    s64 dzSq;
    fx32 px   = x - a.x;
    fx32 pz   = z - a.z;
    s64 dxSq  = (s64) dx * dx;
    dzSq      = (s64) dz * dz;
    s64 cross = (s64) dx * pz - (s64) dz * px;

    // Project the cylinder onto the edge in XZ. A nonpositive discriminant misses the edge.
    det = radiusSq * (dxSq + dzSq) - cross * cross;
    if (det > 0) {
        fx32 dy = b.y - a.y;
        if (flags[first] && flags[second]) {
            if (!dy) {
                height = a.y;
                return;
            }
            // Cross the 3D edge with the horizontal perpendicular (dz, 0, -dx).
            s64 radiusTerm;
            s64 nx = (s64) -dx * dy;
            s64 ny = (s64) (b.x - a.x) * dx + (s64) (b.z - a.z) * dz;
            s64 nz = (s64) -dz * dy;
            CP_SetSqrt64(nx * nx + ny * ny + nz * nz);
            s64 plane = nx * (x - a.x) + nz * (z - a.z);
            plane -= ny * a.y;
            radiusTerm = (s64) radius * (nx * nx + nz * nz);
            s64 norm   = CP_GetSqrtResult32();
            CP_SetDiv64_64(norm * plane - radiusTerm, -ny * norm);
            height = CP_GetDivResult32();
        } else {
            edgeSq = dxSq + (s64) dy * dy + dzSq;
            // The hardware square root takes a 64-bit operand. Restore the shift below.
            CP_SetSqrt64((det >> 8) * (edgeSq >> 8));
            s64 dot  = (s64) dx * px + (s64) dz * pz;
            s64 rise = dy * dot;
            rise += (s64) CP_GetSqrtResult32() << 8;
            CP_SetDiv64_64(rise, dxSq + dzSq);
            fx32 h    = CP_GetDivResult32();
            s64 along = dot + (s64) h * dy;
            if (0 < along && along < edgeSq && h < limit) {
                height = h + a.y - radius;
            }
        }
    }
}

bool cApfBin::GetGround(Ground *out, const Cylinder &area) const {
    if (!this->IsLoaded()) {
        return false;
    }
    u16 i;
    u16 j;
    // The ground query reduces the cylinder radius by 58 fixed-point units.
    fx32 radius           = area.mRadius - 0x3a;
    bool hit              = false;
    fx32 best             = FX32_MIN;
    const VecFx16 *normal = NULL;
    u8 surface            = 0;
    fx32 limit            = area.mPosition.y + area.mHeight;
    fx32 x                = area.mPosition.x;
    fx32 z                = area.mPosition.z;
    s64 radiusSq          = (s64) radius * radius;
    fx32 minX             = x - radius;
    fx32 maxX             = x + radius;
    fx32 minZ             = z - radius;
    fx32 maxZ             = z + radius;
    const Header *header  = this->GetHeader();
    for (i = 0; i < header->mBlockCount; ++i) {
        const Block *block = this->GetBlock(i);
        if (!block->mBounds.OverlapsXZ(area)) {
            continue;
        }
        BlockData data;
        this->GetBlockData(&data, i);
        for (j = 0; j < block->mFloorCount; ++j) {
            const Floor *floor = &data.mFloors[j];
            if (maxX < floor->mMinX || floor->mMaxX < minX || maxZ < floor->mMinZ || floor->mMaxZ < minZ) {
                continue;
            }
            const Plane &plane = mPlanes[floor->mPlane];
            const VecFx16 *n   = mNormals + plane.mNormal;
            fx32 px            = x - FX_MUL(radius, n->x);
            fx32 pz            = z - FX_MUL(radius, n->z);
            const VecFx32 &a   = mVertices[floor->mVertices[0]];
            const VecFx32 &b   = mVertices[floor->mVertices[1]];
            const VecFx32 &c   = mVertices[floor->mVertices[2]];
            fx32 abX           = b.x - a.x;
            fx32 abZ           = b.z - a.z;
            // The three half-plane tests select the face, one vertex, or one edge.
            bool ab  = InsideFloorEdge(px, pz, a, abX, abZ);
            fx32 bcX = c.x - b.x;
            fx32 bcZ = c.z - b.z;
            bool bc  = InsideFloorEdge(px, pz, b, bcX, bcZ);
            fx32 caX = a.x - c.x;
            fx32 caZ = a.z - c.z;
            bool ca  = InsideFloorEdge(px, pz, c, caX, caZ);
            fx32 height;
            if (ab && bc && ca) {
                height = FX_Div(-(plane.mOffset + (FX_MUL(n->x, px) + FX_MUL(n->z, pz))), n->y);
            } else {
                height = best;
                if (!ab && bc && !ca) {
                    if (WithinRadius(x, z, a, radiusSq)) {
                        height = a.y;
                    }
                } else if (!ab && !bc && ca) {
                    if (WithinRadius(x, z, b, radiusSq)) {
                        height = b.y;
                    }
                } else if (ab && !bc && !ca) {
                    if (WithinRadius(x, z, c, radiusSq)) {
                        height = c.y;
                    }
                } else if (!ab && bc && ca) {
                    FloorEdgeHeight(a, b, abX, abZ, floor->mVertexFlags, 0, 1, x, z, radius, radiusSq, limit, height);
                } else if (ab && !bc && ca) {
                    FloorEdgeHeight(b, c, bcX, bcZ, floor->mVertexFlags, 1, 2, x, z, radius, radiusSq, limit, height);
                } else if (ab && bc && !ca) {
                    FloorEdgeHeight(c, a, caX, caZ, floor->mVertexFlags, 2, 0, x, z, radius, radiusSq, limit, height);
                }
            }
            if (height > best && height < limit) {
                best    = height;
                normal  = n;
                surface = floor->mSurface;
                hit     = true;
            }
        }
    }
    if (hit) {
        out->mHeight  = best;
        out->mNormal  = *normal;
        out->mSurface = surface;
    }
    return hit;
}

cApf::cApf() {}

cApf::~cApf() {}

bool cApf::Load(const char *path) {
    if (!mBuffer.Load(path)) {
        return false;
    }
    this->SetData(mBuffer.mData);
    return true;
}

void cApf::Free() {
    this->SetData(NULL);
    mBuffer.Free();
}
