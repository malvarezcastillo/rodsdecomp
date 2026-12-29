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

static void func_ov062_021841cc(UtilTask *task, void *arg);
static void func_ov062_02184260(UtilTask *task, void *arg);

void func_ov062_021840c0(UtilMoveCallback callback) {
    sMove = func_ov062_02199914(sizeof(MoveWork), 32);
    sMove->callback = callback;
    sMove->pending = FALSE;
    sMove->stopping = FALSE;
    {
        UtilMoveConfig config = sConfig;

        config.title = func_ov062_0218407c(gUtilMessages, 0);
        config.description = func_ov062_0218407c(gUtilMessages, 1);
        config.language = func_ov062_02183f68();
        func_ov062_02196e94(&sMove->work, &config);
    }
    if (!func_ov062_021970e0()) {
        OS_Terminate();
    }
    sMove->task = func_ov062_0219abe0(0, func_ov062_02184260, NULL, UTIL_TASK_PRIORITY_UI);
}

void func_ov062_021841ac(void) {
    func_ov062_0219abe0(0, func_ov062_021841cc, NULL, UTIL_TASK_PRIORITY_UI);
}

static void func_ov062_021841cc(UtilTask *task, void *arg) {
    if (!func_ov062_02196f84()) {
        return;
    }
    sMove->stopping = TRUE;
    func_ov062_0219ac88(0, task);
}

BOOL func_ov062_02184208(void) {
    return sMove == NULL;
}

void func_ov062_02184224(UtilMoveCallback callback) {
    sMove->callback = callback;
}

void func_ov062_0218423c(void) {
    func_ov062_02197128();
}

const MBUserInfo *func_ov062_02184248(void) {
    return &sMove->child;
}

static inline void Notify(int event) {
    if (sMove->callback == NULL) {
        sMove->pending = TRUE;
    } else {
        sMove->callback(event);
    }
}

static void func_ov062_02184260(UtilTask *task, void *arg) {
    u8 state, changed;

    func_ov062_0219715c();
    if (sMove->pending && !sMove->stopping) {
        if (sMove->callback != NULL) {
            sMove->callback(0);
        }
        return;
    }
    func_ov062_021974e0(&state, &changed);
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
            MI_CpuCopy16(func_ov062_02197524(), &sMove->child, sizeof(MBUserInfo));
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
            func_ov062_0219ac88(0, task);
            func_ov062_02199938(&sMove);
            break;
    }
}
