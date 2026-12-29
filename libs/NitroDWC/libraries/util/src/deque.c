#include <util_private.h>

UtilDeque *UtilDeque_Create(int count) {
    UtilDeque *deque = UtilHeap_AllocClear((count + 1) * sizeof(void *) + sizeof(UtilDeque), 4);

    deque->size = count + 1;
    deque->first = 0;
    deque->end = 0;
    return deque;
}

// Makes a deque with a pointer to each element of an array
UtilDeque *UtilDeque_CreateFromArray(int count, void *items, int itemSize) {
    UtilDeque *deque = UtilDeque_Create(count);
    u8 *item = items;
    int i;

    for (i = 0; i < count; i++) {
        deque->items[i] = item;
        item += itemSize;
    }
    deque->end = count;
    return deque;
}

void UtilDeque_Delete(UtilDeque *deque) {
    UtilHeap_FreeAndClear(&deque);
}

void UtilDeque_Push(UtilDeque *deque, void *item) {
    OSIntrMode enabled = OS_DisableIrqMask(OS_IE_V_BLANK);
    int end = FX_ModS32(deque->end + 1, deque->size);

    if (end == deque->first) {
        OS_Terminate();
    }
    deque->items[deque->end] = item;
    deque->end = end;
    OS_EnableIrqMask(enabled);
}

void *UtilDeque_Pop(UtilDeque *deque) {
    void *item = NULL;
    OSIntrMode enabled = OS_DisableIrqMask(OS_IE_V_BLANK);

    if (deque->first != deque->end) {
        deque->end = FX_ModS32(deque->end + deque->size - 1, deque->size);
        item = deque->items[deque->end];
    }
    OS_EnableIrqMask(enabled);
    return item;
}
