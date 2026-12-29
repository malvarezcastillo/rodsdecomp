#include "Graphics/cCellPack.hpp"
#include "System/Compression.hpp"
#include "System/cFile.hpp"

// Fake match: without the array deletions the three complete destructors are missing here in ARM mode.
// This wrapper itself is discarded.
void DeleteCellFiles(cCepkAnim::CharacterFile *characters, cCepkAnim::CellFile *cells, cCepkAnim::AnimationFile *animations) {
    delete[] characters;
    delete[] cells;
    delete[] animations;
}

static inline void FreeCellFiles(cCepkAnim::CharacterFile &characters, cCepkAnim::CellFile &cells,
                                 cCepkAnim::AnimationFile &animations) {
    characters.Free();
    cells.Free();
    animations.Free();
}

#pragma thumb on

cCepkAnim::cCepkAnim() {
    mPack         = NULL;
    mSequence     = 0;
    mFrame        = 0;
    mEntry        = 0;
    mRemaining    = 0;
    mLoops        = 0;
    mNextSequence = -1;
    mElapsed      = 0;
    mSpeed        = FX32_ONE;
}
cCepkAnim::~cCepkAnim() {
    FreeCellFiles(mCharacters, mCells, mAnimations);
}

bool cCepkAnim::Update(fx32 elapsed) {
    bool changed = false;
    int previous = mEntry;
    mRemaining -= FX_MUL(elapsed, mSpeed);
    mElapsed += FX_MUL(elapsed, mSpeed);
    while (mRemaining <= 0) {
        cCellPack::Frame *frame = mPack->GetFrame(mFrame + 1);
        switch (frame->entry) {
            case -1:
                mRemaining = FX32_ONE;
                mLoops     = 1;
                break;
            case -2:
                mFrame = *mPack->GetSequence(mSequence);
                frame  = mPack->GetFrame(mFrame);
                mRemaining += frame->duration;
                mEntry = frame->entry;
                ++mLoops;
                mElapsed = 0;
                break;
            default:
                mRemaining += frame->duration;
                mEntry = frame->entry;
                ++mFrame;
                break;
        }
    }
    if (previous != mEntry) {
        LoadEntry();
        changed = true;
    }
    return changed;
}

bool cCepkAnim::SetSequence(int index, fx32 elapsed) {
    mNextSequence           = -1;
    mSequence               = index;
    bool result             = false;
    mFrame                  = *mPack->GetSequence(mSequence);
    cCellPack::Frame *frame = mPack->GetFrame(mFrame);
    mLoops                  = 0;
    mEntry                  = frame->entry;
    mRemaining              = frame->duration - elapsed;
    mElapsed                = 0;
    Update(0);
    if (mEntry == frame->entry) {
        LoadEntry();
        result = true;
    }
    return result;
}

void cCepkAnim::LoadEntry() {
    cCellPack::Entry *entry = GetEntry();
    mCharacters.LoadData(entry->characters);
    mCells.LoadData(entry->cells);
    mAnimations.LoadData(entry->animations);
}

#include "Graphics/cG2DFileImpl.hpp"
