#include "System/FileIdTable.hpp"
#include "System/Memory.hpp"
#include "Text/cStrTbl.hpp"

#include <stdio.h>

#pragma thumb on

void FileIdTable::Free() {
    if (mIds) {
        delete[] mIds;
        mIds = NULL;
    }
    if (mValid) {
        delete[] mValid;
        mValid = NULL;
    }
    mCount = 0;
}

void FileIdTable::Load(const char *names, const char *format) {
    cStrTbl table;
    if (table.Load(names)) {
        u32 count = table.GetCount();
        mIds      = new(0, NULL, 0) FSFileID[count];
        mValid    = new(0, NULL, 0) u8[count];
        for (u32 i = 0; i < count; ++i) {
            mValid[i]        = 0;
            const char *name = table.GetString(i);
            if (name) {
                char path[128];
                sprintf(path, format, name);
                if (FS_ConvertPathToFileID(&mIds[i], path) == TRUE) {
                    mValid[i] = 1;
                }
            }
        }
        mCount = count;
        table.Free();
    }
}

const FSFileID *FileIdTable::Get(u32 index) const {
    if (index < mCount && mValid[index] == 1) {
        return &mIds[index];
    }
    return NULL;
}
