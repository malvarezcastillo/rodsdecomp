#include <util_private.h>
#include <nnsys/fnd.h>
#include <util/dwc_utility.h>

static NNSFndHeapHandle sHeapHandle;

void UtilHeap_Init(void *work) {
    MI_CpuClear8(work, DWC_UTILITY_WORK_SIZE);
    sHeapHandle = NNS_FndCreateExpHeap(work, DWC_UTILITY_WORK_SIZE);
    if (sHeapHandle == NULL) {
        OS_Terminate();
    }
}

void UtilHeap_Destroy(void) {
    NNS_FndDestroyExpHeap(sHeapHandle);
    sHeapHandle = NULL;
}

void *UtilHeap_Alloc(u32 size, int align) {
    void *memory;
    OSIntrMode enabled = OS_DisableIrqMask(OS_IE_V_BLANK);

    memory = NNS_FndAllocFromExpHeapEx(sHeapHandle, size, align);
    if (memory == NULL) {
        OS_Terminate();
    }
    OS_EnableIrqMask(enabled);
    return memory;
}

void *UtilHeap_AllocClear(u32 size, int align) {
    void *memory = UtilHeap_Alloc(size, align);

    MI_CpuClear8(memory, size);
    return memory;
}

// Takes the address of a pointer and clears the pointer
void UtilHeap_FreeAndClear(void *pointer) {
    void **memory = pointer;
    OSIntrMode enabled = OS_DisableIrqMask(OS_IE_V_BLANK);

    if (*memory == NULL) {
        return;
    }
    NNS_FndFreeToExpHeap(sHeapHandle, *memory);
    OS_EnableIrqMask(enabled);
    *memory = NULL;
}

void UtilHeap_Free(void *memory) {
    OSIntrMode enabled = OS_DisableIrqMask(OS_IE_V_BLANK);

    if (memory == NULL) {
        return;
    }
    NNS_FndFreeToExpHeap(sHeapHandle, memory);
    OS_EnableIrqMask(enabled);
}
