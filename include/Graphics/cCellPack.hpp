#pragma once

#include "Graphics/cG2DFile.hpp"

class cCellPack {
public:
    struct Header {
        /* 00 */ u32 signature;
        /* 04 */ s32 sequenceCount;
        /* 08 */ s32 frameCount;
        /* 0C */ s32 entryCount;
        /* 10 */
    };

    struct Frame {
        /* 00 */ s32 entry;
        /* 04 */ fx32 duration;
        /* 08 */
    };

    struct Entry {
        /* 00 */ void *characters;
        /* 04 */ u32 characterSize;
        /* 08 */ void *cells;
        /* 0C */ u32 cellSize;
        /* 10 */ void *animations;
        /* 14 */ u32 animationSize;
        /* 18 */
    };

    /* 00 (vtable) */
    /* 04 */ cBuffer mBuffer;
    /* 10 */ Header *mHeader;
    /* 14 */ u32 mSize;
    /* 18 */ s32 *mSequences;
    /* 1C */ Frame *mFrames;
    /* 20 */ Entry *mEntries;
    /* 24 */

    cCellPack();
    virtual ~cCellPack();
    virtual bool LoadData(void *data, u32 size);
    virtual bool Load(const char *path);
    virtual void Free();
    virtual Header *GetHeader() {
        return mHeader;
    }
    virtual s32 *GetSequence(int index) {
        return &mSequences[index];
    }
    virtual Frame *GetFrame(int index) {
        return &mFrames[index];
    }
    virtual Entry *GetEntry(int index) {
        return &mEntries[index];
    }
};

class cCepkAnim {
public:
    /* 00 (vtable) */
    /* 04 */ cCellPack *mPack;
    /* 08 */ s32 mSequence;
    /* 0C */ s32 mFrame;
    /* 10 */ s32 mEntry;
    /* 14 */ fx32 mRemaining;
    /* 18 */ u32 mUnk_18;
    /* 1C */ cG2DFile<NNSG2dCharacterData, NNS_G2D_BINFILE_SIG_CHARACTERDATA> mCharacters;
    /* 34 */ cG2DFile<NNSG2dCellDataBank, NNS_G2D_BINFILE_SIG_CELL> mCells;
    /* 4C */ cG2DFile<NNSG2dAnimBankData, NNS_G2D_BINFILE_SIG_CELLANIM> mAnimations;
    /* 64 */ s32 mUnk_64;
    /* 68 */ s32 mUnk_68;
    /* 6C */ fx32 mSpeed;
    /* 70 */

    cCepkAnim();
    virtual ~cCepkAnim();
    virtual bool Update(fx32 elapsed);
    virtual void SetPack(cCellPack *pack) {
        mPack = pack;
    }
    virtual bool SetSequence(int index, fx32 elapsed);
    virtual int GetSequence() const {
        return mSequence;
    }
    virtual u32 vfunc_18() const {
        return mUnk_18;
    }
    virtual s32 vfunc_1C() const {
        return mUnk_64;
    }
    virtual cCellPack::Entry *GetEntry() {
        return mPack->GetEntry(mEntry);
    }
    virtual NNSG2dCellDataBank *GetCellBank() {
        return mCells.mData;
    }
    virtual NNSG2dAnimBankData *GetAnimBank() {
        return mAnimations.mData;
    }
    virtual NNSG2dCharacterData *GetCharData() {
        return mCharacters.mData;
    }
    virtual s32 vfunc_30() const {
        return mUnk_68;
    }
    virtual void vfunc_34(s32 value) {
        mUnk_68 = value;
    }
    virtual void SetSpeed(fx32 speed) {
        mSpeed = speed;
    }
    void LoadEntry();
};
