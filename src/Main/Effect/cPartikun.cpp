#include "Effect/cPartikun.hpp"
#include "Graphics/Renderer.hpp"
#include "System/Memory.hpp"
#include <nnsys/g3d.h>

#pragma thumb on

static cPartikun::ParticleManager *sManager;

static inline int AngleIndex(fx32 angle) {
    u16 index = angle >> FX32_SHIFT;
    // Fake match: returning the u16 directly removes a second pair of narrowing shifts before the table lookup.
    return index & 0xffff;
}

static void SetRotationX(MtxFx43 *matrix, fx32 angle) {
    int index = AngleIndex(angle);
    MTX_RotX43(matrix, FX_SinIdx(index), FX_CosIdx(index));
}

static void SetRotationY(MtxFx43 *matrix, fx32 angle) {
    int index = AngleIndex(angle);
    MTX_RotY43(matrix, FX_SinIdx(index), FX_CosIdx(index));
}

static void SetRotationZ(MtxFx43 *matrix, fx32 angle) {
    int index = AngleIndex(angle);
    MTX_RotZ43(matrix, FX_SinIdx(index), FX_CosIdx(index));
}

static void RotateX(MtxFx43 *matrix, fx32 angle) {
    MtxFx43 rotation;
    int index = AngleIndex(angle);
    MTX_RotX43(&rotation, FX_SinIdx(index), FX_CosIdx(index));
    MTX_Concat43(&rotation, matrix, matrix);
}

static void RotateY(MtxFx43 *matrix, fx32 angle) {
    MtxFx43 rotation;
    int index = AngleIndex(angle);
    MTX_RotY43(&rotation, FX_SinIdx(index), FX_CosIdx(index));
    MTX_Concat43(&rotation, matrix, matrix);
}

static void RotateZ(MtxFx43 *matrix, fx32 angle) {
    MtxFx43 rotation;
    int index = AngleIndex(angle);
    MTX_RotZ43(&rotation, FX_SinIdx(index), FX_CosIdx(index));
    MTX_Concat43(&rotation, matrix, matrix);
}

static void SetRotationAxis(MtxFx43 *matrix, const VecFx32 *axis, fx32 angle) {
    int index = AngleIndex(angle);
    MTX_RotAxis43(matrix, axis, FX_SinIdx(index), FX_CosIdx(index));
}

static void SetRotationAxis(MtxFx43 *matrix, fx32 x, fx32 y, fx32 z, fx32 angle) {
    VecFx32 axis = {x, y, z};
    SetRotationAxis(matrix, &axis, angle);
}

static void RotateAxis(MtxFx43 *matrix, const VecFx32 *axis, fx32 angle) {
    MtxFx43 rotation;
    int index = AngleIndex(angle);
    MTX_RotAxis43(&rotation, axis, FX_SinIdx(index), FX_CosIdx(index));
    MTX_Concat43(&rotation, matrix, matrix);
}

void cPartikun::ParticleManager::Create(u16 capacity) {
    if (!sManager) {
        sManager = new(0, NULL, 0) ParticleManager(capacity);
        sManager->mResources.Init();
    }
}

void cPartikun::UploadTextures(bool beginEnd) {
    if (sManager) {
        sManager->mResources.mTextures.UploadTextures(beginEnd);
    }
}

void cPartikun::ClearPending(bool freeTextures) {
    if (sManager) {
        sManager->mResources.mTextures.ClearPending(freeTextures);
    }
}

cPtkResourceManager *cPartikun::GetResources() {
    return &sManager->mResources;
}

cPartikun::ParticleManager::ParticleManager(u16 capacity) {
    mParticles   = new(0, NULL, 0) Particle[capacity];
    mCapacity    = capacity;
    mFreeCount   = capacity;
    mFreeIndices = new(0, NULL, 0) u16[capacity];
    for (u16 i = 0; i < capacity; i++) {
        mParticles[i].mIndex = 0xffff;
        mFreeIndices[i]      = i;
    }
}

cPartikun::ParticleManager::~ParticleManager() {
    if (mParticles) {
        delete[] mParticles;
    }
    if (mFreeIndices) {
        delete[] mFreeIndices;
    }
}

cPartikun::Particle *cPartikun::ParticleManager::Allocate() {
    if (mFreeCount) {
        --mFreeCount;
        u16 index          = mFreeIndices[mFreeCount];
        Particle *particle = &mParticles[index];
        particle->mIndex   = index;
        return particle;
    }
    return NULL;
}

void cPartikun::ParticleManager::Free(Particle *particle) {
    mFreeIndices[mFreeCount++] = particle->mIndex;
    particle->mIndex           = 0xffff;
}

cPartikun::cPartikun() {
    mResourceId  = 0xffff;
    mTime        = 0;
    mEmitters    = NULL;
    mEmitterData = NULL;
    mHeader      = NULL;
    mFlags       = 0;
    mStartFrame  = 0;
    mRed = mGreen = mBlue = mAlpha = FX32_ONE;
    mScale                         = FX32_ONE;
    mDepthOffset                   = 0;
    MTX_Identity43(&mTransformMtx);
    MATH_InitRand32(&mRandom, OS_GetTick());
    mTextureBytes = 0;
}

cPartikun::~cPartikun() {
    Reset();
}

