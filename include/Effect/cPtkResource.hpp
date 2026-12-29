#pragma once

#include "Graphics/cNitroTexture.hpp"
#include "System/FileIdTable.hpp"
#include "System/cResourceManager.hpp"
#include "Text/cStrTbl.hpp"

#include <nnsys/gfd.h>

class cPtkTgaResource : public cResource {
public:
    /* 08 */ cPtkTgaResource *mNext;
    /* 0C */ cNitroTexture mTexture;
    /* 38 */ NNSGfdTexKey mTexKey;
    /* 3C */ NNSGfdPlttKey mPlttKey;
    /* 40 */

    cPtkTgaResource();
    virtual ~cPtkTgaResource();
    virtual bool Load(const char *name, const void *params);
    virtual bool Load(const FSFileID *id, const void *params);
    virtual void Unload();
    void Upload();

private:
    inline void AllocateVram();
};

class cPtkTgaResourceManager : public cResourceManager {
public:
    /* 04 */ cPtkTgaResource *mResources;
    /* 08 */ cStrTbl mNames;
    /* 18 */ FileIdTable mFiles;
    /* 24 */ cPtkTgaResource *mPending;
    /* 28 */

    cPtkTgaResourceManager();
    virtual ~cPtkTgaResourceManager();
    void QueueUpload(cPtkTgaResource *resource);
    virtual void Init();
    virtual void Destroy();
    virtual cResource *GetResource(u32 index);
    virtual const cResource *GetResource(u32 index) const;
    virtual bool Load(cResource *resource, u32 index);
    virtual void Unload(cResource *resource, u32 index);
    virtual u32 GetCount() const;
    void UploadTextures(bool beginEnd);
    void ClearPending(bool freeTextures);
    const cPtkTgaResource *GetTexture(u32 index) const;
};

class cPtkResource : public cResource {
public:
    struct Header {
        /* 00 */ char mSignature[4];
        /* 04 */ u32 mTextureCount;
        /* 08 */ u32 mEmitterCount;
        /* 0C */ u8 mUnk_0C[12];
        /* 18 */
    };

    struct Emitter {
        /* 000 */ u8 mUnk_00[0x154];
        /* 154 */ s32 mTextureIndex;
        /* 158 */
    };

    /* 08 */ cBuffer mBuffer;
    /* 14 */

    cPtkResource();
    virtual ~cPtkResource();
    virtual bool Load(const char *name, const void *params);
    virtual bool Load(const FSFileID *id, const void *params);
    virtual void Unload();
    const Header *GetHeader() const {
        return (const Header *) mBuffer.mData;
    }
    const Emitter *GetEmitter(u32 index) const;
};

class cPtkResourceManager : public cResourceManager {
public:
    /* 04 */ cPtkTgaResourceManager mTextures;
    /* 2C */ cPtkResource *mResources;
    /* 30 */ cStrTbl mNames;
    /* 40 */ FileIdTable mFiles;
    /* 4C */

    cPtkResourceManager();
    virtual ~cPtkResourceManager();
    virtual void Init();
    virtual void Destroy();
    virtual cResource *GetResource(u32 index);
    virtual const cResource *GetResource(u32 index) const;
    virtual bool Load(cResource *resource, u32 index);
    virtual void Unload(cResource *resource, u32 index);
    virtual u32 GetCount() const;
    const cPtkResource *GetParticle(u32 index) const;
    const cPtkTgaResource *GetTexture(u32 index, u32 emitter) const;
};
