#pragma once

#include "System/Nitro.hpp"

class cFile {
public:
    /* 00 (vtable) */
    /* 04 */ FSFile mFile;
    /* 4C */

    cFile();
    virtual ~cFile();

    bool IsOpen() const;
    bool Open(const char *path);
    bool Open(FSFileID id);
    u32 GetLength() const;
    bool Rewind();
    bool WaitAsync();
    s32 Read(void *dst, s32 length, bool async = false);
    void Close();
    static bool ChangeDir(const char *path);
};
