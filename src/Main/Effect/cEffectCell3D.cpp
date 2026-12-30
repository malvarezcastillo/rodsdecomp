#include "Effect/cEffectCell3D.hpp"
#include "Effect/EffectColor.hpp"
#include "Graphics/Renderer.hpp"

#pragma thumb on

void *cEffectCell3D::operator new(size_t size, void *memory) {
    return memory;
}

void cEffectCell3D::operator delete(void *memory) {}

cEffectCell3D::cEffectCell3D() {
    mTextureBytes = 0;
}

cEffectCell3D::~cEffectCell3D() {}

void cEffectCell3D::Init(EffectParams *params, const VecFx32 &position, u16 rotationX, u16 rotationY, bool mirror,
                         bool upload) {}

void cEffectCell3D::Attach(EffectParams *params, u8 slot, const cVecFx32 &offset, u16 rotationX, u16 rotationY, bool mirror,
                           bool upload) {
    cEffect::Attach(params, slot, offset, rotationX, rotationY, mirror, upload);
    u32 id = params->mModelType;
    mCell.LoadPalette(4, id, 6, 0);
    mCell.LoadFiles(4, id, 6, 0, 0, 0);
    if (upload) {
        mCell.UploadTexture();
    }
    mCell.AllocateTexture(id, 6, 0, 0);
    int angle = RoundDirection(params->mRotationY + rotationY);
    mCell.SetAnimation(0, (angle & 0xFFFF) / 0x2000, 0);
    mCell.mAlpha      = params->mAlpha;
    mCell.mDrawShadow = !(params->mFlags & 2);
    mCell.mDrawSprite = !(params->mFlags & 4);
    mCell.mOffset.z   = params->mDepthOffset;
    mCell.Tick(params->mStartFrame << FX32_SHIFT);
}

void cEffectCell3D::Reset() {
    u32 kind = mCell.mKind;
    if (kind != 0xFFFF) {
        mCell.FreeTexture();
        if (kind != 0xFFFF) {
            mCell.FreeFiles();
            mCell.FreePalette();
            cEffect::Reset();
        }
    }
}

bool cEffectCell3D::IsActive() {
    return cEffect::IsActive() && mCell.IsActive();
}

void cEffectCell3D::Restart() {
    mCell.Restart();
}

void cEffectCell3D::Stop() {
    mCell.Stop();
}

void cEffectCell3D::TogglePause() {
    mCell.mPaused = !mCell.mPaused;
}

void cEffectCell3D::SetAlpha(u8 alpha) {
    mCell.mAlpha = alpha;
}

cVecFx32 &cEffectCell3D::GetPosition() {
    return mCell.GetPosition();
}

const cVecFx32 &cEffectCell3D::GetPosition() const {
    return mCell.GetPosition();
}

void cEffectCell3D::SetScale(const cVecFx32 &scale) {
    mCell.GetScale() = scale;
}

bool cEffectCell3D::Update(fx32 elapsed) {
    if (!cEffect::Update(elapsed)) {
        return false;
    }
    mCell.mDrawShadow = !(mParams.mFlags & 2);
    mCell.mDrawSprite = !(mParams.mFlags & 4);
    mCell.mOffset.z   = mParams.mDepthOffset;
    mCell.Tick(FX_MulInline(elapsed, mParams.mSpeed));
    return true;
}

void cEffectCell3D::Draw() {
    cBase3DScene *scene = cBase3DScene::GetCurrent();
    if (mParams.mFlags & 0x800) {
        mCell.mColor = mParams.mColor;
    } else {
        mCell.mColor = GetEffectColor(scene, mParams.mColor);
    }
    Renderer::GetInstance()->Add(&mCell);
}

void cEffectCell3D::UploadTexture(bool beginEnd) {
    if (beginEnd) {
        GX_BeginLoadTex();
        GX_BeginLoadTexPltt();
    }
    if (mCell.mKind != 0xFFFF) {
        mCell.UploadTexture();
    }
    if (beginEnd) {
        GX_EndLoadTex();
        GX_EndLoadTexPltt();
    }
}

void cEffect::vfunc_58() {}

cVecFx32 &cEffect::GetMovementScale() {
    return mScale;
}

cVecFx32 &cEffect::GetScale() {
    return mScale;
}
