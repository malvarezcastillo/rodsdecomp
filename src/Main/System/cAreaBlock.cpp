#include "System/cAreaBlockManager.hpp"

#include <stddef.h>

void cAreaBlock::Set(cAreaBlockManager *manager, u32 start, u32 size) {
    mManager = manager;
    mStart   = start;
    mSize    = size;
}

cAreaBlock::cAreaBlock() {
    this->Set(NULL, 0, 0);
}

cAreaBlock::~cAreaBlock() {}

void cAreaBlock::Release() {
    if (mManager) {
        mManager->Free(this);
        mManager = NULL;
    }
}

cAreaBlockManager::cAreaBlockManager() :
    mHead(NULL),
    mTail(NULL) {}

cAreaBlockManager::~cAreaBlockManager() {
    this->Clear();
}

void cAreaBlockManager::Clear() {
    for (cAreaBlock *block = mHead; block;) {
        cAreaBlock *next = static_cast<cAreaBlock *>(block->mNext);
        block->Release();
        block = next;
    }
    mHead = NULL;
    mTail = NULL;
}

void cAreaBlockManager::Free(cAreaBlock *block) {
    if (block->mManager != this) {
        return;
    }
    if (mHead == block) {
        mHead = static_cast<cAreaBlock *>(block->mNext);
    }
    if (mTail == block) {
        mTail = static_cast<cAreaBlock *>(block->mPrev);
    }
    block->Set(NULL, 0, 0);
    block->Unlink();
}

void cAreaBlockManager::SetRange(u32 start, u32 size) {
    this->Set(NULL, start, size);
}

bool cAreaBlockManager::AllocateBlock(cAreaBlock *block, u32 size, s32 alignment, u32 start, u32 length) {
    return this->Allocate(block, size, alignment, start, length);
}

bool cAreaBlockManager::Allocate(cAreaBlock *block, u32 size, s32 alignment, u32 start, u32 length) {
    u32 low   = mStart;
    u32 high  = low + mSize;
    u32 limit = start + length;
    if (low < start) {
        low = start;
    }
    if (high > limit) {
        high = limit;
    }

    cAreaBlock *cur;
    // Positive alignment searches from the bottom. Negative alignment searches from the top.
    if (alignment > 0) {
        u32 mask = alignment - 1;
        u32 pos  = (low + mask) & ~mask;
        if (pos + size > high) {
            return false;
        }
        cur = mHead;
        if (cur) {
            for (;;) {
                u32 begin = cur->mStart;
                u32 len   = cur->mSize;
                if (begin >= low) {
                    u32 end = high < begin ? high : begin;
                    if (pos < end && end - pos >= size) {
                        block->Set(this, pos, size);
                        cur->InsertBefore(block);
                        if (!block->mPrev) {
                            mHead = block;
                        }
                        return true;
                    }
                }
                u32 next = (begin + len + mask) & ~mask;
                if (next > pos) {
                    pos = next;
                    if (pos >= high) {
                        return false;
                    }
                }
                if (!cur->mNext) {
                    if (high - pos < size) {
                        return false;
                    }
                    block->Set(this, pos, size);
                    cur->InsertAfter(block);
                    mTail = block;
                    return true;
                }
                cur = static_cast<cAreaBlock *>(cur->mNext);
            }
        }
        block->Set(this, pos, size);
        mHead = block;
        mTail = block;
        return true;
    } else {
        u32 mask = -alignment - 1;
        u32 pos  = (high - size) & ~mask;
        if (pos < low) {
            return false;
        }
        cur = mTail;
        if (cur) {
            for (;;) {
                u32 begin = cur->mStart;
                u32 end   = (begin + cur->mSize + mask) & ~mask;
                if (end <= high) {
                    if (low > end) {
                        end = low;
                    }
                    if (end <= pos) {
                        block->Set(this, pos, size);
                        cur->InsertAfter(block);
                        if (!block->mNext) {
                            mTail = block;
                        }
                        return true;
                    }
                }
                u32 prev = (begin - size) & ~mask;
                if (prev < pos) {
                    pos = prev;
                    if (pos < low) {
                        return false;
                    }
                }
                if (!cur->mPrev) {
                    if (pos < ((low + mask) & ~mask)) {
                        return false;
                    }
                    block->Set(this, pos, size);
                    cur->InsertBefore(block);
                    mHead = block;
                    return true;
                }
                cur = static_cast<cAreaBlock *>(cur->mPrev);
            }
        }
        block->Set(this, pos, size);
        mHead = block;
        mTail = block;
        return true;
    }
}

bool cAreaBlockManager::AllocateBlockAt(cAreaBlock *block, u32 start, u32 size) {
    return this->AllocateAt(block, start, size);
}

bool cAreaBlockManager::AllocateAt(cAreaBlock *block, u32 start, u32 size) {
    u32 low = mStart;
    if (start < low || low + mSize <= start) {
        return false;
    }
    u32 high        = low + mSize;
    cAreaBlock *cur = mHead;
    if (cur) {
        for (;;) {
            u32 begin = cur->mStart;
            if (low <= start && start + size <= begin) {
                block->Set(this, start, size);
                cur->InsertBefore(block);
                if (!block->mPrev) {
                    mHead = block;
                }
                return true;
            }
            low = begin + cur->mSize;
            if (!cur->mNext) {
                if (low <= start && start + size <= high) {
                    block->Set(this, start, size);
                    cur->InsertAfter(block);
                    mTail = block;
                    return true;
                }
                return false;
            }
            cur = static_cast<cAreaBlock *>(cur->mNext);
        }
    }
    // With no blocks the original check uses the size alone, even for a nonzero base.
    if (size <= mSize - start) {
        block->Set(this, start, size);
        mHead = block;
        mTail = block;
        return true;
    }
    return false;
}
