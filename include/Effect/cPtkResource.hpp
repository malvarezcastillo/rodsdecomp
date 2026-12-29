#pragma once

#include "Graphics/cNitroTexture.hpp"
#include "System/FileIdTable.hpp"
#include "System/cResourceManager.hpp"
#include "Text/cStrTbl.hpp"

#include <nnsys/gfd.h>

class cPtkTgaResource : public cResource {
public:
    /* 08 */ cPtkTgaResource *mNext;
    /* 0C */ cNitroTexture mTexture;
    /* 38 */ NNSGfdTexKey mTexKey;
    /* 3C */ NNSGfdPlttKey mPlttKey;
    /* 40 */

    cPtkTgaResource();
    virtual ~cPtkTgaResource();
    virtual bool Load(const char *name, const void *params);
    virtual bool Load(const FSFileID *id, const void *params);
    virtual void Unload();
    void Upload();

private:
    inline void AllocateVram();
};

class cPtkTgaResourceManager : public cResourceManager {
public:
    /* 04 */ cPtkTgaResource *mResources;
    /* 08 */ cStrTbl mNames;
    /* 18 */ FileIdTable mFiles;
    /* 24 */ cPtkTgaResource *mPending;
    /* 28 */

    cPtkTgaResourceManager();
    virtual ~cPtkTgaResourceManager();
    void QueueUpload(cPtkTgaResource *resource);
    virtual void Init();
    virtual void Destroy();
    virtual cResource *GetResource(u32 index);
    virtual const cResource *GetResource(u32 index) const;
    virtual bool Load(cResource *resource, u32 index);
    virtual void Unload(cResource *resource, u32 index);
    virtual u32 GetCount() const;
    void UploadTextures(bool beginEnd);
    void ClearPending(bool freeTextures);
    const cPtkTgaResource *GetTexture(u32 index) const;
};

class cPtkResource : public cResource {
public:
    struct Header {
        /* 00 */ char mSignature[4];
        /* 04 */ u32 mTextureCount;
        /* 08 */ u32 mEmitterCount;
        /* 0C */ u8 mUnk_0C[8];
        /* 14 */ u32 mFlags;
        /* 18 */
    };

    struct Emitter {
        struct Rotation {
            /* 00 */ fx32 mRange;
            /* 04 */ fx32 mSpeed;
            /* 08 */ fx32 mSpeedRange;
            /* 0C */ fx32 mAngle;
            /* 10 */
        };

        /* 000 */ u32 mFlags;
        /* 004 */ fx32 mLimit;
        /* 008 */ fx32 mRate;
        /* 00C */ fx32 mStart;
        /* 010 */ fx32 mEnd;
        /* 014 */ u32 mShape;
        /* 018 */ VecFx32 mRadius;
        /* 024 */ fx32 mSpeed;
        /* 028 */ fx32 mSpeedRange;
        /* 02C */ fx32 mSpread;
        /* 030 */ fx32 mSpreadRange;
        /* 034 */ VecFx32 mOrigin;
        /* 040 */ fx32 mAngleX;
        /* 044 */ fx32 mAngleY;
        /* 048 */ fx32 mUnk_48;
        /* 04C */ fx32 mDrag;
        /* 050 */ fx32 mAngle;
        /* 054 */ fx32 mAngleRange;
        /* 058 */ fx32 mRotationSpeed;
        /* 05C */ fx32 mRotationRange;
        /* 060 */ u32 mParticleFlags;
        /* 064 */ u32 mWidthCurve;
        /* 068 */ fx32 mWidth;
        /* 06C */ fx32 mWidthRange;
        /* 070 */ fx32 mEndWidth;
        /* 074 */ u32 mHeightCurve;
        /* 078 */ fx32 mHeight;
        /* 07C */ fx32 mHeightRange;
        /* 080 */ fx32 mEndHeight;
        /* 084 */ u32 mRedCurve;
        /* 088 */ u32 mGreenCurve;
        /* 08C */ u32 mBlueCurve;
        /* 090 */ u32 mAlphaCurve;
        /* 094 */ fx16 mRed;
        /* 096 */ fx16 mGreen;
        /* 098 */ fx16 mBlue;
        /* 09A */ fx16 mAlpha;
        /* 09C */ fx16 mEndRed;
        /* 09E */ fx16 mEndGreen;
        /* 0A0 */ fx16 mEndBlue;
        /* 0A2 */ fx16 mEndAlpha;
        /* 0A4 */ u32 mUnk_A4;
        /* 0A8 */ u32 mUnk_A8;
        /* 0AC */ Rotation mRotationZ;
        /* 0BC */ Rotation mRotationY;
        /* 0CC */ Rotation mRotationX;
        /* 0DC */ u32 mGravityCurve;
        /* 0E0 */ fx32 mGravity;
        /* 0E4 */ fx32 mGravityRange;
        /* 0E8 */ fx32 mEndGravity;
        /* 0EC */ fx32 mLife;
        /* 0F0 */ fx32 mLifeRange;
        /* 0F4 */ u32 mPrimitive;
        /* 0F8 */ fx32 mScaleX;
        /* 0FC */ fx32 mScaleY;
        /* 100 */ fx32 mScaleRangeX;
        /* 104 */ fx32 mScaleRangeY;
        /* 108 */ u32 mUnk_108;
        /* 10C */ fx32 mAlphaPeriod;
        /* 110 */ u32 mUnk_110;
        /* 114 */ u32 mUnk_114;
        /* 118 */ u32 mUnk_118;
        /* 11C */ fx32 mOrbit;
        /* 120 */ fx32 mOrbitRange;
        /* 124 */ fx32 mEndOrbit;
        /* 128 */ u32 mOrbitCurve;
        /* 12C */ u32 mTextureFlags;
        /* 130 */ fx32 mFrameTime;
        /* 134 */ u32 mFrameCurve;
        /* 138 */ u32 mUnk_138;
        /* 13C */ int mColumns;
        /* 140 */ int mRows;
        /* 144 */ u32 mFirstFrame;
        /* 148 */ u32 mLastFrame;
        /* 14C */ fx32 mEndWidthRange;
        /* 150 */ fx32 mEndHeightRange;
        /* 154 */ s32 mTextureIndex;
        /* 158 */
    };

    /* 08 */ cBuffer mBuffer;
    /* 14 */

    cPtkResource();
    virtual ~cPtkResource();
    virtual bool Load(const char *name, const void *params);
    virtual bool Load(const FSFileID *id, const void *params);
    virtual void Unload();
    const Header *GetHeader() const {
        return (const Header *) mBuffer.mData;
    }
    const Emitter *GetEmitter(u32 index) const;
};

class cPtkResourceManager : public cResourceManager {
public:
    /* 04 */ cPtkTgaResourceManager mTextures;
    /* 2C */ cPtkResource *mResources;
    /* 30 */ cStrTbl mNames;
    /* 40 */ FileIdTable mFiles;
    /* 4C */

    cPtkResourceManager();
    virtual ~cPtkResourceManager();
    virtual void Init();
    virtual void Destroy();
    virtual cResource *GetResource(u32 index);
    virtual const cResource *GetResource(u32 index) const;
    virtual bool Load(cResource *resource, u32 index);
    virtual void Unload(cResource *resource, u32 index);
    virtual u32 GetCount() const;
    const cPtkResource *GetParticle(u32 index) const;
    const cPtkTgaResource *GetTexture(u32 index, u32 emitter) const;
};