void cPartikun::Load(u32 index) {
    const cPtkResource *res;
    cPtkResourceManager *resources = &sManager->mResources;
    resources->Acquire(index);
    res          = resources->GetParticle(index);
    mHeader      = res->GetHeader();
    mEmitterData = res->GetEmitter(0);
    mEmitters    = new(0, NULL, 0) Emitter[mHeader->mEmitterCount];
    for (u32 i = 0; i < mHeader->mEmitterCount; ++i) {
        const cPtkResource::Emitter *data = mEmitterData + i;
        Emitter *emitter                  = mEmitters + i;
        emitter->mData                    = data;
        if (data->mTextureFlags & 1) {
            const cPtkTgaResource *texture = resources->GetTexture(index, i);
            emitter->mTexture              = texture;
            if (res->GetRefCount() == 1 && texture->GetRefCount() == 1) {
                mTextureBytes += NNS_GfdGetTexKeySize(texture->mTexKey);
            }
        } else {
            emitter->mTexture = NULL;
        }
        emitter->mCount     = 0;
        emitter->mPending   = 0;
        emitter->mAngle     = Vary(data->mAngle, data->mAngleRange) & 0xfffffff;
        emitter->mSpeed     = Vary(data->mRotationSpeed, data->mRotationRange);
        emitter->mParticles = NULL;
        emitter->mFlags     = 0;
    }
    mResourceId = index;
}

void cPartikun::Reset() {
    if (mEmitters) {
        u32 count        = mHeader->mEmitterCount;
        Emitter *emitter = mEmitters;
        for (u32 i = 0; i < count; ++emitter, ++i) {
            ClearParticles(emitter);
        }
        delete[] mEmitters;
        mEmitters = NULL;
    }
    if (mResourceId != 0xffff && sManager) {
        sManager->mResources.Release(mResourceId);
        mResourceId = 0xffff;
    }
    mTime        = 0;
    mEmitterData = NULL;
    mHeader      = NULL;
    mFlags       = 0;
    mStartFrame  = 0;
    mRed = mGreen = mBlue = mAlpha = FX32_ONE;
    mScale                         = FX32_ONE;
    mDepthOffset                   = 0;
    MTX_Identity43(&mTransformMtx);
    mTextureBytes = 0;
}

void cPartikun::ClearParticles(Emitter *emitter) {
    if (sManager) {
        for (Particle *particle = emitter->mParticles; particle; particle = particle->mNext) {
            sManager->Free(particle);
        }
    }
    emitter->mParticles = NULL;
}

void cPartikun::Restart() {
    u32 count        = mHeader->mEmitterCount;
    Emitter *emitter = mEmitters;
    for (u32 i = 0; i < count; ++emitter, ++i) {
        ClearParticles(emitter);
        emitter->mFlags                   = 0;
        emitter->mCount                   = 0;
        emitter->mPending                 = 0;
        const cPtkResource::Emitter *data = emitter->mData;
        emitter->mAngle                   = Vary(data->mAngle, data->mAngleRange) & 0xfffffff;
        emitter->mSpeed                   = Vary(data->mRotationSpeed, data->mRotationRange);
    }
    mTime    = 0;
    mStopped = false;
    mPaused  = false;
}

void cPartikun::SetRotation(const MtxFx33 &matrix) {
    MTX_Copy33To43(&matrix, &mTransformMtx);
}
void cPartikun::SetColor(GXRgb color) {
    mRed   = ((color & 31) << FX32_SHIFT) / 31;
    mGreen = (((color & 0x3e0) >> 5) << FX32_SHIFT) / 31;
    mBlue  = (((color & 0x7c00) >> 10) << FX32_SHIFT) / 31;
}
void cPartikun::SetAlpha(u8 alpha) {
    mAlpha = (alpha << FX32_SHIFT) / 31;
}

u32 cPartikun::Random(u32 a, u32 b) {
    if (a != b) {
        if (a > b) {
            u32 t = a;
            a     = b;
            b     = t;
        }
        return a + MATH_Rand32(&mRandom, b - a + 1);
    }
    return a;
}
s32 cPartikun::Random(s32 a, s32 b) {
    if (a != b) {
        if (a > b) {
            s32 t = a;
            a     = b;
            b     = t;
        }
        return a + MATH_Rand32(&mRandom, b - a + 1);
    }
    return a;
}
fx32 cPartikun::Vary(fx32 value, fx32 range) {
    if (range) {
        value = Random(value - range, value + range);
    }
    return value;
}

static inline fx32 Circle(fx32 value) {
    s64 t = value;
    CP_SetSqrt64(FX32_ONE * FX32_ONE - t * t);
    return CP_GetSqrtResult32();
}

fx32 cPartikun::Interpolate(u32 curve, fx32 a, fx32 b, fx32 time) {
    switch (curve) {
        case 0:
            time = 0;
            break;
        case 1:
            break;
        case 2:
            time = FX_MulInline(time, time);
            break;
        case 3:
            time = FX32_ONE - FX_MulInline(time, time);
            break;
        case 4:
            time = (FX_SinIdx(AngleIndex(FX_MulInline(time, 0x10000000))) + FX32_ONE) / 2;
            break;
        case 5:
            time = FX_SinIdx(AngleIndex(FX_MulInline(time, 0x8000000)));
            break;
        case 6:
            time = FX_SinIdx(AngleIndex(FX_MulInline(time, 0x8000000) + 0x8000000)) + FX32_ONE;
            break;
        case 7:
            time = (FX_CosIdx(AngleIndex(FX_MulInline(time, 0x10000000))) + FX32_ONE) / 2;
            break;
        case 8:
            time = (FX_CosIdx(AngleIndex(FX_MulInline(time, 0x8000000))) + FX32_ONE) / 2;
            break;
        case 9:
            time = (FX_CosIdx(AngleIndex(FX_MulInline(time, 0x8000000) + 0x8000000)) + FX32_ONE) / 2;
            break;
        case 10:
            time = Circle(time);
            break;
        case 11:
            time -= FX32_ONE;
            time = Circle(time);
            break;
        case 12:
            time -= FX32_ONE;
            time = FX32_ONE - Circle(time);
            break;
        case 13:
            time = FX32_ONE - Circle(time);
            break;
        case 14:
            time = (FX_SinIdx(AngleIndex(FX_MulInline(time, 0x10000000))) * 2 + FX32_ONE) / 2;
            if (time < 0) {
                time = 0;
            } else if (time > FX32_ONE) {
                time = FX32_ONE;
            }
            break;
        case 15:
            time = FX_SinIdx(AngleIndex(FX_MulInline(time, 0x8000000))) * 2;
            if (time > FX32_ONE) {
                time = FX32_ONE;
            }
            break;
        case 16:
            time = FX_SinIdx(AngleIndex(FX_MulInline(time, 0x8000000) + 0x8000000)) * 2 + FX32_ONE;
            if (time < 0) {
                time = 0;
            }
            break;
    }
    return a + FX_MulInline(b - a, time);
}

