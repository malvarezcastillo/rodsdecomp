#pragma once

#include "Graphics/cNsbmd.hpp"
#include "System/cResourceManager.hpp"
#include "Text/cStrTbl.hpp"

class cMotionResource;
class cMotionResourceManager;
class cModelResource;

class cModelResourceManager : public cResourceManager {
public:
    /* 04 */ u32 mIndex;
    /* 08 */ cStrTbl mNames;
    /* 18 */ cMotionResourceManager *mMotionManager;
    /* 1C */ cModelResource *mResources;
    /* 20 */ cModelResource *mPending;
    /* 24 */

    static cStrTbl *GetTypeNames();
    static cModelResourceManager *Create(u32 index);
    static void Delete(u32 index);
    static cModelResourceManager *Get(u32 index);

    explicit cModelResourceManager(u32 index);
    virtual ~cModelResourceManager();
    void QueueUpload(cModelResource *resource);
    virtual void Init();
    virtual void Destroy();
    virtual cResource *GetResource(u32 index);
    virtual const cResource *GetResource(u32 index) const;
    virtual u32 GetCount() const;
    virtual bool Load(cResource *resource, u32 index);
    virtual void Unload(cResource *resource, u32 index);
    const cModelResource *GetModel(u32 index) const;
    const cMotionResource *GetMotion(u32 index) const;
    const cMotionResource *GetMotion(u32 model, u8 motion) const;
    void UploadTextures(bool beginEnd);
    static void UploadAllTextures(bool beginEnd);
    void ClearPending(bool freeTextures);
    static void ClearAllPending(bool freeTextures);
    u32 CountLoaded() const;
};

class cMotionResourceManager : public cResourceManager {
public:
    /* 04 */ u32 mIndex;
    /* 08 */ cStrTbl mNames;
    /* 18 */ cMotionResource *mResources;
    /* 1C */

    explicit cMotionResourceManager(u32 index);
    virtual ~cMotionResourceManager();
    virtual void Init();
    virtual void Destroy();
    virtual cResource *GetResource(u32 index);
    virtual const cResource *GetResource(u32 index) const;
    virtual u32 GetCount() const;
    virtual bool Load(cResource *resource, u32 index);
};

class cModelResource : public cResource {
public:
    /* 08 */ cModelResource *mNext;
    /* 0C */ cNsbmd mModel;
    /* 20 */ cNsbtx mTexture;
    /* 54 */ bool mTextureAlpha;
    /* 55 */ bool mMaterialAlpha;
    /* 58 */ u32 mVramSize;
    /* 5C */

    cModelResource();
    virtual ~cModelResource();
    virtual bool Load(const char *name, const void *params);
    virtual bool Load(const FSFileID *id, const void *params);
    virtual void Unload();
    void UpdateVramSize();
};

class cMotionResource : public cResource {
public:
    /* 08 */ cBuffer mAnimations[5];
    /* 44 */

    cMotionResource();
    virtual ~cMotionResource();
    virtual bool Load(const char *name, const void *params);
    virtual bool Load(const FSFileID *id, const void *params);
    virtual void Unload();
    void *GetAnimation(int type, u32 index) const;
};
