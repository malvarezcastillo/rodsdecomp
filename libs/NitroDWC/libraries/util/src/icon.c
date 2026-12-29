#include <util_private.h>

typedef struct IconWork {
    GXOamAttr *oam;
    UtilTask *task;
    s8 type;
} IconWork; // size: 0xc

static const UtilPoint sPosition = {229, 38};
static const u8 sLinkIcons[][4] = {{24, 23, 22, 21}, {95, 94, 93, 92}};
static IconWork *sIcon;

static void func_ov062_02180548(UtilTask *task, void *arg);

void func_ov062_0218044c(int type) {
    if (sIcon != NULL) {
        return;
    }
    sIcon = func_ov062_02199914(sizeof(IconWork), 4);
    sIcon->type = type;
    sIcon->oam = func_ov062_0219880c(0, sLinkIcons[type][0]);
    G2_SetOBJPosition(sIcon->oam, sPosition.x, sPosition.y);
    G2_SetOBJPriority(sIcon->oam, 2);
    sIcon->task = func_ov062_0219abe0(0, func_ov062_02180548, NULL, UTIL_TASK_PRIORITY_UI);
}

void func_ov062_02180504(void) {
    if (sIcon == NULL) {
        return;
    }
    func_ov062_0219aca8(0, sIcon->task);
    func_ov062_0219a420(sIcon->oam);
    func_ov062_02199938(&sIcon);
}

static void func_ov062_02180548(UtilTask *task, void *arg) {
    int level = 0;
    BOOL enabled = OS_DisableIrq();

    if (WM_GetAllowedChannel() != 0x8000) {
        level = WM_GetLinkLevel();
    }
    OS_RestoreIrq(enabled);
    func_ov062_02198778(0, sLinkIcons[sIcon->type][level], sIcon->oam);
    G2_SetOBJPosition(sIcon->oam, sPosition.x, sPosition.y);
    G2_SetOBJPriority(sIcon->oam, 2);
}
