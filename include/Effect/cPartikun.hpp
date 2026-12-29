#pragma once

#include "Effect/cPtkResource.hpp"
#include "Graphics/cDisplayObject.hpp"

#include <nitro/math/rand.h>

class cPartikun : public cDisplayDirect {
public:
    struct Emitter;

    struct Particle {
        /* 00 */ VecFx32 mPosition;
        /* 0C */ VecFx32 mNextPosition;
        /* 18 */ VecFx32 mVelocity;
        /* 24 */ fx16 mRed;
        /* 26 */ fx16 mGreen;
        /* 28 */ fx16 mBlue;
        /* 2A */ fx16 mAlpha;
        /* 2C */ const cPtkResource::Emitter *mData;
        /* 30 */ Emitter *mEmitter;
        /* 34 */ u16 mIndex;
        /* 36 */ u16 mFlags;
        /* 38 */ fx32 mWidth;
        /* 3C */ fx32 mHeight;
        /* 40 */ fx32 mAge;
        /* 44 */ fx32 mLife;
        /* 48 */ u32 mUnk_48;
        /* 4C */ u32 mFrame;
        /* 50 */ fx32 mFrameTime;
        /* 54 */ u32 mUnk_54;
        /* 58 */ fx32 mGravity;
        /* 5C */ fx32 mEndGravity;
        /* 60 */ fx32 mStartWidth;
        /* 64 */ fx32 mStartHeight;
        /* 68 */ fx32 mEndWidth;
        /* 6C */ fx32 mEndHeight;
        /* 70 */ fx32 mAngleZ;
        /* 74 */ fx32 mSpeedZ;
        /* 78 */ fx32 mAngleY;
        /* 7C */ fx32 mSpeedY;
        /* 80 */ fx32 mAngleX;
        /* 84 */ fx32 mSpeedX;
        /* 88 */ fx32 mScaleX;
        /* 8C */ fx32 mScaleY;
        /* 90 */ fx32 mOrbit;
        /* 94 */ fx32 mEndOrbit;
        /* 98 */ u32 mFirstFrame;
        /* 9C */ u32 mLastFrame;
        /* A0 */ u32 mUnk_A0;
        /* A4 */ Particle *mNext;
        /* A8 */ MtxFx43 mTransform;
        /* D8 */ VecFx32 mOrigin;
        /* E4 */
    };

    class ParticleManager {
    public:
        /* 00 (vtable) */
        /* 04 */ Particle *mParticles;
        /* 08 */ u16 mCapacity;
        /* 0A */ u16 mFreeCount;
        /* 0C */ u16 *mFreeIndices;
        /* 10 */ cPtkResourceManager mResources;
        /* 5C */

        explicit ParticleManager(u16 capacity);
        static void Create(u16 capacity);
        virtual ~ParticleManager();
        Particle *Allocate();
        void Free(Particle *particle);
    };

    struct Emitter {
        /* 00 */ const cPtkResource::Emitter *mData;
        /* 04 */ const cPtkTgaResource *mTexture;
        /* 08 */ fx32 mCount;
        /* 0C */ fx32 mPending;
        /* 10 */ VecFx32 mAxis;
        /* 1C */ fx32 mAngle;
        /* 20 */ fx32 mSpeed;
        /* 24 */ MtxFx43 mRotation;
        /* 54 */ MtxFx43 mTransform;
        /* 84 */ Particle *mParticles;
        /* 88 */ u32 mFlags;
        /* 8C */
    };

    /* 24 */ u32 mTextureBytes;
    /* 28 */ u32 mResourceId;
    /* 2C */ fx32 mTime;
    /* 30 */ Emitter *mEmitters;
    /* 34 */ const cPtkResource::Emitter *mEmitterData;
    /* 38 */ const cPtkResource::Header *mHeader;
    /* 3C */ MATHRandContext32 mRandom;
    /* 54 */ union {
        u16 mFlags;
        struct {
            u16 mTransform : 1;
            u16 mStopped : 1;
            u16 mPaused : 1;
            u16 mMirror : 1;
        };
    };
    /* 56 */ u16 mStartFrame;
    /* 58 */ fx16 mRed;
    /* 5A */ fx16 mGreen;
    /* 5C */ fx16 mBlue;
    /* 5E */ fx16 mAlpha;
    /* 60 */ fx32 mScale;
    /* 64 */ fx32 mDepthOffset;
    /* 68 */ MtxFx43 mTransformMtx;
    /* 98 */ MtxFx43 mCameraMtx;
    /* C8 */

    static void UploadTextures(bool beginEnd);
    static void ClearPending(bool freeTextures);
    static cPtkResourceManager *GetResources();

    cPartikun();
    virtual ~cPartikun();
    void Load(u32 index);
    void Reset();
    void Restart();
    void SetRotation(const MtxFx33 &matrix);
    void SetColor(GXRgb color);
    void SetAlpha(u8 alpha);
    void Update(fx32 elapsed);
    bool IsActive() const;
    virtual void UpdateDistance();
    virtual bool IsTranslucent() const;
    virtual bool IsVisible(DisplayList *manager);
    virtual void Draw(DisplayList *manager);

private:
    void ClearParticles(Emitter *emitter);
    u32 Random(u32 a, u32 b);
    s32 Random(s32 a, s32 b);
    fx32 Vary(fx32 value, fx32 range);
    fx32 Interpolate(u32 curve, fx32 a, fx32 b, fx32 time);
    int UpdateEmitters();
    int UpdateParticles();
    int Age(Particle *particle, Emitter *emitter, const cPtkResource::Emitter *data);
    bool Advance(Particle *particle);
    bool UpdateParticle(Particle *particle, Emitter *emitter, const cPtkResource::Emitter *data);
    void Emit();
    bool InitParticle(Particle *particle, Emitter *emitter, const cPtkResource::Emitter *data);
    bool InitMotion(Particle *particle, Emitter *emitter, const cPtkResource::Emitter *data);
    void TransformBillboard(Particle *particle);
    void TransformParticle(Particle *particle);
    void DrawParticle(DisplayList *manager, Particle *particle);
};
