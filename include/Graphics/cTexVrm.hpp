#pragma once

#include "System/Nitro.hpp"
#include "System/cAreaBlockManager.hpp"

#include <nnsys/gfd.h>

class cTexVrmBlk : public cAreaBlock {
    /* 18 */
};

class cTexVrmHeap : public cAreaBlockManager {
public:
    /* 20 */ cTexVrmBlk *mBlocks;
    /* 24 */ u32 mBlockCount;
    /* 28 */ cTexVrmBlk *mFree;
    /* 2C */

    cTexVrmHeap();
    virtual ~cTexVrmHeap();

    void PushFree(cTexVrmBlk *block);
    cTexVrmBlk *PopFree();
    bool Init(u32 blockCount);
    void Destroy();
    cTexVrmBlk *Allocate(u32 size, s32 alignment);
    int Free(cTexVrmBlk *block);
    cTexVrmBlk *FindBlock(u32 start, u32 size);
    u32 GetUsedSize() const;
};

class cTexVrmMngr : public cAreaBlockManager {
public:
    /* 20 */ cTexVrmHeap *mHeaps;
    /* 24 */ u32 mHeapCount;
    /* 28 */ u32 mCurrentHeap;
    /* 2C */ OSMutex mMutex;
    /* 44 */

    cTexVrmMngr();
    virtual ~cTexVrmMngr();
    virtual bool Init(u32 size, u32 heapCount);
    virtual void Destroy();
    bool InitHeap(u32 index, u32 size, u32 blockCount);
    cTexVrmHeap *GetCurrentHeap();
    void SetCurrentHeap(u32 index);
    cTexVrmHeap *FindHeap(u32 start, u32 size);
    void Lock();
    void Unlock();
};

class cTexPixVrmMngr : public cTexVrmMngr {
public:
    /* 44 */ cTexPixVrmMngr *mPrevious;
    /* 48 */ NNSGfdFuncAllocTexVram mPreviousAlloc;
    /* 4C */ NNSGfdFuncFreeTexVram mPreviousFree;
    /* 50 */

    cTexPixVrmMngr();
    virtual ~cTexPixVrmMngr();
    void InstallAlloc();
    void InstallFree();
    void RestoreAlloc();
    void RestoreFree();
    virtual bool Init(u32 size, u32 heapCount);
    virtual void Destroy();
    static NNSGfdTexKey AllocTex(u32 size, BOOL is4x4, u32 opt);
    static int FreeTex(NNSGfdTexKey key);
    static cTexPixVrmMngr *GetInstance();
    static void DestroyInstance();
};

class cTexPltVrmMngr : public cTexVrmMngr {
public:
    /* 44 */ cTexPltVrmMngr *mPrevious;
    /* 48 */ NNSGfdFuncAllocPlttVram mPreviousAlloc;
    /* 4C */ NNSGfdFuncFreePlttVram mPreviousFree;
    /* 50 */

    cTexPltVrmMngr();
    virtual ~cTexPltVrmMngr();
    void InstallAlloc();
    void InstallFree();
    void RestoreAlloc();
    void RestoreFree();
    virtual bool Init(u32 size, u32 heapCount);
    virtual void Destroy();
    static NNSGfdPlttKey AllocPltt(u32 size, BOOL is4Pltt, u32 opt);
    static int FreePltt(NNSGfdPlttKey key);
    static cTexPltVrmMngr *GetInstance();
    static void DestroyInstance();
};