void cPartikun::Update(fx32 elapsed) {
    if (mPaused) {
        return;
    }
    fx32 time = elapsed + FX_Modf(mTime, &mTime);
    int ticks = mStartFrame + (time >> FX32_SHIFT);
    for (int i = 0; i < ticks; i++) {
        UpdateEmitters();
        UpdateParticles();
        Emit();
        if (mTime <= FX32_CONST(100000)) {
            mTime += FX32_ONE;
        }
    }
    mTime += FX_Modf(time, &time);
    mStartFrame = 0;
}

int cPartikun::UpdateEmitters() {
    u32 i;
    u32 count;
    fx32 y, x, z;
    fx32 current = mTime & ~FX32_DEC_MASK;
    count        = mHeader->mEmitterCount;
    for (i = 0; i < count; ++i) {
        Emitter *emitter                  = mEmitters + i;
        const cPtkResource::Emitter *data = emitter->mData;
        if (!(emitter->mFlags & 1)) {
            if (emitter->mFlags & 2) {
                continue;
            }
            if (current < ((data->mFlags & 2) ? data->mStart : 0)) {
                continue;
            }
            emitter->mFlags |= 1;
        } else if ((data->mFlags & 4) && data->mEnd < current) {
            emitter->mPending = 0;
            if (emitter->mFlags & 1) {
                emitter->mFlags &= ~1;
                emitter->mFlags |= 2;
            }
            continue;
        }
        if (emitter->mSpeed) {
            emitter->mAngle = (emitter->mAngle + emitter->mSpeed) & 0xfffffff;
        }
        if (!mStopped) {
            emitter->mPending += data->mRate;
        }
        MTX_Identity43(&emitter->mRotation);
        if (data->mAngleY) {
            RotateY(&emitter->mRotation, data->mAngleY);
        }
        if (data->mAngleX) {
            RotateX(&emitter->mRotation, data->mAngleX);
        }
        if (emitter->mAngle) {
            RotateY(&emitter->mRotation, emitter->mAngle);
        }
        z                   = data->mOrigin.z;
        y                   = data->mOrigin.y;
        x                   = data->mOrigin.x;
        emitter->mTransform = emitter->mRotation;
        emitter->mTransform._30 += x;
        emitter->mTransform._31 += y;
        emitter->mTransform._32 += z;
        VEC_Set(&emitter->mAxis, 0, FX32_ONE, 0);
        MTX_MultVec43(&emitter->mAxis, &emitter->mRotation, &emitter->mAxis);
    }
    return 0;
}

int cPartikun::UpdateParticles() {
    u32 count        = mHeader->mEmitterCount;
    Emitter *emitter = mEmitters;
    for (u32 i = 0; i < count; ++emitter, ++i) {
        for (Particle *p = emitter->mParticles; p; p = p->mNext) {
            Advance(p);
            p->mOrigin.x = mPosition.x;
            p->mOrigin.y = mPosition.y;
            p->mOrigin.z = mPosition.z;
        }
        Particle **link = &emitter->mParticles;
        while (true) {
            Particle *p = *link;
            if (!p) {
                break;
            }
            if (Age(p, emitter, emitter->mData)) {
                link = &p->mNext;
            } else {
                *link = p->mNext;
                sManager->Free(p);
            }
        }
        for (Particle *p = emitter->mParticles; p; p = p->mNext) {
            UpdateParticle(p, emitter, emitter->mData);
        }
    }
    return 0;
}

int cPartikun::Age(Particle *p, Emitter *emitter, const cPtkResource::Emitter *data) {
    if (!(p->mFlags & 1)) {
        return 0;
    }
    p->mAge += FX32_ONE;
    p->mFrameTime -= FX32_ONE;
    if (p->mAge <= p->mLife) {
        return 1;
    }
    if (data->mParticleFlags & 2) {
        p->mFlags = 0;
        emitter->mCount -= FX32_ONE;
        return 0;
    }
    p->mAge = 0;
    return 1;
}

bool cPartikun::Advance(Particle *p) {
    p->mPosition.x = p->mNextPosition.x;
    p->mPosition.y = p->mNextPosition.y;
    p->mPosition.z = p->mNextPosition.z;
    return true;
}

