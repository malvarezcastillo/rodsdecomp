#include "Map/FieldCursor.hpp"
#include "System/Memory.hpp"

#pragma thumb on

static FieldCursor *sInstance;

FieldCursor::FieldCursor() {}

FieldCursor *FieldCursor::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) FieldCursor();
    }
    return sInstance;
}

void FieldCursor::Init() {
    mPosition.Set(0, 0, 0);
    mUnit        = 0xff;
    mSequence    = -1;
    mUnk_18      = 0;
    mUnk_1A      = 0;
    mUnk_88      = true;
    mUnk_8C      = 0;
    mTouchActive = false;
    mTouchX      = 0;
    mTouchY      = 0;
    mX           = 0;
    mY           = 0;
}

void FieldCursor::InitAnimation(MenuCells *cells, MenuAnimations *animations) {
    mAnimation.Init(cells->mData, animations->mData, NULL);
    if (mSequence == -1) {
        mAnimation.SetSequence(0, true);
    } else {
        mAnimation.SetSequence(mSequence, true);
    }
}

void FieldCursor::SetPosition(const cVecFx32 &position, s32 sequence, bool start) {
    mPosition.Set(position);
    mSequence = sequence;
    mUnit     = 0xff;
    if (start) {
        mAnimation.SetSequence(sequence, true);
    }
}

void FieldCursor::SetUnit(u8 slot, s32 sequence, bool start) {
    mUnit     = slot;
    mSequence = sequence;
    if (start) {
        mAnimation.SetSequence(sequence, true);
    }
}

void FieldCursor::SetPosition(u8 x, u8 y, s32 sequence) {
    mX        = x;
    mY        = y;
    mSequence = sequence;
    mAnimation.SetSequence(sequence, true);
}

void FieldCursor::Reset() {
    mPosition.Set(0, 0, 0);
    mUnit     = 0xff;
    mSequence = -1;
}

void FieldCursor::SetTouch(u8 x, u8 y) {
    mTouchActive = true;
    mUnk_8C      = 0;
    mTouchX      = x;
    mTouchY      = y;
    mAnimation.SetSequence(1, true);
}

void FieldCursor::GetTouch(u8 *x, u8 *y) {
    *x = mTouchX;
    *y = mTouchY;
}

void FieldCursor::ClearTouch() {
    mTouchActive = false;
    mUnk_8C      = 0;
    mTouchX      = 0;
    mTouchY      = 0;
    mAnimation.SetSequence(0, true);
}
