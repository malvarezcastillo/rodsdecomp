#include "Graphics/cTexVrm.hpp"
#include "System/Memory.hpp"

static cTexPixVrmMngr *sPixInstance;
static cTexPixVrmMngr *sCurrentPix;
static cTexPltVrmMngr *sPltInstance;
static cTexPltVrmMngr *sCurrentPlt;

cTexVrmHeap::cTexVrmHeap() :
    mBlocks(NULL),
    mBlockCount(0),
    mFree(NULL) {}

cTexVrmHeap::~cTexVrmHeap() {
    this->Destroy();
}

void cTexVrmHeap::PushFree(cTexVrmBlk *block) {
    if (mFree) {
        mFree->InsertBefore(block);
    }
    mFree = block;
}

cTexVrmBlk *cTexVrmHeap::PopFree() {
    cTexVrmBlk *block = mFree;
    if (!block) {
        return NULL;
    }
    mFree = static_cast<cTexVrmBlk *>(block->mNext);
    block->Unlink();
    return block;
}

bool cTexVrmHeap::Init(u32 blockCount) {
    cTexVrmBlk *blocks = new(0, NULL, 0) cTexVrmBlk[blockCount];
    if (!blocks) {
        return false;
    }
    mBlocks     = blocks;
    mBlockCount = blockCount;
    mFree       = blocks;
    for (u32 i = 1; i < blockCount; i++) {
        blocks[i - 1].InsertAfter(&blocks[i]);
    }
    return true;
}

void cTexVrmHeap::Destroy() {
    if (mBlocks) {
        delete[] mBlocks;
        mBlocks     = NULL;
        mBlockCount = 0;
        mFree       = NULL;
    }
}

cTexVrmBlk *cTexVrmHeap::Allocate(u32 size, s32 alignment) {
    cTexVrmBlk *block = this->PopFree();
    bool result       = cAreaBlockManager::Allocate(block, size, alignment, mStart, mSize);
    this->GetUsedSize();
    if (result) {
        return block;
    }
    this->PushFree(block);
    return NULL;
}

int cTexVrmHeap::Free(cTexVrmBlk *block) {
    if (block->mManager != this) {
        return -1;
    }
    block->Release();
    this->PushFree(block);
    return 0;
}

cTexVrmBlk *cTexVrmHeap::FindBlock(u32 start, u32 size) {
    u32 end = mStart + mSize;
    if (start < mStart || end < start + size) {
        return NULL;
    }
    for (cAreaBlock *block = mHead; block; block = static_cast<cAreaBlock *>(block->mNext)) {
        if (start == block->mStart && size == block->mSize) {
            return static_cast<cTexVrmBlk *>(block);
        }
    }
    return NULL;
}

u32 cTexVrmHeap::GetUsedSize() const {
    u32 size = 0;
    for (cAreaBlock *block = mHead; block; block = static_cast<cAreaBlock *>(block->mNext)) {
        size += block->mSize;
    }
    return size;
}

cTexVrmMngr::cTexVrmMngr() :
    mHeaps(NULL),
    mHeapCount(0),
    mCurrentHeap(-1) {
    OS_InitMutex(&mMutex);
}

cTexVrmMngr::~cTexVrmMngr() {}

bool cTexVrmMngr::Init(u32 size, u32 heapCount) {
    this->Lock();
    this->SetRange(0, size);
    cTexVrmHeap *heaps = new(0, NULL, 0) cTexVrmHeap[heapCount];
    if (!heaps) {
        return false;
    }
    mHeaps     = heaps;
    mHeapCount = heapCount;
    this->Unlock();
    return true;
}

void cTexVrmMngr::Destroy() {
    this->Lock();
    if (mHeaps) {
        this->Clear();
        delete[] mHeaps;
        mHeaps     = NULL;
        mHeapCount = 0;
    }
    this->Unlock();
}

bool cTexVrmMngr::InitHeap(u32 index, u32 size, u32 blockCount) {
    this->Lock();
    cTexVrmHeap *heap = &mHeaps[index];
    bool result       = this->Allocate(heap, size, 16, mStart, mSize);
    if (result) {
        result = heap->Init(blockCount);
        if (!result) {
            heap->Destroy();
        }
    }
    this->Unlock();
    return result;
}

