#pragma once

#include "System/cBuffer.hpp"

#include <nnsys/g3d.h>

class cNsbtx {
public:
    /* 00 (vtable) */
    /* 04 */ FSFileID mFileID;
    /* 0C */ cBuffer mBuffer;
    /* 18 */ cBuffer mTexture;
    /* 24 */ u16 mFlags;
    /* 28 */

    cNsbtx();
    virtual ~cNsbtx();
    bool Load(const char *path);
    void Free();
    void Release();
    NNSG3dResTex *GetTexture();
};

class cNsbmd {
public:
    /* 00 (vtable) */
    /* 04 */ cBuffer mBuffer;
    /* 10 */ bool mInitialized;
    /* 14 */

    cNsbmd();
    virtual ~cNsbmd();
    bool Load(const char *path);
    void Free();
    void Release();
    NNSG3dResMdlSet *GetModelSet();
};
