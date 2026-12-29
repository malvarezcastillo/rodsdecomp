#pragma once

#include "System/Nitro.hpp"

class FileIdTable {
public:
    /* 00 */ FSFileID *mIds;
    /* 04 */ u8 *mValid;
    /* 08 */ u32 mCount;
    /* 0C */

    FileIdTable() :
        mIds(NULL),
        mValid(NULL),
        mCount(0) {}
    ~FileIdTable() {
        this->Free();
    }

    void Free();
    void Load(const char *names, const char *format);
    const FSFileID *Get(u32 index) const;
};
