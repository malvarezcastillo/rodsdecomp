#include "System/cOverlayManager.hpp"
#include "System/Memory.hpp"
#include "System/Nitro.hpp"

#include <string.h>

// Last logical ID of each slot
static u32 sLastIds[OVERLAY_SLOT_COUNT] = {6, 52, 61, 63};

// Overlay number of each logical ID
static u32 sOverlayNumbers[OVERLAY_COUNT] = {
    0,  1,  2,  3,  5,  6,  4,  7,  8,  15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27,
    28, 29, 30, 31, 14, 13, 12, 11, 10, 9,  32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43,
    44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63,
};

static cOverlayManager *sInstance;

cOverlayManager::cOverlayManager() {
    memset(mLoadedIds, -1, sizeof(mLoadedIds));
}

cOverlayManager::~cOverlayManager() {}

cOverlayManager *cOverlayManager::GetInstance() {
    if (sInstance == NULL) {
        sInstance = new(0, NULL, 0) cOverlayManager();
    }
    return sInstance;
}

void cOverlayManager::Init() {}

void cOverlayManager::Load(u32 id) {
    s32 slot = this->GetSlot(id);
    if (id == mLoadedIds[slot]) {
        return;
    }
    this->Unload(slot);
    mLoadedIds[slot] = id;
    FS_LoadOverlay(MI_PROCESSOR_ARM9, sOverlayNumbers[id]);
}

void cOverlayManager::Unload(s32 slot) {
    if (mLoadedIds[slot] == -1) {
        return;
    }
    FS_UnloadOverlay(MI_PROCESSOR_ARM9, sOverlayNumbers[mLoadedIds[slot]]);
    mLoadedIds[slot] = -1;
}

s32 cOverlayManager::GetSlot(u32 id) {
    for (s32 i = 0; i < OVERLAY_SLOT_COUNT; ++i) {
        if (id <= sLastIds[i]) {
            return i;
        }
    }
    return -1;
}