bool cPartikun::UpdateParticle(Particle *p, Emitter *emitter, const cPtkResource::Emitter *data) {
    if (!(p->mFlags & 1)) {
        return false;
    }
    fx32 time = FX_Div(p->mAge, p->mLife);
    if (data->mParticleFlags & 0x400000) {
        fx32 angle = Interpolate(data->mOrbitCurve, p->mOrbit, p->mEndOrbit, time);
        MtxFx43 matrix;
        MTX_Identity43(&matrix);
        MTX_TransApply43(&matrix, &matrix, data->mOrigin.x, data->mOrigin.y, data->mOrigin.z);
        RotateAxis(&matrix, &emitter->mAxis, angle);
        MTX_TransApply43(&matrix, &matrix, -data->mOrigin.x, -data->mOrigin.y, -data->mOrigin.z);
        MTX_MultVec43(&p->mPosition, &matrix, &p->mNextPosition);
        MTX_Identity43(&matrix);
        RotateAxis(&matrix, &emitter->mAxis, angle);
        MTX_MultVec43(&p->mVelocity, &matrix, &p->mVelocity);
    }
    fx32 x = p->mVelocity.x, y = p->mVelocity.y, z = p->mVelocity.z;
    y -= Interpolate(data->mGravityCurve, p->mGravity, p->mEndGravity, time);
    fx32 drag      = data->mDrag;
    p->mVelocity.x = FX_MulInline(x, drag);
    p->mVelocity.y = FX_MulInline(y, drag);
    p->mVelocity.z = FX_MulInline(z, drag);
    p->mNextPosition.x += p->mVelocity.x;
    p->mNextPosition.y += p->mVelocity.y;
    p->mNextPosition.z += p->mVelocity.z;
    if (data->mParticleFlags & 0x10) {
        fx32 red   = Interpolate(data->mRedCurve, data->mRed, data->mEndRed, time);
        p->mRed    = FX_MulInline(red, mRed);
        fx32 green = Interpolate(data->mGreenCurve, data->mGreen, data->mEndGreen, time);
        p->mGreen  = FX_MulInline(green, mGreen);
        fx32 blue  = Interpolate(data->mBlueCurve, data->mBlue, data->mEndBlue, time);
        p->mBlue   = FX_MulInline(blue, mBlue);
    } else {
        p->mRed   = mRed;
        p->mGreen = mGreen;
        p->mBlue  = mBlue;
    }
    if (data->mParticleFlags & 0x100) {
        fx32 t;
        if ((data->mParticleFlags & 0x200) && data->mAlphaPeriod) {
            t = FX_Div(p->mAge % data->mAlphaPeriod, data->mAlphaPeriod);
        } else {
            t = time;
        }
        fx32 alpha = Interpolate(data->mAlphaCurve, data->mAlpha, data->mEndAlpha, t);
        p->mAlpha  = FX_MulInline(alpha, mAlpha);
    } else {
        p->mAlpha = mAlpha;
    }
    if (data->mParticleFlags & 0x10000) {
        p->mWidth = Interpolate(data->mWidthCurve, p->mStartWidth, p->mEndWidth, time);
        if (data->mParticleFlags & 0x20000) {
            p->mHeight = p->mWidth;
        } else {
            p->mHeight = Interpolate(data->mHeightCurve, p->mStartHeight, p->mEndHeight, time);
        }
    } else {
        p->mWidth  = FX32_ONE;
        p->mHeight = FX32_ONE;
    }
    if (data->mTextureFlags & 1) {
        if ((data->mTextureFlags & 16) && data->mFrameTime) {
            if (p->mFrameTime <= 0) {
                while (p->mFrameTime < 0) {
                    p->mFrameTime += data->mFrameTime;
                    if (data->mTextureFlags & 32) {
                        p->mFrame = Random(p->mFirstFrame, p->mLastFrame);
                    } else {
                        ++p->mFrame;
                        if (p->mLastFrame < p->mFrame) {
                            p->mFrame = p->mFirstFrame;
                        }
                    }
                }
            }
        } else {
            fx32 t    = Interpolate(data->mFrameCurve, 0, FX32_CONST(0.99), time);
            p->mFrame = p->mFirstFrame + FX_MulInline(p->mLastFrame - p->mFirstFrame + 1, t);
        }
    }
    if (data->mParticleFlags & 0x200000) {
        p->mAngleZ = (p->mAngleZ + p->mSpeedZ) & 0xfffffff;
        p->mAngleY = (p->mAngleY + p->mSpeedY) & 0xfffffff;
        p->mAngleX = (p->mAngleX + p->mSpeedX) & 0xfffffff;
    }
    return true;
}

void cPartikun::Emit() {
    if (mStopped) {
        return;
    }
    int amount;
    u32 count        = mHeader->mEmitterCount;
    Emitter *emitter = mEmitters;
    for (u32 i = 0; i < count; ++i) {
        amount = emitter->mPending >> FX32_SHIFT;
        if (amount > 0) {
            const cPtkResource::Emitter *data = emitter->mData;
            if (amount + (emitter->mCount >> FX32_SHIFT) >= (data->mLimit >> FX32_SHIFT)) {
                amount = (data->mLimit - emitter->mCount) >> FX32_SHIFT;
            }
            for (int j = 0; j < amount; ++j) {
                Particle *p = sManager->Allocate();
                if (!p) {
                    break;
                }
                if (InitParticle(p, emitter, data)) {
                    InitMotion(p, emitter, data);
                    UpdateParticle(p, emitter, data);
                    p->mNext            = emitter->mParticles;
                    emitter->mParticles = p;
                } else {
                    sManager->Free(p);
                }
            }
            if (amount) {
                emitter->mPending -= amount << FX32_SHIFT;
            } else {
                emitter->mPending -= data->mRate;
            }
        }
        ++emitter;
    }
}

