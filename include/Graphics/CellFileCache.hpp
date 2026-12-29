#pragma once

#include "types.h"

class cCellPack;
class cG2DFileBase;

class CellFileCache {
public:
    enum Type {
        Cells,
        Animations,
        Characters,
        Palette
    };

    struct Entry {
        /* 00 */ char *mPath;
        /* 04 */ Type mType;
        /* 08 */ cG2DFileBase *mFile;
        /* 0C */ u8 mUnk_0C[8];
        /* 14 */ s32 mReferences;
        /* 18 */ s32 mUnk_18;
        /* 1C */
    };

    /* 00 */ u32 mUnk_00;
    /* 04 */ Entry *mEntries;
    /* 08 */

    s32 Load(const char *path, Type type, int heap);
    void Release(s32 index);
};

class CellPackCache {
public:
    struct Entry {
        /* 00 */ char *mPath;
        /* 04 */ cCellPack *mPack;
        /* 08 */ s32 mReferences;
        /* 0C */
    };

    /* 00 */ u32 mUnk_00;
    /* 04 */ Entry *mEntries;
    /* 08 */

    s32 Load(const char *path, int heap);
    void Release(s32 index);
};
