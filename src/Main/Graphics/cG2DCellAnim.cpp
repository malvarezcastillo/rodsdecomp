#include "Graphics/cG2DCellAnim.hpp"

cG2DCellAnim::cG2DCellAnim() {
    this->Reset();
}

cG2DCellAnim::~cG2DCellAnim() {}

void cG2DCellAnim::Init(const NNSG2dCellDataBank *cells, const NNSG2dAnimBankData *animations, const Transfer *transfer) {
    mCells      = cells;
    mAnimations = animations;
    mTransfer   = transfer;
    mSequence   = 0xffff;
}

void cG2DCellAnim::Reset() {
    mCells      = NULL;
    mAnimations = NULL;
    mTransfer   = NULL;
    mSequence   = 0xffff;
}

void cG2DCellAnim::SetSequence(u16 index, bool restart) {
    if (mSequence == 0xffff) {
        const NNSG2dAnimSequence *seq = NNS_G2dGetAnimSequenceByIdx(mAnimations, index);
        if (!mTransfer) {
            NNS_G2dInitCellAnimation(&mAnimation, seq, mCells);
        } else {
            NNS_G2dInitCellAnimationVramTransfered(&mAnimation, seq, mCells, mTransfer->handle, mTransfer->dst3D,
                                                   mTransfer->dstMain, mTransfer->dstSub, mTransfer->ncgr, mTransfer->ncbr,
                                                   mTransfer->size);
        }
    } else {
        if (mSequence != index) {
            const NNSG2dAnimSequence *seq = NNS_G2dGetAnimSequenceByIdx(mAnimations, index);
            if (restart) {
                NNS_G2dSetCellAnimationSequence(&mAnimation, seq);
            } else {
                NNS_G2dSetCellAnimationSequenceNoReset(&mAnimation, seq);
            }
        }
        if (restart) {
            NNS_G2dRestartCellAnimation(&mAnimation);
        }
    }
    mSequence = index;
}

const NNSG2dAnimSequence *cG2DCellAnim::GetSequence() const {
    if (!mAnimations || mSequence == 0xffff) {
        return NULL;
    }
    return NNS_G2dGetAnimSequenceByIdx(mAnimations, mSequence);
}

bool cG2DCellAnim::IsActive() const {
    return NNS_G2dIsAnimCtrlActive(&mAnimation.animCtrl);
}