bool cPartikun::InitParticle(Particle *p, Emitter *emitter, const cPtkResource::Emitter *data) {
    emitter->mCount += FX32_ONE;
    p->mFlags   = 1;
    p->mEmitter = emitter;
    p->mData    = data;
    p->mAge     = 0;
    p->mLife    = Vary(data->mLife, data->mLifeRange);
    if (p->mLife < FX32_ONE) {
        return false;
    }
    p->mGravity    = Vary(data->mGravity, data->mGravityRange);
    p->mEndGravity = data->mEndGravity;
    if (data->mTextureFlags & 1) {
        p->mFrameTime  = data->mFrameTime;
        p->mLastFrame  = (data->mTextureFlags & 0x2000) ? data->mLastFrame : data->mColumns * data->mRows - 1;
        p->mFirstFrame = (data->mTextureFlags & 0x1000) ? data->mFirstFrame : 0;
        if (data->mTextureFlags & 32) {
            p->mFrame = Random(p->mFirstFrame, p->mLastFrame);
        } else {
            p->mFrame = p->mFirstFrame;
        }
    }
    if (data->mParticleFlags & 0x80000) {
        p->mScaleY = Vary(0, data->mScaleRangeX);
        p->mScaleX = data->mScaleX + p->mScaleY;
        p->mScaleY += data->mScaleY;
    } else {
        p->mScaleX = Vary(data->mScaleX, data->mScaleRangeX);
        p->mScaleY = Vary(data->mScaleY, data->mScaleRangeY);
    }
    if (data->mParticleFlags & 0x400000) {
        p->mOrbit    = Vary(data->mOrbit, data->mOrbitRange);
        p->mEndOrbit = data->mEndOrbit;
    } else {
        p->mOrbit = p->mEndOrbit = 0;
    }
    if (data->mParticleFlags & 0x10000) {
        fx32 width  = Vary(0, data->mWidthRange);
        fx32 height = Vary(0, data->mHeightRange);
        fx32 endWidth, endHeight;
        if (data->mParticleFlags & 0x40000) {
            endWidth  = width;
            endHeight = height;
        } else {
            endWidth  = Vary(0, data->mEndWidthRange);
            endHeight = Vary(0, data->mEndHeightRange);
        }
        p->mStartWidth  = data->mWidth + width;
        p->mStartHeight = data->mHeight + height;
        p->mEndWidth    = data->mEndWidth + endWidth;
        p->mEndHeight   = data->mEndHeight + endHeight;
    }
    if (data->mParticleFlags & 0x200000) {
        p->mAngleZ = Vary(data->mRotationZ.mAngle, data->mRotationZ.mRange) & 0xfffffff;
        p->mSpeedZ = Vary(data->mRotationZ.mSpeed, data->mRotationZ.mSpeedRange);
        p->mAngleY = Vary(data->mRotationY.mAngle, data->mRotationY.mRange) & 0xfffffff;
        p->mSpeedY = Vary(data->mRotationY.mSpeed, data->mRotationY.mSpeedRange);
        p->mAngleX = Vary(data->mRotationX.mAngle, data->mRotationX.mRange) & 0xfffffff;
        p->mSpeedX = Vary(data->mRotationX.mSpeed, data->mRotationX.mSpeedRange);
    } else {
        p->mAngleZ = 0;
        p->mSpeedZ = 0;
        p->mAngleY = 0;
        p->mSpeedY = 0;
        p->mAngleX = 0;
        p->mSpeedX = 0;
    }
    return true;
}

bool cPartikun::InitMotion(Particle *p, Emitter *emitter, const cPtkResource::Emitter *data) {
    int indexB;
    fx32 x, y, z, angle;
    MtxFx43 rotation;
    switch (data->mShape) {
        case 0:
            x = 0;
            y = 0;
            z = 0;
            break;
        case 1: {
            angle = Random(0, 0x10000000);
            x     = data->mRadius.x;
            z     = data->mRadius.z;
            if (data->mFlags & 8) {
                x = Random(FX32_CONST(0.1), x);
                z = Random(FX32_CONST(0.1), z);
            }
            int index = AngleIndex(angle);
            x         = FX_MulInline(FX_CosIdx(index), x);
            y         = 0;
            z         = FX_MulInline(FX_SinIdx(index), z);
            break;
        }
        case 2:
            x = Random(-data->mRadius.x, data->mRadius.x);
            y = 0;
            z = Random(-data->mRadius.z, data->mRadius.z);
            break;
        case 3:
        case 4: {
            angle     = Random(0, 0x10000000);
            int a     = AngleIndex(angle);
            fx32 sinA = FX_SinIdx(a);
            fx32 cosA = FX_CosIdx(a);
            angle     = Random(0, 0x10000000);
            indexB    = AngleIndex(angle);
            x         = FX_MulInline(FX_MulInline(sinA, FX_SinIdx(indexB)), data->mRadius.x);
            y         = FX_MulInline(cosA, data->mRadius.y);
            z         = FX_MulInline(FX_MulInline(sinA, FX_CosIdx(indexB)), data->mRadius.z);
            if (data->mFlags & 8) {
                fx32 scale = Random(0, FX32_ONE);
                x          = FX_MulInline(x, scale);
                y          = FX_MulInline(y, scale);
                z          = FX_MulInline(z, scale);
            }
            break;
        }
        case 5:
            x = Random(-data->mRadius.x, data->mRadius.x);
            y = 0;
            z = 0;
            break;
        case 6:
            x = data->mRadius.x;
            y = 0;
            z = 0;
            break;
    }
    VEC_Set(&p->mPosition, x, y, z);
    switch (data->mShape) {
        case 0:
            VEC_Set(&p->mVelocity, 0, FX32_ONE, 0);
            break;
        case 1:
        case 2:
            SetRotationY(&rotation, -(FX_Atan2Idx(p->mPosition.z, p->mPosition.x) << FX32_SHIFT));
            RotateZ(&rotation, Vary(data->mSpread, data->mSpreadRange));
            VEC_Set(&p->mVelocity, FX32_ONE, 0, 0);
            MTX_MultVec43(&p->mVelocity, &rotation, &p->mVelocity);
            break;
        case 3:
            if (x || y || z) {
                VEC_Normalize(&p->mPosition, &p->mVelocity);
            } else {
                VEC_Set(&p->mVelocity, 0, 0, 0);
            }
            break;
        case 4:
            if (x || y || z) {
                VEC_Set(&p->mVelocity, -x, -y, -z);
                VEC_Normalize(&p->mVelocity, &p->mVelocity);
            } else {
                VEC_Set(&p->mVelocity, 0, 0, 0);
            }
            break;
        case 5:
        case 6:
            SetRotationY(&rotation, -(FX_Atan2Idx(z, x) << FX32_SHIFT));
            RotateZ(&rotation, Vary(data->mSpread, data->mSpreadRange));
            VEC_Set(&p->mVelocity, FX32_ONE, 0, 0);
            MTX_MultVec43(&p->mVelocity, &rotation, &p->mVelocity);
            break;
    }
    fx32 speed     = Vary(data->mSpeed, data->mSpeedRange);
    p->mVelocity.x = FX_MulInline(p->mVelocity.x, speed);
    p->mVelocity.y = FX_MulInline(p->mVelocity.y, speed);
    p->mVelocity.z = FX_MulInline(p->mVelocity.z, speed);
    MTX_MultVec43(&p->mPosition, &emitter->mTransform, &p->mPosition);
    MTX_MultVec43(&p->mVelocity, &emitter->mRotation, &p->mVelocity);
    p->mNextPosition.x = p->mPosition.x;
    p->mNextPosition.y = p->mPosition.y;
    p->mNextPosition.z = p->mPosition.z;
    if (!mTransform) {
        p->mTransform = mTransformMtx;
        p->mOrigin.x  = mPosition.x;
        p->mOrigin.y  = mPosition.y;
        p->mOrigin.z  = mPosition.z;
    }
    return true;
}

