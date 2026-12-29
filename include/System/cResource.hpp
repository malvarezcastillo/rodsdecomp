#pragma once

#include "System/Nitro.hpp"

class cResource {
public:
    /* 00 (vtable) */
    /* 04 */ u32 mRefCount;
    /* 08 */

    cResource();
    virtual ~cResource();
    virtual bool Load(const char *name, const void *params)   = 0;
    virtual bool Load(const FSFileID *id, const void *params) = 0;
    virtual void Unload()                                     = 0;

    u32 AddRef();
    u32 Release();
    u32 GetRefCount() const;
};
