#include <util_private.h>

UtilList *func_ov062_0219a220(void) {
    UtilList *list = func_ov062_02199914(sizeof(UtilList), 4);

    list->head.prev = NULL;
    list->head.next = &list->tail;
    list->tail.prev = &list->head;
    list->tail.next = NULL;
    return list;
}

void func_ov062_0219a24c(UtilList *list) {
    func_ov062_02199938(&list);
}

void func_ov062_0219a268(void *node) {
    UtilListNode *removed = node;
    OSIntrMode enabled = OS_DisableIrqMask(OS_IE_V_BLANK);

    removed->prev->next = removed->next;
    removed->next->prev = removed->prev;
    removed->next = NULL;
    removed->prev = NULL;
    OS_EnableIrqMask(enabled);
}

// Inserts a node before another one
void func_ov062_0219a2a0(void *next, void *node) {
    UtilListNode *position = next;
    UtilListNode *inserted = node;
    OSIntrMode enabled = OS_DisableIrqMask(OS_IE_V_BLANK);

    position->prev->next = inserted;
    inserted->prev = position->prev;
    inserted->next = position;
    position->prev = inserted;
    OS_EnableIrqMask(enabled);
}

void func_ov062_0219a2d0(UtilList *list, void *node) {
    func_ov062_0219a2a0(&list->tail, node);
}

void func_ov062_0219a2e0(UtilList *list, void *node) {
    func_ov062_0219a2a0(list->head.next, node);
}