void cPartikun::TransformBillboard(Particle *p) {
    fx32 scale = FX_MulInline(mScale, 1600);
    VecFx32 position;
    position.x = FX_MulInline(p->mPosition.x >> 10, scale);
    position.y = FX_MulInline(p->mPosition.y >> 10, scale);
    position.z = FX_MulInline(p->mPosition.z >> 10, scale);
    if (!mTransform) {
        MTX_MultVec43(&position, &p->mTransform, &position);
        position.x += p->mOrigin.x;
        position.y += p->mOrigin.y;
        position.z += p->mOrigin.z;
    }
    MTX_MultVec43(&position, &mCameraMtx, &position);
    G3_Translate(position.x, position.y, position.z);
    VecFx32 direction;
    MtxFx43 rotation;
    fx32 angle;
    if (p->mData->mParticleFlags & 0x100000) {
        direction.x = p->mNextPosition.x - p->mPosition.x;
        direction.y = p->mNextPosition.y - p->mPosition.y;
        direction.z = p->mNextPosition.z - p->mPosition.z;
        if (!mTransform) {
            MTX_MultVec43(&direction, &p->mTransform, &direction);
        }
        MTX_MultVec33(&direction, (MtxFx33 *) &mCameraMtx, &direction);
        angle = FX_Atan2Idx(-direction.x, direction.y) << FX32_SHIFT;
    } else {
        VecFx32 up = {0, FX32_ONE, 0};
        MTX_MultVec43(&up, &mTransformMtx, &up);
        angle = p->mAngleZ + (FX_Atan2Idx(-up.x, up.y) << FX32_SHIFT);
    }
    SetRotationZ(&rotation, angle);
    G3_MultMtx43(&rotation);
    G3_Scale(mMirror ? -scale : scale, scale, scale);
    if (p->mData->mParticleFlags & 0x10000) {
        G3_Scale(p->mWidth, p->mHeight, FX32_ONE);
    }
}

static inline fx32 HorizontalLength(fx32 x, fx32 z) {
    s64 square = (s64) x * x + (s64) z * z;
    if (square > 0) {
        CP_SetSqrt64(square);
        return CP_GetSqrtResult32();
    }
    return 0;
}

void cPartikun::TransformParticle(Particle *p) {
    if (!mTransform) {
        G3_Translate(p->mOrigin.x, p->mOrigin.y, p->mOrigin.z);
        G3_MultMtx43(&p->mTransform);
    }
    fx32 scale = FX_MulInline(mScale, 1600);
    G3_Scale(mMirror ? -scale : scale, scale, scale);
    G3_Translate(p->mPosition.x >> 10, p->mPosition.y >> 10, p->mPosition.z >> 10);
    MtxFx43 rotation;
    if (p->mData->mParticleFlags & 0x100000) {
        fx32 x = p->mNextPosition.x - p->mPosition.x;
        fx32 y = p->mNextPosition.y - p->mPosition.y;
        fx32 z = p->mNextPosition.z - p->mPosition.z;
        SetRotationAxis(&rotation, 0, FX32_ONE, 0, FX_Atan2Idx(-x, -z) << FX32_SHIFT);
        G3_MultMtx43(&rotation);
        SetRotationAxis(&rotation, -FX32_ONE, 0, 0, FX_Atan2Idx(HorizontalLength(x, z), y) << FX32_SHIFT);
        G3_MultMtx43(&rotation);
    } else {
        if (!p->mVelocity.x && !p->mVelocity.z) {
            SetRotationAxis(&rotation, 0, FX32_ONE, 0, FX_Atan2Idx(p->mPosition.x, p->mPosition.z) << FX32_SHIFT);
            G3_MultMtx43(&rotation);
        } else {
            SetRotationAxis(&rotation, 0, FX32_ONE, 0, FX_Atan2Idx(-p->mVelocity.x, -p->mVelocity.z) << FX32_SHIFT);
            G3_MultMtx43(&rotation);
        }
        SetRotationAxis(&rotation, -FX32_ONE, 0, 0,
                        FX_Atan2Idx(HorizontalLength(p->mVelocity.x, p->mVelocity.z), p->mVelocity.y) << FX32_SHIFT);
        G3_MultMtx43(&rotation);
    }
    SetRotationX(&rotation, p->mAngleX);
    G3_MultMtx43(&rotation);
    SetRotationY(&rotation, p->mAngleY);
    G3_MultMtx43(&rotation);
    SetRotationZ(&rotation, p->mAngleZ);
    G3_MultMtx43(&rotation);
    if (p->mData->mParticleFlags & 0x10000) {
        G3_Scale(p->mWidth, p->mHeight, FX32_ONE);
    }
}

