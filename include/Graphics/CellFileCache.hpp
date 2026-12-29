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
        /* 0C */ u32 mUnk_0C;
        /* 10 */ u32 mUnk_10;
        /* 14 */ s32 mReferences;
        /* 18 */ s32 mPackIndex;
        /* 1C */
    };

    /* 00 */ s32 mCapacity;
    /* 04 */ Entry *mEntries;
    /* 08 */

    explicit CellFileCache(s32 capacity);
    s32 Load(const char *path, Type type, int heap);
    void Release(s32 index);

private:
    s32 Find(const char *path);
    s32 FindFree();
};

class CellPackCache {
public:
    struct Entry {
        /* 00 */ char *mPath;
        /* 04 */ cCellPack *mPack;
        /* 08 */ s32 mReferences;
        /* 0C */
    };

    /* 00 */ s32 mCapacity;
    /* 04 */ Entry *mEntries;
    /* 08 */

    explicit CellPackCache(s32 capacity);
    s32 Load(const char *path, int heap);
    void Release(s32 index);

private:
    s32 Find(const char *path);
    s32 FindFree();
};
