#pragma once

#include "System/cListElement.hpp"
#include "types.h"

class cAreaBlockManager;

class cAreaBlock : public cListElement {
public:
    /* 0C */ cAreaBlockManager *mManager;
    /* 10 */ u32 mStart;
    /* 14 */ u32 mSize;
    /* 18 */

    void Set(cAreaBlockManager *manager, u32 start, u32 size);
    cAreaBlock();
    virtual ~cAreaBlock();
    void Release();
};