cTexVrmHeap *cTexVrmMngr::GetCurrentHeap() {
    return &mHeaps[mCurrentHeap];
}

void cTexVrmMngr::SetCurrentHeap(u32 index) {
    this->Lock();
    mCurrentHeap = index;
    this->Unlock();
}

cTexVrmHeap *cTexVrmMngr::FindHeap(u32 start, u32 size) {
    cTexVrmHeap *heap = NULL;
    this->Lock();
    u32 end = mStart + mSize;
    if (start >= mStart && end >= start + size) {
        for (heap = static_cast<cTexVrmHeap *>(mHead); heap; heap = static_cast<cTexVrmHeap *>(heap->mNext)) {
            u32 heapEnd = heap->mStart + heap->mSize;
            if (start >= heap->mStart && heapEnd >= start + size) {
                break;
            }
        }
    }
    this->Unlock();
    return heap;
}

void cTexVrmMngr::Lock() {
    OS_LockMutex(&mMutex);
}

void cTexVrmMngr::Unlock() {
    OS_UnlockMutex(&mMutex);
}

cTexPixVrmMngr::cTexPixVrmMngr() :
    mPrevious(NULL),
    mPreviousAlloc(NULL),
    mPreviousFree(NULL) {}

cTexPixVrmMngr::~cTexPixVrmMngr() {
    this->Destroy();
}

void cTexPixVrmMngr::InstallAlloc() {
    this->Lock();
    mPreviousAlloc                 = NNS_GfdDefaultFuncAllocTexVram;
    NNS_GfdDefaultFuncAllocTexVram = AllocTex;
    this->Unlock();
}

void cTexPixVrmMngr::InstallFree() {
    this->Lock();
    mPreviousFree                 = NNS_GfdDefaultFuncFreeTexVram;
    NNS_GfdDefaultFuncFreeTexVram = FreeTex;
    this->Unlock();
}

void cTexPixVrmMngr::RestoreAlloc() {
    this->Lock();
    if (NNS_GfdDefaultFuncAllocTexVram == AllocTex) {
        NNS_GfdDefaultFuncAllocTexVram = mPreviousAlloc;
        mPreviousAlloc                 = NULL;
    }
    this->Unlock();
}

void cTexPixVrmMngr::RestoreFree() {
    this->Lock();
    if (NNS_GfdDefaultFuncFreeTexVram == FreeTex) {
        NNS_GfdDefaultFuncFreeTexVram = mPreviousFree;
        mPreviousFree                 = NULL;
    }
    this->Unlock();
}

bool cTexPixVrmMngr::Init(u32 size, u32 heapCount) {
    this->Lock();
    bool result = cTexVrmMngr::Init(size, heapCount);
    if (result) {
        mPrevious   = sCurrentPix;
        sCurrentPix = this;
        this->InstallAlloc();
        this->InstallFree();
    }
    this->Unlock();
    return result;
}

void cTexPixVrmMngr::Destroy() {
    this->Lock();
    this->RestoreAlloc();
    this->RestoreFree();
    if (sCurrentPix == this) {
        sCurrentPix = mPrevious;
        mPrevious   = NULL;
    }
    cTexVrmMngr::Destroy();
    this->Unlock();
}

NNSGfdTexKey cTexPixVrmMngr::AllocTex(u32 size, BOOL is4x4, u32 opt) {
    cTexPixVrmMngr *manager = sCurrentPix;
    NNSGfdTexKey key        = 0;
    manager->Lock();
    cTexVrmBlk *block = manager->GetCurrentHeap()->Allocate(size, 16);
    if (block) {
        key = NNS_GfdMakeTexKey(block->mStart, block->mSize, FALSE);
    }
    manager->Unlock();
    return key;
}

int cTexPixVrmMngr::FreeTex(NNSGfdTexKey key) {
    int result           = -1;
    cTexVrmMngr *manager = sCurrentPix;
    manager->Lock();
    u32 size          = NNS_GfdGetTexKeySize(key);
    u32 start         = NNS_GfdGetTexKeyAddr(key);
    cTexVrmHeap *heap = manager->FindHeap(start, size);
    if (heap) {
        cTexVrmBlk *block = heap->FindBlock(start, size);
        if (block) {
            result = heap->Free(block);
        }
    }
    manager->Unlock();
    return result;
}

