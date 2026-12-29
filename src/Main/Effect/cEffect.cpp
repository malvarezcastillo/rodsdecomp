#include "Character/cCharacter.hpp"
#include "Effect/EffectManager.hpp"

cEffect::cEffect() {
    mTextureBytes = 0;
    mRotationX = mRotationY = 0;
    mMirror                 = false;
    mAlpha                  = 31;
    mFlags                  = 0;
    mId                     = 0xFF;
    mSlot                   = 0;
    mCaster                 = 0xFF;
    mSkillId                = 0xFF;
}

cEffect::~cEffect() {}

void cEffect::vfunc_14(const cVecFx32 &position) {
    this->GetPosition() = position;
}

void cEffect::SetScale(const cVecFx32 &scale) {}

void cEffect::Init(EffectParams *params, const VecFx32 &position, u16 rotationX, u16 rotationY, bool mirror, bool upload) {
    mParams    = *params;
    mRotationX = rotationX;
    mRotationY = rotationY;
    mMirror    = mirror;
    this->GetPosition().Set(position);
}

void cEffect::Attach(EffectParams *params, u8 slot, const cVecFx32 &offset, u16 rotationX, u16 rotationY, bool mirror,
                     bool upload) {
    mParams    = *params;
    mRotationX = rotationX;
    mRotationY = rotationY;
    mMirror    = mirror;
    mSlot      = slot;
    mOffset.Set(offset);
    cVecFx32 position;
    cCharacter *character = data_020ddb08->GetCharacter(slot);
    position.Set(0, 0, 0);
    if (character) {
        position.Set(character->GetPosition());
        position.Add(mOffset);
    }
    this->GetPosition() = position;
}

void cEffect::Reset() {
    mTextureBytes = 0;
}

bool cEffect::IsActive() {
    return !mFinished;
}

void cEffect::Restart() {}

void cEffect::Stop() {}

void cEffect::TogglePause() {}

void cEffect::ApplyAlpha() {
    int visible = 0;
    int alpha;
    u8 base;
    u8 factor = mAlpha;
    base      = mParams.mAlpha;
    if (factor && base) {
        visible = 1;
    }
    alpha = visible ? (factor + 1) * base / 32 : 0;
    this->SetAlpha(alpha);
}

void cEffect::SetAlpha(u8 alpha) {}

void cEffect::SetLifetime(fx32 duration) {
    mFading   = true;
    mLifetime = duration;
    mTime     = 0;
}

bool cEffect::Update(fx32 elapsed) {
    if (!this->IsActive()) {
        if (!mFinished && (mParams.mFlags & 1)) {
            this->Restart();
        } else {
            return false;
        }
    }
    if (mFading) {
        mTime += elapsed;
        if (mTime < mLifetime) {
            mAlpha = (mLifetime - mTime) * 31 / mLifetime;
        } else {
            mAlpha    = 0;
            mFinished = true;
        }
    }
    if (mParams.mFlags & 0x1000) {
        cCharacter *character = data_020ddb08->GetCharacter(mSlot);
        if (character) {
            cVecFx32 position;
            position.Set(character->GetPosition());
            position.Add(mOffset);
            this->vfunc_14(position);
        }
    }
    this->ApplyAlpha();
    return true;
}

void cEffect::vfunc_54(fx32 duration) {}
