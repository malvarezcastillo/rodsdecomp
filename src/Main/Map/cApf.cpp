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

const cApfBin::Block *cApfBin::GetBlock(u32 index) const {
    const Header *header = this->GetHeader();
    if (!header) {
        return NULL;
    }
    return (const Block *) ((const u8 *) header + mBlockOffsets[index]);
}

void cApfBin::GetBlockData(BlockData *out, u32 index) const {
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
            min        = wall.mStart;
            max        = wall.mEnd;
            fx32 t     = FX_Div(-da, db - da);
            fx32 along = sa + FX_MUL(t, sb - sa);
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
                b.x = a.x + FX_MUL(t, b.x - a.x);
                b.z = a.z + FX_MUL(t, b.z - a.z);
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
