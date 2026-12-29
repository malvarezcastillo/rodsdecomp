#include <util_private.h>

UtilList *UtilList_Create(void) {
    UtilList *list = UtilHeap_AllocClear(sizeof(UtilList), 4);

    list->head.prev = NULL;
    list->head.next = &list->tail;
    list->tail.prev = &list->head;
    list->tail.next = NULL;
    return list;
}

void UtilList_Delete(UtilList *list) {
    UtilHeap_FreeAndClear(&list);
}

void UtilList_Remove(void *node) {
    UtilListNode *removed = node;
    OSIntrMode enabled = OS_DisableIrqMask(OS_IE_V_BLANK);

    removed->prev->next = removed->next;
    removed->next->prev = removed->prev;
    removed->next = NULL;
    removed->prev = NULL;
    OS_EnableIrqMask(enabled);
}

// Inserts a node before another one
void UtilList_InsertBefore(void *next, void *node) {
    UtilListNode *position = next;
    UtilListNode *inserted = node;
    OSIntrMode enabled = OS_DisableIrqMask(OS_IE_V_BLANK);

    position->prev->next = inserted;
    inserted->prev = position->prev;
    inserted->next = position;
    position->prev = inserted;
    OS_EnableIrqMask(enabled);
}

void UtilList_AddLast(UtilList *list, void *node) {
    UtilList_InsertBefore(&list->tail, node);
}

void UtilList_AddFirst(UtilList *list, void *node) {
    UtilList_InsertBefore(list->head.next, node);
}