cTexPixVrmMngr *cTexPixVrmMngr::GetInstance() {
    if (!sPixInstance) {
        sPixInstance = new(0, NULL, 0) cTexPixVrmMngr();
    }
    return sPixInstance;
}

void cTexPixVrmMngr::DestroyInstance() {
    if (sPixInstance) {
        delete sPixInstance;
        sPixInstance = NULL;
    }
}

cTexPltVrmMngr::cTexPltVrmMngr() :
    mPrevious(NULL),
    mPreviousAlloc(NULL),
    mPreviousFree(NULL) {}

cTexPltVrmMngr::~cTexPltVrmMngr() {
    this->Destroy();
}

void cTexPltVrmMngr::InstallAlloc() {
    this->Lock();
    mPreviousAlloc                  = NNS_GfdDefaultFuncAllocPlttVram;
    NNS_GfdDefaultFuncAllocPlttVram = AllocPltt;
    this->Unlock();
}

void cTexPltVrmMngr::InstallFree() {
    this->Lock();
    mPreviousFree                  = NNS_GfdDefaultFuncFreePlttVram;
    NNS_GfdDefaultFuncFreePlttVram = FreePltt;
    this->Unlock();
}

void cTexPltVrmMngr::RestoreAlloc() {
    this->Lock();
    if (NNS_GfdDefaultFuncAllocPlttVram == AllocPltt) {
        NNS_GfdDefaultFuncAllocPlttVram = mPreviousAlloc;
        mPreviousAlloc                  = NULL;
    }
    this->Unlock();
}

void cTexPltVrmMngr::RestoreFree() {
    this->Lock();
    if (NNS_GfdDefaultFuncFreePlttVram == FreePltt) {
        NNS_GfdDefaultFuncFreePlttVram = mPreviousFree;
        mPreviousFree                  = NULL;
    }
    this->Unlock();
}

bool cTexPltVrmMngr::Init(u32 size, u32 heapCount) {
    this->Lock();
    bool result = cTexVrmMngr::Init(size, heapCount);
    if (result) {
        mPrevious   = sCurrentPlt;
        sCurrentPlt = this;
        this->InstallAlloc();
        this->InstallFree();
    }
    this->Unlock();
    return result;
}

void cTexPltVrmMngr::Destroy() {
    this->Lock();
    this->RestoreAlloc();
    this->RestoreFree();
    if (sCurrentPlt == this) {
        sCurrentPlt = mPrevious;
        mPrevious   = NULL;
    }
    cTexVrmMngr::Destroy();
    this->Unlock();
}

NNSGfdPlttKey cTexPltVrmMngr::AllocPltt(u32 size, BOOL is4Pltt, u32 opt) {
    cTexPltVrmMngr *manager = sCurrentPlt;
    NNSGfdPlttKey key       = 0;
    manager->Lock();
    cTexVrmBlk *block = manager->GetCurrentHeap()->Allocate(size, 16);
    if (block) {
        key = NNS_GfdMakePlttKey(block->mStart, block->mSize);
    }
    manager->Unlock();
    return key;
}

int cTexPltVrmMngr::FreePltt(NNSGfdPlttKey key) {
    cTexPltVrmMngr *manager = sCurrentPlt;
    int result              = -1;
    manager->Lock();
    u32 size          = NNS_GfdGetPlttKeySize(key);
    u32 start         = NNS_GfdGetPlttKeyAddr(key);
    cTexVrmHeap *heap = sCurrentPlt->FindHeap(start, size);
    if (heap) {
        cTexVrmBlk *block = heap->FindBlock(start, size);
        if (block) {
            result = heap->Free(block);
        }
    }
    manager->Unlock();
    return result;
}

cTexPltVrmMngr *cTexPltVrmMngr::GetInstance() {
    if (!sPltInstance) {
        sPltInstance = new(0, NULL, 0) cTexPltVrmMngr();
    }
    return sPltInstance;
}

void cTexPltVrmMngr::DestroyInstance() {
    if (sPltInstance) {
        delete sPltInstance;
        sPltInstance = NULL;
    }
}
