#include <util_private.h>

typedef struct MoveWork {
    UtilMoveTransfer work;
    MBUserInfo child;
    UtilMoveCallback callback;
    UtilTask *task;
    u8 pending;
    u8 stopping;
} MoveWork; // size: 0x1e2a4

static UtilMoveConfig sConfig = {"dwc:/move/child.srl",  NULL,  NULL, "dwc:/move/banner.char",
                                 "dwc:/move/banner.plt", 0x159, 0};
static MoveWork *sMove;

static void UtilMove_TryStop(UtilTask *task, void *arg);
static void UtilMove_Update(UtilTask *task, void *arg);

void UtilMove_Start(UtilMoveCallback callback) {
    sMove = UtilHeap_AllocClear(sizeof(MoveWork), 32);
    sMove->callback = callback;
    sMove->pending = FALSE;
    sMove->stopping = FALSE;
    {
        UtilMoveConfig config = sConfig;

        config.title = UtilMessage_GetText(gUtilMessages, 0);
        config.description = UtilMessage_GetText(gUtilMessages, 1);
        config.language = UtilMain_GetMoveLanguage();
        UtilMoveId_Init(&sMove->work, &config);
    }
    if (!UtilMoveId_Start()) {
        OS_Terminate();
    }
    sMove->task = UtilTask_Add(0, UtilMove_Update, NULL, UTIL_TASK_PRIORITY_UI);
}

void UtilMove_Stop(void) {
    UtilTask_Add(0, UtilMove_TryStop, NULL, UTIL_TASK_PRIORITY_UI);
}

static void UtilMove_TryStop(UtilTask *task, void *arg) {
    if (!UtilMoveId_Stop()) {
        return;
    }
    sMove->stopping = TRUE;
    UtilTask_RemoveLater(0, task);
}

BOOL UtilMove_IsStopped(void) {
    return sMove == NULL;
}

void UtilMove_SetCallback(UtilMoveCallback callback) {
    sMove->callback = callback;
}

void UtilMove_AcceptChild(void) {
    UtilMoveId_StartDownload();
}

const MBUserInfo *UtilMove_GetChildUser(void) {
    return &sMove->child;
}

static inline void Notify(int event) {
    if (sMove->callback == NULL) {
        sMove->pending = TRUE;
    } else {
        sMove->callback(event);
    }
}

static void UtilMove_Update(UtilTask *task, void *arg) {
    u8 state, changed;

    UtilMoveId_Update();
    if (sMove->pending && !sMove->stopping) {
        if (sMove->callback != NULL) {
            sMove->callback(0);
        }
        return;
    }
    UtilMoveId_GetState(&state, &changed);
    switch (state) {
        // The start-up states have no notification. Listing them preserves the original jump table.
        case 1:
        case 2:
        case 3:
        case 4:
            break;
        case 5:
            if (!changed) {
                return;
            }
            MI_CpuCopy16(UtilMoveId_GetChildUser(), &sMove->child, sizeof(MBUserInfo));
            Notify(0);
            break;
        case 13:
            if (!changed) {
                return;
            }
            Notify(1);
            break;
        case 20:
        case 23:
            if (!changed) {
                return;
            }
            Notify(3);
            break;
        case 26:
        case 29:
            if (!changed) {
                return;
            }
            Notify(4);
            break;
        case 12:
            if (!changed) {
                return;
            }
            Notify(2);
            break;
        case 34:
            UtilTask_RemoveLater(0, task);
            UtilHeap_FreeAndClear(&sMove);
            break;
    }
}
