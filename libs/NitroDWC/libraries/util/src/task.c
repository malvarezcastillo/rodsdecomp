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

static const u8 data_ov062_021c9ab0[TASK_LIST_MAX] = {128, 32};
static TaskWork *data_ov062_021d26c8;

void func_ov062_0219a9d4(void) {
    int i;

    data_ov062_021d26c8 = func_ov062_02199914(sizeof(TaskWork), 4);
    for (i = 0; i < TASK_LIST_MAX; i++) {
        data_ov062_021d26c8->lists[i].count = data_ov062_021c9ab0[i];
        data_ov062_021d26c8->lists[i].tasks = func_ov062_02199914(data_ov062_021c9ab0[i] * sizeof(UtilTask), 4);
        data_ov062_021d26c8->lists[i].freeTasks =
            func_ov062_021988b4(data_ov062_021c9ab0[i], data_ov062_021d26c8->lists[i].tasks, sizeof(UtilTask));
        data_ov062_021d26c8->lists[i].endedTasks = func_ov062_02198880(data_ov062_021c9ab0[i]);
        data_ov062_021d26c8->lists[i].list = func_ov062_0219a220();
        data_ov062_021d26c8->lists[i].first.priority = 0;
        data_ov062_021d26c8->lists[i].last.priority = UTIL_TASK_PRIORITY_MAX;
        func_ov062_0219a2e0(data_ov062_021d26c8->lists[i].list, &data_ov062_021d26c8->lists[i].first);
        func_ov062_0219a2d0(data_ov062_021d26c8->lists[i].list, &data_ov062_021d26c8->lists[i].last);
        data_ov062_021d26c8->lists[i].enabled = TRUE;
    }
}

void func_ov062_0219aae8(void) {
    int i;

    for (i = 0; i < TASK_LIST_MAX; i++) {
        func_ov062_0219a24c(data_ov062_021d26c8->lists[i].list);
        func_ov062_021988f4(data_ov062_021d26c8->lists[i].freeTasks);
    }
    func_ov062_02199938(&data_ov062_021d26c8);
}

// Runs the tasks of a list
void func_ov062_0219ab30(int list) {
    UtilTask *task;
    int i;

    if (!data_ov062_021d26c8->lists[list].enabled) {
        return;
    }

    for (task = (UtilTask *)data_ov062_021d26c8->lists[list].first.node.next;
         task != &data_ov062_021d26c8->lists[list].last; task = (UtilTask *)task->node.next) {
        task->func(task, task->arg);
    }

    for (i = 0; i < data_ov062_021d26c8->lists[list].count; i++) {
        task = func_ov062_02198968(data_ov062_021d26c8->lists[list].endedTasks);
        if (task == NULL) {
            break;
        }
        func_ov062_0219acb4(list, task);
    }
}

UtilTask *func_ov062_0219abe0(int list, UtilTaskFunc func, void *arg, u8 priority) {
    return func_ov062_0219abf4(list, func, arg, priority, FALSE);
}

UtilTask *func_ov062_0219abf4(int list, UtilTaskFunc func, void *arg, u8 priority, u8 freeArg) {
    UtilTask *task = func_ov062_02198968(data_ov062_021d26c8->lists[list].freeTasks);
    UtilTask *next;
    OSIntrMode enabled;

    task->func = func;
    task->arg = arg;
    task->priority = priority;
    task->freeArg = freeArg;

    enabled = OS_DisableIrqMask(OS_IE_V_BLANK);
    next = (UtilTask *)data_ov062_021d26c8->lists[list].first.node.next;
    while (TRUE) {
        if (priority < next->priority) {
            func_ov062_0219a2a0(next, task);
            break;
        }
        next = (UtilTask *)next->node.next;
    }
    OS_EnableIrqMask(enabled);
    return task;
}

void func_ov062_0219ac80(UtilTask *task, UtilTaskFunc func) {
    task->func = func;
}

// Removes a task after all tasks of the list have run
void func_ov062_0219ac88(int list, UtilTask *task) {
    func_ov062_02198910(data_ov062_021d26c8->lists[list].endedTasks, task);
}

void func_ov062_0219aca8(int list, UtilTask *task) {
    func_ov062_0219acb4(list, task);
}

void func_ov062_0219acb4(int list, UtilTask *task) {
    if (task->freeArg) {
        func_ov062_02199938(&task->arg);
    }
    func_ov062_0219a268(task);
    func_ov062_02198910(data_ov062_021d26c8->lists[list].freeTasks, task);
}

void func_ov062_0219acf8(int list, BOOL enabled) {
    data_ov062_021d26c8->lists[list].enabled = enabled;
}
