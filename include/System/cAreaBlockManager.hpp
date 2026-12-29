#pragma once

#include "System/cAreaBlock.hpp"

class cAreaBlockManager : public cAreaBlock {
public:
    /* 18 */ cAreaBlock *mHead;
    /* 1C */ cAreaBlock *mTail;
    /* 20 */

    cAreaBlockManager();
    virtual ~cAreaBlockManager();

    void Clear();
    void Free(cAreaBlock *block);
    void SetRange(u32 start, u32 size);
    bool AllocateBlock(cAreaBlock *block, u32 size, s32 alignment, u32 start, u32 length);
    bool Allocate(cAreaBlock *block, u32 size, s32 alignment, u32 start, u32 length);
    bool AllocateBlockAt(cAreaBlock *block, u32 start, u32 size);
    bool AllocateAt(cAreaBlock *block, u32 start, u32 size);
};
