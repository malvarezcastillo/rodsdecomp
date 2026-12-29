#include <util_private.h>
#include <nnsys/fnd.h>
#include <util/dwc_utility.h>

static NNSFndHeapHandle data_ov062_021d2668;

void func_ov062_02199864(void *work) {
    MI_CpuClear8(work, DWC_UTILITY_WORK_SIZE);
    data_ov062_021d2668 = NNS_FndCreateExpHeap(work, DWC_UTILITY_WORK_SIZE);
    if (data_ov062_021d2668 == NULL) {
        OS_Terminate();
    }
}

void func_ov062_021998a4(void) {
    NNS_FndDestroyExpHeap(data_ov062_021d2668);
    data_ov062_021d2668 = NULL;
}

void *func_ov062_021998c8(u32 size, int align) {
    void *memory;
    OSIntrMode enabled = OS_DisableIrqMask(OS_IE_V_BLANK);

    memory = NNS_FndAllocFromExpHeapEx(data_ov062_021d2668, size, align);
    if (memory == NULL) {
        OS_Terminate();
    }
    OS_EnableIrqMask(enabled);
    return memory;
}

void *func_ov062_02199914(u32 size, int align) {
    void *memory = func_ov062_021998c8(size, align);

    MI_CpuClear8(memory, size);
    return memory;
}

// Takes the address of a pointer and clears the pointer
void func_ov062_02199938(void *pointer) {
    void **memory = pointer;
    OSIntrMode enabled = OS_DisableIrqMask(OS_IE_V_BLANK);

    if (*memory == NULL) {
        return;
    }
    NNS_FndFreeToExpHeap(data_ov062_021d2668, *memory);
    OS_EnableIrqMask(enabled);
    *memory = NULL;
}

void func_ov062_0219997c(void *memory) {
    OSIntrMode enabled = OS_DisableIrqMask(OS_IE_V_BLANK);

    if (memory == NULL) {
        return;
    }
    NNS_FndFreeToExpHeap(data_ov062_021d2668, memory);
    OS_EnableIrqMask(enabled);
}
