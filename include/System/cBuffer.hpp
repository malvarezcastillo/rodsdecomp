#pragma once

#include "System/Nitro.hpp"

class cFile;

class cBuffer {
public:
    /* 00 (vtable) */
    /* 04 */ u8 *mData;
    /* 08 */ u32 mSize;
    /* 0C */

    cBuffer();
    cBuffer(int arg);
    virtual ~cBuffer();

    bool Allocate(u32 size, int alignment = 0);
    void Free();
    bool Resize(u32 size);
    bool Read(cFile *file, int alignment = 0);
    bool Read(const char *path, int alignment = 0);
    bool Load(cFile *file, int alignment = 0);
    bool Load(const char *path, int alignment = 0);
    bool Load(FSFileID id, int alignment = 0);
    bool func_02040528(const char *path, int alignment = 0);
};
