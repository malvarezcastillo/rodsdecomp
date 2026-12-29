#pragma once

#include "System/cBuffer.hpp"

#include <nnsys/g2d.h>

class cG2DFileBase {
public:
    /* 00 (vtable) */
    /* 04 */ cBuffer mBuffer;
    /* 10 */ u32 mSignature;
    /* 14 */

    cG2DFileBase();
    virtual ~cG2DFileBase();
    virtual bool LoadData(const void *src) = 0;
    virtual bool Load(const char *path)    = 0;
    virtual void Free()                    = 0;
};

template <class T, unsigned long Signature> class cG2DFile : public cG2DFileBase {
public:
    /* 14 */ T *mData;
    /* 18 */

    cG2DFile();
    virtual bool LoadData(const void *src);
    virtual bool Load(const char *path);
    virtual void Free();
};

// Keep overlay copies of the palette destructor weak until its main-module owner is linked.
template <> class cG2DFile<NNSG2dPaletteData, NNS_G2D_BINFILE_SIG_PALETTEDATA> : public cG2DFileBase {
public:
    /* 14 */ NNSG2dPaletteData *mData;
    /* 18 */

    cG2DFile();
    SDK_WEAK_SYMBOL virtual ~cG2DFile() {}
    virtual bool LoadData(const void *src);
    virtual bool Load(const char *path);
    virtual void Free();
};

BOOL UnpackG2D(void *file, NNSG2dCellDataBank **data);
BOOL UnpackG2D(void *file, NNSG2dAnimBankData **data);
BOOL UnpackG2D(void *file, NNSG2dCharacterData **data);
BOOL UnpackG2D(void *file, NNSG2dPaletteData **data);
