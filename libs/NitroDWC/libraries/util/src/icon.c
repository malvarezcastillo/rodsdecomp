#include <util_private.h>

typedef struct IconWork {
    GXOamAttr *oam;
    UtilTask *task;
    s8 type;
} IconWork; // size: 0xc

static const UtilPoint sPosition = {229, 38};
static const u8 sLinkIcons[][4] = {{24, 23, 22, 21}, {95, 94, 93, 92}};
static IconWork *sIcon;

static void UtilIcon_Update(UtilTask *task, void *arg);

void UtilIcon_Create(int type) {
    if (sIcon != NULL) {
        return;
    }
    sIcon = UtilHeap_AllocClear(sizeof(IconWork), 4);
    sIcon->type = type;
    sIcon->oam = UtilCellInfo_CreateObj(0, sLinkIcons[type][0]);
    G2_SetOBJPosition(sIcon->oam, sPosition.x, sPosition.y);
    G2_SetOBJPriority(sIcon->oam, 2);
    sIcon->task = UtilTask_Add(0, UtilIcon_Update, NULL, UTIL_TASK_PRIORITY_UI);
}

void UtilIcon_Delete(void) {
    if (sIcon == NULL) {
        return;
    }
    UtilTask_Remove(0, sIcon->task);
    UtilObj_FreeOam(sIcon->oam);
    UtilHeap_FreeAndClear(&sIcon);
}

static void UtilIcon_Update(UtilTask *task, void *arg) {
    int level = 0;
    BOOL enabled = OS_DisableIrq();

    if (WM_GetAllowedChannel() != 0x8000) {
        level = WM_GetLinkLevel();
    }
    OS_RestoreIrq(enabled);
    UtilCellInfo_CopyAttributes(0, sLinkIcons[sIcon->type][level], sIcon->oam);
    G2_SetOBJPosition(sIcon->oam, sPosition.x, sPosition.y);
    G2_SetOBJPriority(sIcon->oam, 2);
}
