#pragma once

#include "Graphics/cNsbmd.hpp"
#include "System/cResourceManager.hpp"
#include "Text/cStrTbl.hpp"

class cMotionResource : public cResource {
public:
    /* 08 */ cBuffer mAnimations[5];
    /* 44 */

    cMotionResource();
    virtual ~cMotionResource();
    virtual bool Load(const char *name, const void *params);
    virtual bool vfunc_0C(const void *params) {
        return false;
    }
    virtual void Unload();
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
    /* 08 */ u32 mUnk_08;
    /* 0C */ cNsbmd mModel;
    /* 20 */ cNsbtx mTexture;
    /* 54 */ u8 mUnk_54;
    /* 55 */ u8 mUnk_55;
    /* 58 */ u32 mVramSize;
    /* 5C */

    cModelResource();
    virtual ~cModelResource();
    virtual bool Load(const char *name, const void *params);
    virtual bool vfunc_0C(const void *params) {
        return false;
    }
    virtual void Unload();
    void UpdateVramSize();
};

class cModelResourceManager : public cResourceManager {
public:
    /* 04 */ u32 mIndex;
    /* 08 */ cStrTbl mNames;
    /* 18 */ cMotionResourceManager *mMotionManager;
    /* 1C */ cModelResource *mResources;
    /* 20 */ u32 mUnk_20;
    /* 24 */

    explicit cModelResourceManager(u32 index);
    virtual ~cModelResourceManager();
    virtual void Init();
    virtual void Destroy();
    virtual cResource *GetResource(u32 index);
    virtual const cResource *GetResource(u32 index) const;
    virtual u32 GetCount() const;
    virtual bool Load(cResource *resource, u32 index);
    virtual void Unload(cResource *resource, u32 index);
};
