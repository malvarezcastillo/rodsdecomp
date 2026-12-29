#include "System/HeapManager.hpp"

// The memory for heap 3. The overlay contains nothing else, so the memory is only in use while the overlay is loaded.
static u8 sOverlayHeap[0x84800];

void *GetOverlayHeap() {
    return sOverlayHeap;
}

u32 GetOverlayHeapSize() {
    return sizeof(sOverlayHeap);
}
