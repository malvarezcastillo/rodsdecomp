#pragma once

#include "Effect/cPtkResource.hpp"
#include "Graphics/cDisplayObject.hpp"

#include <nitro/math/rand.h>

class cPartikun : public cDisplayDirect {
public:
    struct Particle {
        /* 00 */ u8 mUnk_00[0x34];
        /* 34 */ u16 mIndex;
        /* 36 */ u8 mUnk_36[0xAE];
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
        /* 08 */ u8 mUnk_08[0x7C];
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

    static void InitManager(u16 capacity);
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
};
