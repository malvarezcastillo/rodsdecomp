#include "Graphics/cNsbmd.hpp"

cNsbtx::cNsbtx() :
    mBuffer(0),
    mTexture(0),
    mFlags(0) {}
cNsbtx::~cNsbtx() {
    this->Release();
    this->Free();
}

bool cNsbtx::Load(const char *path) {
    mFlags &= ~1;
    mTexture.Free();
    if (FS_ConvertPathToFileID(&mFileID, path) && mBuffer.Load(mFileID)) {
        if (((NNSG3dResFileHeader *) mBuffer.mData)->sigVal == NNS_G3D_SIGNATURE_NSBTX) {
            mFlags |= 1;
            DC_StoreRange(mBuffer.mData, mBuffer.mSize);
            return true;
        }
        mBuffer.Free();
    }
    return false;
}

void cNsbtx::Free() {
    mBuffer.Free();
}

bool cNsbtx::AllocateVram() {
    bool texOk    = true;
    bool tex4x4Ok = true;
    bool plttOk   = true;
    NNSGfdTexKey texKey;
    NNSGfdTexKey tex4x4Key;
    NNSGfdPlttKey plttKey;
    NNSG3dResFileHeader *header = (NNSG3dResFileHeader *) mBuffer.mData;
    if (!header) {
        return false;
    }
    NNSG3dResTex *tex = NNS_G3dGetTex(header);
    if (!tex) {
        return false;
    }
    mTexSize    = NNS_G3dTexGetRequiredSize(tex);
    mTex4x4Size = NNS_G3dTex4x4GetRequiredSize(tex);
    mPlttSize   = NNS_G3dPlttGetRequiredSize(tex);

    if (mTexSize) {
        texKey = NNS_GfdAllocTexVram(mTexSize, FALSE, 0);
        if (!texKey) {
            texOk = false;
        }
    } else {
        texKey = 0;
    }
    if (mTex4x4Size) {
        tex4x4Key = NNS_GfdAllocTexVram(mTex4x4Size, TRUE, 0);
        if (!tex4x4Key) {
            tex4x4Ok = false;
        }
    } else {
        tex4x4Key = 0;
    }
    if (mPlttSize) {
        plttKey = NNS_GfdAllocPlttVram(mPlttSize, tex->tex4x4Info.flag & NNS_G3D_RESPLTT_USEPLTT4, 0);
        if (!plttKey) {
            plttOk = false;
        }
    } else {
        plttKey = 0;
    }

    // Keep the file header and texture descriptors after uploading the pixel data.
    u32 headerSize = header->headerSize + header->dataBlocks * sizeof(u32);
    u32 texOffset  = tex->texInfo.ofsTex;
    bool allocated = mTexture.Allocate(texOffset + headerSize, 4);
    if (!texOk || !tex4x4Ok || !plttOk || !allocated) {
        NNS_GfdFreePlttVram(plttKey);
        NNS_GfdFreeTexVram(tex4x4Key);
        NNS_GfdFreeTexVram(texKey);
        if (!allocated) {
            mTexture.Free();
        }
        return false;
    }

    NNS_G3dTexSetTexKey(tex, texKey, tex4x4Key);
    NNS_G3dPlttSetPlttKey(tex, plttKey);
    MI_CpuCopy8(header, mTexture.mData, texOffset + headerSize);
    return true;
}

void cNsbtx::Release() {
    NNSG3dResTex *tex = this->GetTexture();
    if (!tex) {
        return;
    }
    NNSGfdTexKey texKey, tex4x4Key;
    NNSGfdPlttKey plttKey = NNS_G3dPlttReleasePlttKey(tex);
    NNS_G3dTexReleaseTexKey(tex, &texKey, &tex4x4Key);
    if (plttKey) {
        NNS_GfdFreePlttVram(plttKey);
    }
    if (tex4x4Key) {
        NNS_GfdFreeTexVram(tex4x4Key);
    }
    if (texKey) {
        NNS_GfdFreeTexVram(texKey);
    }
    mTexture.Free();
}

void cNsbtx::Upload(bool beginEnd) {
    if (!mTexture.mData || !mBuffer.mData) {
        return;
    }
    NNSG3dResTex *tex = NNS_G3dGetTex((NNSG3dResFileHeader *) mBuffer.mData);
    if (tex) {
        NNS_G3dTexLoad(tex, beginEnd);
        NNS_G3dPlttLoad(tex, beginEnd);
        mFlags |= 2;
    }
}

NNSG3dResTex *cNsbtx::GetTexture() {
    if (!mTexture.mData) {
        return NULL;
    }
    return NNS_G3dGetTex((NNSG3dResFileHeader *) mTexture.mData);
}

const NNSG3dResTex *cNsbtx::GetTexture() const {
    if (!mTexture.mData) {
        return NULL;
    }
    return NNS_G3dGetTex((NNSG3dResFileHeader *) mTexture.mData);
}

cNsbmd::cNsbmd() :
    mBuffer(0),
    mInitialized(false) {}
cNsbmd::~cNsbmd() {
    this->Release();
}

bool cNsbmd::Load(const char *path) {
    if (mBuffer.Load(path)) {
        if (((NNSG3dResFileHeader *) mBuffer.mData)->sigVal == NNS_G3D_SIGNATURE_NSBMD) {
            DC_StoreRange(mBuffer.mData, mBuffer.mSize);
            return true;
        }
        mBuffer.Free();
    }
    return false;
}

void cNsbmd::Free() {
    this->Release();
    mBuffer.Free();
}

void cNsbmd::Release() {
    if (mBuffer.mData && mInitialized) {
        NNS_G3dResDefaultRelease((NNSG3dResFileHeader *) mBuffer.mData);
        mInitialized = false;
    }
}

NNSG3dResMdlSet *cNsbmd::GetModelSet() {
    if (!mBuffer.mData) {
        return NULL;
    }
    return NNS_G3dGetMdlSet((NNSG3dResFileHeader *) mBuffer.mData);
}

const NNSG3dResMdlSet *cNsbmd::GetModelSet() const {
    if (!mBuffer.mData) {
        return NULL;
    }
    return NNS_G3dGetMdlSet((NNSG3dResFileHeader *) mBuffer.mData);
}

NNSG3dResMdl *cNsbmd::GetModel(u32 index) {
    NNSG3dResMdlSet *models = this->GetModelSet();
    return models ? NNS_G3dGetMdlByIdx(models, index) : NULL;
}

const NNSG3dResMdl *cNsbmd::GetModel(u32 index) const {
    const NNSG3dResMdlSet *models = this->GetModelSet();
    return models ? NNS_G3dGetMdlByIdx(models, index) : NULL;
}

NNSG3dResMat *cNsbmd::GetMaterials(u32 index) {
    NNSG3dResMdl *model = this->GetModel(index);
    return model ? NNS_G3dGetMat(model) : NULL;
}
