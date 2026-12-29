#include "System/cResourceManager.hpp"

#include <stddef.h>

cResource::cResource() :
    mRefCount(0) {}

cResource::~cResource() {}

u32 cResource::AddRef() {
    return ++mRefCount;
}

u32 cResource::Release() {
    if (mRefCount) {
        --mRefCount;
    }
    return mRefCount;
}

u32 cResource::GetRefCount() const {
    return mRefCount;
}

cResourceManager::cResourceManager() {}

cResourceManager::~cResourceManager() {}

void cResourceManager::Unload(cResource *resource, u32 index) {
    resource->Unload();
}

const cResource *cResourceManager::GetLoaded(u32 index) const {
    if (index < this->GetCount()) {
        const cResource *resource = this->GetResource(index);
        if (resource->GetRefCount()) {
            return resource;
        }
    }
    return NULL;
}

cResource *cResourceManager::Acquire(u32 index) {
    if (index < this->GetCount()) {
        cResource *resource = this->GetResource(index);
        if (!resource->GetRefCount() && !this->Load(resource, index)) {
            return NULL;
        }
        resource->AddRef();
        return resource;
    }
    return NULL;
}

void cResourceManager::Release(u32 index) {
    if (index < this->GetCount()) {
        cResource *resource = this->GetResource(index);
        u32 count           = resource->GetRefCount();
        if (count) {
            if (count == 1) {
                this->Unload(resource, index);
            }
            resource->Release();
        }
    }
}
