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

template <class T, unsigned long Signature> cG2DFile<T, Signature>::cG2DFile() {
    mSignature = Signature;
    mData      = NULL;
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

template <class T, unsigned long Signature> bool cG2DFile<T, Signature>::LoadData(const void *src) {
    switch (Compression::GetType(src)) {
        case Compression::LZ:
        case Compression::Huffman:
        case Compression::RL:
            if (!mBuffer.Allocate(Compression::GetSize(src), 4)) {
                return false;
            }
            Compression::Decompress(mBuffer.mData, src);
            break;
        default:
            u32 size = ((const NNSG2dBinaryFileHeader *) src)->fileSize;
            if (!mBuffer.Allocate(size, 4)) {
                return false;
            }
            MI_CpuCopy8(src, mBuffer.mData, size);
            break;
    }
    if (UnpackG2D(mBuffer.mData, &mData)) {
        return true;
    }
    Free();
    return false;
}

template <class T, unsigned long Signature> void cG2DFile<T, Signature>::Free() {
    mData = NULL;
    mBuffer.Free();
}

template <class T, unsigned long Signature> bool cG2DFile<T, Signature>::Load(const char *path) {
    cFile file;
    if (file.Open(path) && mBuffer.Load(path)) {
        if (((NNSG2dBinaryFileHeader *) mBuffer.mData)->signature == mSignature && UnpackG2D(mBuffer.mData, &mData)) {
            return true;
        }
        Free();
    }
    return false;
}
