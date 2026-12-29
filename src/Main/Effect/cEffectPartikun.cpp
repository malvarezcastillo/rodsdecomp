#include "Effect/cEffectPartikun.hpp"
#include "Effect/EffectColor.hpp"
#include "Graphics/Renderer.hpp"

static const u32 sResourceIndices[] = {
    0,   1,   2,   3,   4,   5,   6,   7,   8,   9,   10,  11,  12,  13,  15,  16,  18,  19,  20,  21,  22,  23,  24,
    25,  27,  28,  29,  30,  31,  32,  33,  34,  35,  36,  37,  70,  71,  72,  73,  74,  75,  76,  77,  78,  79,  80,
    81,  82,  87,  88,  89,  90,  91,  92,  93,  94,  95,  96,  97,  98,  99,  100, 101, 102, 103, 104, 105, 106, 107,
    108, 109, 110, 111, 112, 113, 114, 115, 117, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 135, 136,
    137, 138, 139, 140, 141, 142, 143, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 158, 163, 164, 165, 166,
    167, 168, 169, 170, 171, 172, 173, 174, 176, 177, 178, 179, 180, 181, 182, 187, 188, 189, 190, 191, 192, 193, 194,
    195, 196, 197, 234, 235, 236, 237, 238, 245, 246, 247, 248, 249, 250, 251, 14,  17,  239, 240, 241, 242, 243, 244,
    134, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 221, 222, 223, 224, 225, 226, 227, 228, 144, 145, 157,
    38,  39,  40,  41,  116, 211, 212, 213, 214, 215, 216, 217, 218, 229, 230, 231, 83,  84,  85,  86,  118, 119, 133,
    161, 162, 132, 175, 183, 184, 185, 186, 198, 199, 219, 220, 232, 233, 42,  43,  44,  45,  46,  55,  56,  57,  58,
    62,  59,  60,  61,  252, 253, 254, 255, 256, 257, 258, 259, 260, 261, 262, 263, 264, 265, 159, 160, 266, 267, 268,
    26,  63,  64,  65,  66,  67,  68,  69,  269, 270, 47,  48,  49,  50,  51,  52,  53,  54,  271,
};

void *cEffectPartikun::operator new(size_t size, void *memory) {
    return memory;
}

void cEffectPartikun::operator delete(void *memory) {}

cEffectPartikun::cEffectPartikun() {
    mDelay        = 0;
    mTextureBytes = 0;
}

cEffectPartikun::~cEffectPartikun() {}

void cEffectPartikun::UpdateRotation() {
    MtxFx33 rotation, transform;
    MTX_Identity33(&rotation);
    if (!(mParams.mFlags & 0x40) && mRotationY) {
        MTX_RotY33(&transform, FX_SinIdx(mRotationY), FX_CosIdx(mRotationY));
        MTX_Concat33(&transform, &rotation, &rotation);
    }
    if (mRotationX) {
        MTX_RotX33(&transform, FX_SinIdx(mRotationX), FX_CosIdx(mRotationX));
        MTX_Concat33(&transform, &rotation, &rotation);
    }
    if (mParams.mRotationY) {
        u16 angle = mParams.mRotationY;
        if (mMirror) {
            angle = 0x10000 - angle;
        }
        MTX_RotY33(&transform, FX_SinIdx(angle), FX_CosIdx(angle));
        MTX_Concat33(&transform, &rotation, &rotation);
    }
    if (mParams.mRotationX) {
        MTX_RotX33(&transform, FX_SinIdx(mParams.mRotationX), FX_CosIdx(mParams.mRotationX));
        MTX_Concat33(&transform, &rotation, &rotation);
    }
    if (mParams.mRotationZ) {
        MTX_RotZ33(&transform, FX_SinIdx(mParams.mRotationZ), FX_CosIdx(mParams.mRotationZ));
        MTX_Concat33(&transform, &rotation, &rotation);
    }
    mParticle.SetRotation(rotation);
}

inline void cEffectPartikun::LoadParticle(bool mirror, bool upload) {
    u32 index = mParams.mId;
    if (!(mParams.mFlags & 0x2000)) {
        index = this->GetResourceIndex(index);
    }
    mParticle.Load(index);
    if (upload) {
        cPtkResourceManager *manager = cPartikun::GetResources();
        manager->mTextures.UploadTextures(true);
        manager->mTextures.ClearPending(true);
    }
    mTextureBytes     = mParticle.mTextureBytes;
    mParticle.mMirror = mirror;
    mParticle.SetAlpha(mParams.mAlpha);
    mParticle.mScale       = mParams.mScale;
    mParticle.mDepthOffset = mParams.mDepthOffset;
    mParticle.mTransform   = (mParams.mFlags & 8) != 0;
    mParticle.mStartFrame  = mParams.mStartFrame;
    this->UpdateRotation();
}

void cEffectPartikun::Attach(EffectParams *params, u8 slot, const cVecFx32 &offset, u16 rotationX, u16 rotationY, bool mirror,
                             bool upload) {
    cEffect::Attach(params, slot, offset, rotationX, rotationY, mirror, upload);
    this->LoadParticle(mirror, upload);
}

void cEffectPartikun::Init(EffectParams *params, const VecFx32 &position, u16 rotationX, u16 rotationY, bool mirror,
                           bool upload) {
    cEffect::Init(params, position, rotationX, rotationY, mirror, upload);
    this->LoadParticle(mirror, upload);
}

void cEffectPartikun::Reset() {
    mParticle.Reset();
    cEffect::Reset();
}

bool cEffectPartikun::IsActive() {
    return cEffect::IsActive() && mParticle.IsActive();
}

void cEffectPartikun::Restart() {
    mParticle.Restart();
}

void cEffectPartikun::Stop() {
    mParticle.mStopped = true;
}

void cEffectPartikun::TogglePause() {
    mParticle.mPaused = !mParticle.mPaused;
}

void cEffectPartikun::SetAlpha(u8 alpha) {
    mParticle.SetAlpha(alpha);
}

cVecFx32 &cEffectPartikun::GetPosition() {
    return mParticle.GetPosition();
}

const cVecFx32 &cEffectPartikun::GetPosition() const {
    return mParticle.GetPosition();
}

bool cEffectPartikun::Update(fx32 elapsed) {
    if (mDelay > 0) {
        mDelay -= FX32_ONE;
        if (mDelay == 0) {
            this->TogglePause();
        }
    }
    if (!cEffect::Update(elapsed)) {
        return false;
    }
    mParticle.mScale       = mParams.mScale;
    mParticle.mDepthOffset = mParams.mDepthOffset;
    mParticle.mTransform   = (mParams.mFlags & 8) != 0;
    this->UpdateRotation();
    mParticle.Update(FX_MulInline(elapsed, mParams.mSpeed));
    return true;
}

void cEffectPartikun::Draw() {
    cBase3DScene *scene = cBase3DScene::GetCurrent();
    if (mParams.mFlags & 0x800) {
        mParticle.SetColor(mParams.mColor);
    } else {
        mParticle.SetColor(GetEffectColor(scene, mParams.mColor));
    }
    Renderer::GetInstance()->Add(&mParticle);
}

void cEffectPartikun::SetDelay(fx32 duration) {
    mDelay = duration;
    this->TogglePause();
}

u32 cEffectPartikun::GetResourceIndex(u32 index) {
    if (index != 0xFFFF) {
        index = sResourceIndices[index];
    }
    return index;
}

void cEffectPartikun::vfunc_58() {}

void cEffectPartikun::SetScale(const cVecFx32 &scale) {
    mParticle.mScale = scale.y;
}