void cPartikun::DrawParticle(DisplayList *manager, Particle *p) {
    if (!(p->mFlags & 1) || !(p->mData->mFlags & 1)) {
        return;
    }
    int lighting;
    u8 alpha;
    fx32 left, top, right, bottom;
    bool textureAlpha;
    u32 row;
    const cNitroTexture *texture;
    u32 flags;
    const cPtkResource::Emitter *data;
    alpha = (31 * p->mAlpha) >> FX32_SHIFT;
    if (!alpha) {
        return;
    }

    if (p->mData->mParticleFlags & 0x1000) {
        G3_MtxMode(GX_MTXMODE_POSITION_VECTOR);
        lighting = true;
    } else {
        lighting = false;
    }
    G3_PushMtx();
    bool textured = false;
    textureAlpha  = false;
    if (p->mData->mParticleFlags & 1) {
        TransformBillboard(p);
    } else {
        TransformParticle(p);
    }
    data  = p->mData;
    flags = data->mTextureFlags;

    if (flags & 1) {
        texture    = &p->mEmitter->mTexture->mTexture;
        u32 column = p->mFrame % data->mColumns;
        row        = p->mFrame / data->mColumns;
        int width  = texture->mWidth / data->mColumns;
        int height = texture->mHeight / data->mRows;
        if (!(flags & 0x100)) {
            left  = width * column << FX32_SHIFT;
            right = width * (column + 1) << FX32_SHIFT;
        } else {
            left  = width * (column + 1) << FX32_SHIFT;
            right = width * column << FX32_SHIFT;
        }
        if (!(flags & 0x200)) {
            top    = height * row << FX32_SHIFT;
            bottom = height * (row + 1) << FX32_SHIFT;
        } else {
            top    = height * (row + 1) << FX32_SHIFT;
            bottom = height * row << FX32_SHIFT;
        }
        textured = true;
        if (texture->mFormat == GX_TEXFMT_A3I5 || texture->mFormat == GX_TEXFMT_A5I3) {
            textureAlpha = true;
        }
    }
    int id = (alpha < 31 || textureAlpha) ? manager->NextPolygon() : 0;
    G3_PolygonAttr(lighting ? GX_LIGHTMASK_0 : 0, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, id, alpha, GX_POLYGON_ATTR_MISC_FOG);
    G3_Scale(p->mScaleX, p->mScaleY, FX32_ONE);
    GXRgb color =
        GX_RGB((u8) (31 * p->mRed >> FX32_SHIFT), (u8) (31 * p->mGreen >> FX32_SHIFT), (u8) (31 * p->mBlue >> FX32_SHIFT));
    if (lighting) {
        G3_MaterialColorDiffAmb(color, 0, FALSE);
        if (p->mData->mPrimitive != 5) {
            G3_Normal(0, 0, FX16_ONE - 1);
        }
    } else {
        G3_Color(color);
    }
    switch (p->mData->mPrimitive) {
        case 0:
            G3_Begin(GX_BEGIN_TRIANGLES);
            G3_Vtx10(0, 0, 0);
            G3_Vtx10(0, 0, 0);
            G3_Vtx10(0, 0, 0);
            G3_End();
            break;
        case 1:
            G3_Begin(GX_BEGIN_TRIANGLES);
            G3_Vtx10(0, FX16_ONE, 0);
            G3_Vtx10(0, 0, 0);
            G3_Vtx10(0, 0, 0);
            G3_End();
            break;
        case 2:
            G3_Begin(GX_BEGIN_QUADS);
            if (textured) {
                G3_TexCoord(left, top);
            }
            G3_Vtx10(-FX16_ONE / 2, FX16_ONE / 2, 0);
            if (textured) {
                G3_TexCoord(left, bottom);
            }
            G3_Vtx10(-FX16_ONE / 2, -FX16_ONE / 2, 0);
            if (textured) {
                G3_TexCoord(right, bottom);
            }
            G3_Vtx10(FX16_ONE / 2, -FX16_ONE / 2, 0);
            if (textured) {
                G3_TexCoord(right, top);
            }
            G3_Vtx10(FX16_ONE / 2, FX16_ONE / 2, 0);
            G3_End();
            break;
        case 3:
            G3_Begin(GX_BEGIN_QUADS);
            if (textured) {
                G3_TexCoord(left, top);
            }
            G3_Vtx10(-FX16_ONE / 2, FX16_ONE, 0);
            if (textured) {
                G3_TexCoord(left, bottom);
            }
            G3_Vtx10(-FX16_ONE / 2, 0, 0);
            if (textured) {
                G3_TexCoord(right, bottom);
            }
            G3_Vtx10(FX16_ONE / 2, 0, 0);
            if (textured) {
                G3_TexCoord(right, top);
            }
            G3_Vtx10(FX16_ONE / 2, FX16_ONE, 0);
            G3_End();
            break;
        case 4:
            G3_Begin(GX_BEGIN_QUADS);
            if (textured) {
                G3_TexCoord(left, top);
            }
            G3_Vtx10(-FX16_ONE / 2, 0, 0);
            if (textured) {
                G3_TexCoord(left, bottom);
            }
            G3_Vtx10(-FX16_ONE / 2, -FX16_ONE, 0);
            if (textured) {
                G3_TexCoord(right, bottom);
            }
            G3_Vtx10(FX16_ONE / 2, -FX16_ONE, 0);
            if (textured) {
                G3_TexCoord(right, top);
            }
            G3_Vtx10(FX16_ONE / 2, 0, 0);
            G3_End();
            break;
        case 5:
            G3_Begin(GX_BEGIN_TRIANGLE_STRIP);
            if (textured) {
                G3_TexCoord(left, top);
            }
            if (lighting) {
                G3_Normal(-FX16_CONST(0.7071), FX16_CONST(0.7071), 0);
            }
            G3_Vtx10(-FX16_ONE / 2, FX16_ONE / 2, 0);
            if (textured) {
                G3_TexCoord(left + (right - left) / 2, top + (bottom - top) / 2);
            }
            if (lighting) {
                G3_Normal(0, 0, FX16_ONE - 1);
            }
            G3_Vtx10(0, 0, 0);
            if (textured) {
                G3_TexCoord(right, top);
            }
            if (lighting) {
                G3_Normal(FX16_CONST(0.7071), FX16_CONST(0.7071), 0);
            }
            G3_Vtx10(FX16_ONE / 2, FX16_ONE / 2, 0);
            if (textured) {
                G3_TexCoord(right, bottom);
            }
            if (lighting) {
                G3_Normal(FX16_CONST(0.7071), -FX16_CONST(0.7071), 0);
            }
            G3_Vtx10(FX16_ONE / 2, -FX16_ONE / 2, 0);
            G3_End();
            G3_Begin(GX_BEGIN_TRIANGLE_STRIP);
            if (textured) {
                G3_TexCoord(left, top);
            }
            if (lighting) {
                G3_Normal(-FX16_CONST(0.7071), FX16_CONST(0.7071), 0);
            }
            G3_Vtx10(-FX16_ONE / 2, FX16_ONE / 2, 0);
            if (textured) {
                G3_TexCoord(left, bottom);
            }
            if (lighting) {
                G3_Normal(-FX16_CONST(0.7071), -FX16_CONST(0.7071), 0);
            }
            G3_Vtx10(-FX16_ONE / 2, -FX16_ONE / 2, 0);
            if (textured) {
                G3_TexCoord(left + (right - left) / 2, top + (bottom - top) / 2);
            }
            if (lighting) {
                G3_Normal(0, 0, FX16_ONE - 1);
            }
            G3_Vtx10(0, 0, 0);
            if (textured) {
                G3_TexCoord(right, bottom);
            }
            if (lighting) {
                G3_Normal(FX16_CONST(0.7071), -FX16_CONST(0.7071), 0);
            }
            G3_Vtx10(FX16_ONE / 2, -FX16_ONE / 2, 0);
            G3_End();
            break;
    }
    G3_PopMtx(1);
    if (lighting) {
        G3_MtxMode(GX_MTXMODE_POSITION);
    }
}

