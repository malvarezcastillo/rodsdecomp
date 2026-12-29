#include <util_private.h>

UtilDeque *func_ov062_02198880(int count) {
    UtilDeque *deque = func_ov062_02199914((count + 1) * sizeof(void *) + sizeof(UtilDeque), 4);

    deque->size = count + 1;
    deque->first = 0;
    deque->end = 0;
    return deque;
}

// Makes a deque with a pointer to each element of an array
UtilDeque *func_ov062_021988b4(int count, void *items, int itemSize) {
    UtilDeque *deque = func_ov062_02198880(count);
    u8 *item = items;
    int i;

    for (i = 0; i < count; i++) {
        deque->items[i] = item;
        item += itemSize;
    }
    deque->end = count;
    return deque;
}

void func_ov062_021988f4(UtilDeque *deque) {
    func_ov062_02199938(&deque);
}

void func_ov062_02198910(UtilDeque *deque, void *item) {
    OSIntrMode enabled = OS_DisableIrqMask(OS_IE_V_BLANK);
    int end = FX_ModS32(deque->end + 1, deque->size);

    if (end == deque->first) {
        OS_Terminate();
    }
    deque->items[deque->end] = item;
    deque->end = end;
    OS_EnableIrqMask(enabled);
}

void *func_ov062_02198968(UtilDeque *deque) {
    void *item = NULL;
    OSIntrMode enabled = OS_DisableIrqMask(OS_IE_V_BLANK);

    if (deque->first != deque->end) {
        deque->end = FX_ModS32(deque->end + deque->size - 1, deque->size);
        item = deque->items[deque->end];
    }
    OS_EnableIrqMask(enabled);
    return item;
}
