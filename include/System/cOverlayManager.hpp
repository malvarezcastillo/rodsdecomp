#pragma once

#include "types.h"

#define OVERLAY_SLOT_COUNT 4
#define OVERLAY_COUNT      64

// Loads overlays by logical ID. Every overlay belongs to one of four slots, which are the address ranges that overlays share.
// Loading an overlay unloads the one that was in its slot.
class cOverlayManager {
public:
    /* 00 (vtable) */
    /* 04 */ s32 mLoadedIds[OVERLAY_SLOT_COUNT]; // -1 if the slot is empty
    /* 14 */

    cOverlayManager();
    virtual ~cOverlayManager();

    static cOverlayManager *GetInstance();

    void func_020a2c10();
    void Load(u32 id);
    void Unload(s32 slot);
    s32 GetSlot(u32 id);
};
