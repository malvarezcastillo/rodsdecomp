#pragma once

#include "types.h"

class cBuffer {
public:
    /* 00 (vtable) */
    /* 04 */ u8 *mData;
    /* 08 */ u32 mSize;
    /* 0C */

    cBuffer(s32 arg = 0);
    virtual ~cBuffer();

    void Free();
    BOOL Load(const char *path, s32 heap);
};
