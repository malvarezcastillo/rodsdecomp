#include <util_private.h>

#define TASK_LIST_MAX 2

typedef struct TaskList {
    UtilDeque *freeTasks;
    UtilDeque *endedTasks;
    UtilList *list;
    UtilTask first;
    UtilTask last;
    int count;
    u8 enabled;
    UtilTask *tasks;
} TaskList; // size: 0x40

typedef struct TaskWork {
    TaskList lists[TASK_LIST_MAX];
} TaskWork; // size: 0x80

static const u8 sTaskCounts[TASK_LIST_MAX] = {128, 32};
static TaskWork *sTaskWork;

void UtilTask_Init(void) {
    int i;

    sTaskWork = UtilHeap_AllocClear(sizeof(TaskWork), 4);
    for (i = 0; i < TASK_LIST_MAX; i++) {
        sTaskWork->lists[i].count = sTaskCounts[i];
        sTaskWork->lists[i].tasks = UtilHeap_AllocClear(sTaskCounts[i] * sizeof(UtilTask), 4);
        sTaskWork->lists[i].freeTasks =
            UtilDeque_CreateFromArray(sTaskCounts[i], sTaskWork->lists[i].tasks, sizeof(UtilTask));
        sTaskWork->lists[i].endedTasks = UtilDeque_Create(sTaskCounts[i]);
        sTaskWork->lists[i].list = UtilList_Create();
        sTaskWork->lists[i].first.priority = 0;
        sTaskWork->lists[i].last.priority = UTIL_TASK_PRIORITY_MAX;
        UtilList_AddFirst(sTaskWork->lists[i].list, &sTaskWork->lists[i].first);
        UtilList_AddLast(sTaskWork->lists[i].list, &sTaskWork->lists[i].last);
        sTaskWork->lists[i].enabled = TRUE;
    }
}

void UtilTask_Destroy(void) {
    int i;

    for (i = 0; i < TASK_LIST_MAX; i++) {
        UtilList_Delete(sTaskWork->lists[i].list);
        UtilDeque_Delete(sTaskWork->lists[i].freeTasks);
    }
    UtilHeap_FreeAndClear(&sTaskWork);
}

// Runs the tasks of a list
void UtilTask_RunList(int list) {
    UtilTask *task;
    int i;

    if (!sTaskWork->lists[list].enabled) {
        return;
    }

    for (task = (UtilTask *)sTaskWork->lists[list].first.node.next; task != &sTaskWork->lists[list].last;
         task = (UtilTask *)task->node.next) {
        task->func(task, task->arg);
    }

    for (i = 0; i < sTaskWork->lists[list].count; i++) {
        task = UtilDeque_Pop(sTaskWork->lists[list].endedTasks);
        if (task == NULL) {
            break;
        }
        UtilTask_Release(list, task);
    }
}

UtilTask *UtilTask_Add(int list, UtilTaskFunc func, void *arg, u8 priority) {
    return UtilTask_AddWithFreeArg(list, func, arg, priority, FALSE);
}

UtilTask *UtilTask_AddWithFreeArg(int list, UtilTaskFunc func, void *arg, u8 priority, u8 freeArg) {
    UtilTask *task = UtilDeque_Pop(sTaskWork->lists[list].freeTasks);
    UtilTask *next;
    OSIntrMode enabled;

    task->func = func;
    task->arg = arg;
    task->priority = priority;
    task->freeArg = freeArg;

    enabled = OS_DisableIrqMask(OS_IE_V_BLANK);
    next = (UtilTask *)sTaskWork->lists[list].first.node.next;
    while (TRUE) {
        if (priority < next->priority) {
            UtilList_InsertBefore(next, task);
            break;
        }
        next = (UtilTask *)next->node.next;
    }
    OS_EnableIrqMask(enabled);
    return task;
}

void UtilTask_SetFunc(UtilTask *task, UtilTaskFunc func) {
    task->func = func;
}

// Removes a task after all tasks of the list have run
void UtilTask_RemoveLater(int list, UtilTask *task) {
    UtilDeque_Push(sTaskWork->lists[list].endedTasks, task);
}

void UtilTask_Remove(int list, UtilTask *task) {
    UtilTask_Release(list, task);
}

void UtilTask_Release(int list, UtilTask *task) {
    if (task->freeArg) {
        UtilHeap_FreeAndClear(&task->arg);
    }
    UtilList_Remove(task);
    UtilDeque_Push(sTaskWork->lists[list].freeTasks, task);
}

void UtilTask_SetListEnabled(int list, BOOL enabled) {
    sTaskWork->lists[list].enabled = enabled;
}
