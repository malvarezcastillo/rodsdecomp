#pragma once

#include "System/cResource.hpp"

class cResourceManager {
public:
    /* 00 (vtable) */
    /* 04 */

    cResourceManager();
    virtual cResource *GetResource(u32 index)             = 0;
    virtual const cResource *GetResource(u32 index) const = 0;
    virtual bool Load(cResource *resource, u32 index)     = 0;
    virtual void Unload(cResource *resource, u32 index);
    virtual ~cResourceManager();
    virtual void Init()          = 0;
    virtual void Destroy()       = 0;
    virtual u32 GetCount() const = 0;

    const cResource *GetLoaded(u32 index) const;
    cResource *Acquire(u32 index);
    void Release(u32 index);
};
