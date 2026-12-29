#pragma once

#include "System/cBuffer.hpp"

class cStrTbl {
public:
    /* 00 (vtable) */
    /* 04 */ cBuffer mBuffer;
    /* 10 */

    cStrTbl();
    virtual ~cStrTbl();
    bool Load(const char *path);
    void Free();
    u32 GetCount() const;
    const char *GetString(u32 index) const;
};