bool cPartikun::IsActive() const {
    if (!mHeader) {
        return false;
    }
    bool emitting = false, active = false;
    u32 count        = mHeader->mEmitterCount;
    Emitter *emitter = mEmitters;
    for (u32 i = 0; i < count; ++emitter, ++i) {
        if (!(emitter->mFlags & 2)) {
            emitting = true;
        }
        if (emitter->mParticles) {
            active = true;
        }
    }
    return (!mStopped && emitting) || active;
}

void cPartikun::UpdateDistance() {
    const cVecFx32 &position = GetPosition();
    const VecFx32 *camera    = NNS_G3dGlbGetCameraPos();
    fx32 x                   = camera->x - position.x;
    fx32 y                   = camera->y - position.y;
    fx32 z                   = camera->z - (position.z + mDepthOffset);
    mDistanceSquared         = (s64) x * x + (s64) y * y + (s64) z * z;
}
bool cPartikun::IsTranslucent() const {
    return true;
}
bool cPartikun::IsVisible(DisplayList *) {
    mCameraMtx = *NNS_G3dGlbGetCameraMtx();
    if (mDepthOffset) {
        cVecFx32 position;

        MTX_MultVec43(&mPosition, &mCameraMtx, &position);
        if (position.x || position.y || position.z) {
            const VecFx32 &delta = position.Normalize() * -mDepthOffset;
            VecFx32 offset       = delta;
            mCameraMtx._30 += offset.x;
            mCameraMtx._31 += offset.y;
            mCameraMtx._32 += offset.z;
        }
    }
    if (mTransform) {
        VecFx32 position = mPosition;
        MTX_TransApply43(&mCameraMtx, &mCameraMtx, position.x, position.y, position.z);
        MTX_Concat43(&mTransformMtx, &mCameraMtx, &mCameraMtx);
    }
    return true;
}

void cPartikun::Draw(DisplayList *manager) {
    u32 i;
    u32 count = mHeader->mEmitterCount;
    if (mHeader->mFlags & 0x200) {
        return;
    }
    for (i = 0; i < count; ++i) {
        Emitter *emitter                  = &mEmitters[i];
        const cPtkResource::Emitter *data = emitter->mData;
        if (!(data->mFlags & 1)) {
            continue;
        }
        Particle *p = emitter->mParticles;
        if (!p) {
            continue;
        }
        if (data->mTextureFlags & 1) {
            const cPtkTgaResource *resource = emitter->mTexture;
            const cNitroTexture *texture    = &resource->mTexture;
            u32 palette                     = NNS_GfdGetPlttKeyAddr(resource->mPlttKey);
            GXTexPlttColor0 color           = (GXTexPlttColor0) texture->mPaletteColor0;
            GXTexSizeT height               = (GXTexSizeT) texture->mSizeT;
            GXTexSizeS width                = (GXTexSizeS) texture->mSizeS;
            GXTexFmt format                 = (GXTexFmt) texture->mFormat;
            G3_TexImageParam(format, GX_TEXGEN_NONE, width, height, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE, color,
                             NNS_GfdGetTexKeyAddr(resource->mTexKey));
            G3_TexPlttBase(palette, format);
        } else {
            G3_TexImageParam(GX_TEXFMT_NONE, GX_TEXGEN_NONE, GX_TEXSIZE_S8, GX_TEXSIZE_T8, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE,
                             GX_TEXPLTTCOLOR0_USE, 0);
        }
        G3_PushMtx();
        if (!(data->mParticleFlags & 1)) {
            G3_MultMtx43(&mCameraMtx);
        }
        do {
            DrawParticle(manager, p);
            p = p->mNext;
        } while (p);
        G3_PopMtx(1);
    }
}
