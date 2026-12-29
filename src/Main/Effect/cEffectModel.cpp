#include "Effect/cEffectModel.hpp"
#include "Effect/EffectColor.hpp"
#include "Graphics/Renderer.hpp"

#pragma thumb on

void *cEffectModel::operator new(size_t size, void *memory) {
    return memory;
}

void cEffectModel::operator delete(void *memory) {}

cEffectModel::Model::Model() :
    mDepthOffset(0) {}

void cEffectModel::Model::UpdateDistance() {
    const VecFx32 &position = this->GetPosition();
    const VecFx32 *camera   = NNS_G3dGlbGetCameraPos();
    fx32 x                  = camera->x - position.x;
    fx32 y                  = camera->y - position.y;
    fx32 z                  = camera->z - (position.z + mDepthOffset);
    mDistanceSquared        = (s64) x * x + (s64) y * y + (s64) z * z;
}

void cEffectModel::Model::Draw(DisplayList *manager) {
    if (mDepthOffset) {
        const Model *model = this;
        cVecFx32 offset    = model->GetPosition();
        MTX_MultVec43(&offset, NNS_G3dGlbGetCameraMtx(), &offset);
        offset.z += mDepthOffset;
        MTX_MultVec43(&offset, NNS_G3dGlbGetInvCameraMtx(), &offset);
        offset.Subtract(model->GetPosition());
        NNS_G3dGeTranslate(offset.x, offset.y, offset.z);
    }
    cModel::Draw(manager);
}

cEffectModel::cEffectModel() {
    mTextureBytes = 0;
}

cEffectModel::~cEffectModel() {}

void cEffectModel::UpdateRotation() {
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
        MTX_RotY33(&transform, FX_SinIdx(mParams.mRotationY), FX_CosIdx(mParams.mRotationY));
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
    mModel.mRotation = rotation;
}

inline void cEffectModel::ApplyScale() {
    cVecFx32 &scale = mModel.mScale;
    if (!(mParams.mFlags & 0x80)) {
        scale.x = mParams.mScale;
    }
    if (!(mParams.mFlags & 0x100)) {
        scale.y = mParams.mScale;
    }
    if (!(mParams.mFlags & 0x200)) {
        scale.z = mParams.mScale;
    }
    mModel.mDepthOffset = mParams.mDepthOffset;
}

inline void cEffectModel::ApplyFlags() {
    mModel.mSkipBoxTest = (mParams.mFlags & 0x20) != 0;
    if (mParams.mFlags & 0x400) {
        mModel.mTranslucent = true;
    }
}

void cEffectModel::Init(EffectParams *params, const VecFx32 &position, u16 rotationX, u16 rotationY, bool mirror,
                        bool upload) {
    cEffect::Init(params, position, rotationX, rotationY, mirror, upload);
    mParams.mFlags |= 0x800;
    u32 type                       = mParams.mModelType;
    cModelResourceManager *manager = cModelResourceManager::Create(type);
    manager->Acquire(mParams.mId);
    if (upload) {
        manager->UploadTextures(true);
        manager->ClearPending(true);
    }
    mModel.Init(type, mParams.mId, 0);
    mModel.SetMotion(0);
    mModel.Play();
    this->ApplyScale();
    mModel.Advance(mParams.mStartFrame << FX32_SHIFT);
    this->ApplyFlags();
    this->UpdateRotation();
}

void cEffectModel::Reset() {
    u32 type;
    u8 index = mModel.mResourceIndex;
    if (index != 0xFF) {
        type = mModel.mTypeIndex;
        mModel.Reset();
        cModelResourceManager *manager = cModelResourceManager::Get(type);
        if (manager) {
            manager->Release(index);
            if (!manager->CountLoaded()) {
                cModelResourceManager::Delete(type);
            }
        }
    }
}

bool cEffectModel::IsActive() {
    return cEffect::IsActive() && (!mModel.mDuration || mModel.mPlaying);
}

void cEffectModel::Restart() {
    mModel.Stop();
    mModel.Play();
}

void cEffectModel::Stop() {
    mModel.Stop();
}

void cEffectModel::TogglePause() {
    mModel.TogglePause();
}

void cEffectModel::SetAlpha(u8 alpha) {
    mModel.mAlpha = alpha;
}

cVecFx32 &cEffectModel::GetPosition() {
    return mModel.GetPosition();
}

const cVecFx32 &cEffectModel::GetPosition() const {
    return mModel.GetPosition();
}

bool cEffectModel::Update(fx32 elapsed) {
    if (!cEffect::Update(elapsed)) {
        return false;
    }
    this->ApplyScale();
    this->ApplyFlags();
    this->UpdateRotation();
    mModel.Advance(FX_MulInline(elapsed, mParams.mSpeed));
    return true;
}

void cEffectModel::Draw() {
    cBase3DScene *scene = cBase3DScene::GetCurrent();
    if (mParams.mFlags & 0x800) {
        mModel.mColor = mParams.mColor;
    } else {
        mModel.mColor = GetEffectColor(scene, mParams.mColor);
    }
    Renderer::GetInstance()->Add(&mModel);
}

void cEffectModel::vfunc_58() {}
