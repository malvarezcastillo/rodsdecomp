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
    /* 28 */ u32 mTexSize;
    /* 2C */ u32 mTex4x4Size;
    /* 30 */ u32 mPlttSize;
    /* 34 */

    cNsbtx();
    virtual ~cNsbtx();
    bool Load(const char *path);
    void Free();
    bool AllocateVram();
    void Release();
    void Upload(bool beginEnd);
    NNSG3dResTex *GetTexture();
    const NNSG3dResTex *GetTexture() const;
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
    const NNSG3dResMdlSet *GetModelSet() const;
    NNSG3dResMdl *GetModel(u32 index);
    const NNSG3dResMdl *GetModel(u32 index) const;
    NNSG3dResMat *GetMaterials(u32 index);
};
