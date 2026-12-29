#pragma once

#include "Map/Collision.hpp"
#include "System/cBuffer.hpp"

class cApfBin {
public:
    struct Header {
        /* 00 */ u32 mUnk_00;
        /* 04 */ u16 mVertexCount;
        /* 06 */ u16 mUnk_06;
        /* 08 */ u16 mUnk_08;
        /* 0A */ u16 mBlockCount;
        /* 0C */ u32 mVertices;
        /* 10 */ u32 mNormals;
        /* 14 */ u32 mPlanes;
        /* 18 */ u32 mBlocks;
        /* 1C */
    };
    struct Block {
        /* 00 */ BoundingBox mBounds;
        /* 18 */ u16 mWallCount;
        /* 1A */ u16 mFloorCount;
        /* 1C */ u8 mUnk_1C[4];
        /* 20 */
    };
    struct Plane {
        /* 00 */ u16 mNormal;
        /* 04 */ fx32 mOffset;
        /* 08 */
    };
    struct PlaneData {
        /* 00 */ const VecFx16 *mNormal;
        /* 04 */ fx32 mOffset;
        /* 08 */
    };
    struct Wall {
        /* 00 */ u8 mUnk_00[6];
        /* 06 */ u16 mPlane;
        /* 08 */ u8 mUnk_08[8];
        /* 10 */ fx32 mDistance;
        /* 14 */ fx32 mStart;
        /* 18 */ fx32 mUnk_18;
        /* 1C */ fx32 mEnd;
        /* 20 */ fx32 mUnk_20;
        /* 24 */
    };
    struct Floor {
        /* 00 */ u16 mVertices[3];
        /* 06 */ u16 mPlane;
        /* 08 */ fx32 mMinX;
        /* 0C */ fx32 mMaxX;
        /* 10 */ fx32 mMinZ;
        /* 14 */ fx32 mMaxZ;
        /* 18 */ u8 mUnk_18[3];
        /* 1B */ u8 mSurface;
        /* 1C */
    };
    struct BlockData {
        /* 00 */ const Wall *mWalls;
        /* 04 */ const Floor *mFloors;
        /* 08 */ const void *mUnk_08;
        /* 0C */
    };
    struct WallHit {
        /* 00 */ fx32 mLength;
        /* 04 */ fx32 mFraction;
        /* 08 */ fx32 mDistance;
        /* 0C */ fx32 mX;
        /* 10 */ fx32 mZ;
        /* 14 */ VecFx16 mNormal;
        /* 1C */
    };
    struct Ground {
        /* 00 */ fx32 mHeight;
        /* 04 */ VecFx16 mNormal;
        /* 0A */ u8 mSurface;
        /* 0C */
    };

    /* 00 (vtable) */
    /* 04 */ const Header *mHeader;
    /* 08 */ const VecFx32 *mVertices;
    /* 0C */ const VecFx16 *mNormals;
    /* 10 */ const Plane *mPlanes;
    /* 14 */ const u32 *mBlockOffsets;
    /* 18 */

    cApfBin();
    virtual ~cApfBin();
    void SetData(const void *data);
    bool IsLoaded() const;
    const Header *GetHeader() const;
    const VecFx32 *GetVertex(u32 index) const;
    const Block *GetBlock(u32 index) const;
    void GetBlockData(BlockData *out, u32 index) const;
    void GetPlane(PlaneData *out, u32 index) const;
    bool ResolveMovement(VecFx32 *out, const Cylinder &area, const VecFx32 &delta) const;
    bool IntersectWalls(WallHit *out, const VecFx32 &start, const VecFx32 &end) const;
    bool GetGround(Ground *out, const VecFx32 &position) const;
    bool GetGround(Ground *out, const Cylinder &area) const;
};

class cApf : public cApfBin {
public:
    /* 18 */ cBuffer mBuffer;
    /* 24 */

    cApf();
    virtual ~cApf();
    bool Load(const char *path);
    void Free();
};
