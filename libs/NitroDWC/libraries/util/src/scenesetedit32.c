#include <util_private.h>

typedef struct EditWork {
    UtilCanvas *canvas;
    GXOamAttr *cursor;
    u8 text[33];
    u8 length;
    u8 result;
} EditWork; // size: 0x2c

static const UtilPoint sGlyphSize = {14, 16};
static const u8 sRows[] = {32, 49};
static const u8 sColumns[] = {8, 23, 38, 53, 68, 83, 98, 113, 128, 143, 158, 173, 188, 203, 218, 233};
static EditWork *sEdit;

static void UtilSceneSetEdit32_LoadGraphics(void);
static void UtilSceneSetEdit32_FadeIn(void);
static void UtilSceneSetEdit32_WaitFadeIn(void);
static void UtilSceneSetEdit32_WaitKeyboardOpen(void);
static void UtilSceneSetEdit32_Update(void);
static void UtilSceneSetEdit32_UpdateInput(void);
static void UtilSceneSetEdit32_UpdateAfterInput(void);
static void UtilSceneSetEdit32_StartCloseDelay(void);
static void UtilSceneSetEdit32_CloseKeyboard(void);
static void UtilSceneSetEdit32_WaitKeyboardClose(void);
static void UtilSceneSetEdit32_End(void);
static void UtilSceneSetEdit32_DrawText(void);
static void UtilSceneSetEdit32_UpdateCursor(void);
static void UtilSceneSetEdit32_WaitConfirmWindow(void);
static void UtilSceneSetEdit32_WaitConfirmWindowClose(void);
static BOOL UtilSceneSetEdit32_IsTextValid(void);
static void UtilSceneSetEdit32_WaitErrorWindow(void);
static void UtilSceneSetEdit32_WaitErrorWindowClose(void);

void UtilSceneSetEdit32_Start(void) {
    int field, fromScan;
    u8 comments[] = {62, 61};

    sEdit = UtilHeap_AllocClear(sizeof(EditWork), 4);
    UtilMain_GetSceneArgs(&field, &fromScan);
    if (field == 0) {
        UtilSetting_GetSsid(sEdit->text);
        sEdit->length = UtilStr_GetLength(sEdit->text, 32);
    }
    UtilSceneSetEdit32_LoadGraphics();
    UtilHeadline_Load(field + 9);
    if (fromScan == 1) {
        UtilComment_Show(53, -1, 0);
    } else {
        UtilComment_Show(comments[field], -1, 0);
    }
    UtilCommon_ShowStep(2);
    sEdit->canvas = UtilFont_CreateBgCanvas(0, 0);
    sEdit->cursor = UtilCellInfo_CreateObj(0, 62);
    G2_SetOBJPriority(sEdit->cursor, 3);
    UtilSceneSetEdit32_UpdateCursor();
    UtilSceneSetEdit32_DrawText();
    UtilMain_SetScene(UtilSceneSetEdit32_FadeIn);
}

static void UtilSceneSetEdit32_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/ybObjKb.ncl.l", GX_LoadOBJPltt);
    UtilCommon_LoadGraphics("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    UtilCommon_LoadGraphics("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    UtilCommon_LoadGraphics("char/xb4Edit.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(2);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetEdit32_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneSetEdit32_WaitFadeIn);
}

static void UtilSceneSetEdit32_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilKeyboard_Open();
    UtilSound_Play(20);
    if (sEdit->length == 0) {
        UtilKeyboard_SetDeleteEnabled(FALSE);
    }
    if (sEdit->length == 32) {
        UtilKeyboard_SetCharInputEnabled(FALSE);
    }
    UtilMain_SetScene(UtilSceneSetEdit32_WaitKeyboardOpen);
}

static void UtilSceneSetEdit32_WaitKeyboardOpen(void) {
    if (UtilKeyboard_GetKey() == 0xff) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetEdit32_Update);
}

static void UtilSceneSetEdit32_Update(void) {
    UtilSceneSetEdit32_UpdateInput();
    UtilSceneSetEdit32_UpdateAfterInput();
}

static void UtilSceneSetEdit32_UpdateInput(void) {
    int key = UtilKeyboard_GetKey();

    switch (key) {
        case 0:
            break;
        case 0x80:
            if (sEdit->length == 0) {
                break;
            }
            UtilSound_Play(3);
            sEdit->length--;
            sEdit->text[sEdit->length] = 0;
            if (sEdit->length == 0) {
                UtilKeyboard_SetDeleteEnabled(FALSE);
            }
            UtilKeyboard_SetCharInputEnabled(TRUE);
            break;
        case 0x82:
            UtilSound_Play(7);
            sEdit->result = 0;
            UtilMain_SetScene(UtilSceneSetEdit32_StartCloseDelay);
            return;
        case 0x83:
            if (UtilSceneSetEdit32_IsTextValid()) {
                UtilSound_Play(6);
                sEdit->result = 1;
            } else {
                sEdit->result = 2;
                UtilSound_Play(9);
            }
            G2_SetOBJEffect(sEdit->cursor, GX_OAM_EFFECT_NODISPLAY, 0);
            UtilMain_SetScene(UtilSceneSetEdit32_StartCloseDelay);
            return;
        case 0xe01d:
        default:
            if (sEdit->length == 32) {
                break;
            }
            UtilSound_Play(1);
            sEdit->text[sEdit->length] = key;
            sEdit->length++;
            UtilKeyboard_SetDeleteEnabled(TRUE);
            if (sEdit->length == 32) {
                UtilKeyboard_SetCharInputEnabled(FALSE);
            }
            break;
    }
    UtilSceneSetEdit32_DrawText();
    UtilSceneSetEdit32_UpdateCursor();
}

static void UtilSceneSetEdit32_UpdateAfterInput(void) {}

static void UtilSceneSetEdit32_StartCloseDelay(void) {
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneSetEdit32_CloseKeyboard);
}

static void UtilSceneSetEdit32_CloseKeyboard(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    UtilKeyboard_Close();
    UtilSound_Play(21);
    UtilMain_SetScene(UtilSceneSetEdit32_WaitKeyboardClose);
}

static void UtilSceneSetEdit32_WaitKeyboardClose(void) {
    int messages[] = {71, 72};
    int fromScan;

    if (UtilKeyboard_IsOpen()) {
        return;
    }
    if (sEdit->result == 0) {
        UtilMain_SetScene(UtilSceneSetEdit32_End);
        return;
    }
    if (sEdit->result == 2) {
        UtilWindow_Open(6, 3, TRUE, -1, 0);
        UtilMain_SetScene(UtilSceneSetEdit32_WaitErrorWindow);
        return;
    }
    UtilMain_GetSceneArgs(NULL, &fromScan);
    UtilWindow_Open(messages[fromScan], 2, TRUE, -1, 0);
    UtilMain_SetScene(UtilSceneSetEdit32_WaitConfirmWindow);
}

static void UtilSceneSetEdit32_End(void) {
    int field, fromScan;

    UtilComment_Hide();
    UtilObj_FreeOam(sEdit->cursor);
    UtilFont_DeleteBgCanvasOfScreen(0);
    UtilCommon_LoadGraphics("char/ybObjMain.ncl.l", GX_LoadOBJPltt);
    UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    UtilMain_GetSceneArgs(&field, &fromScan);
    if (!fromScan) {
        UtilMain_SetStepButtonModes(2, 1);
        UtilMain_SetSceneArgs(0, field);
        UtilMain_SetScene(UtilSceneSetList_Start);
    } else if (!sEdit->result) {
        UtilMain_SetStepButtonModes(0, 1);
        UtilMain_SetSceneArgs(1, 0);
        UtilMain_SetScene(UtilSceneSetApList_Start);
    } else {
        UtilMain_SetStepButtonModes(0, 0);
        UtilMain_SetSceneArgs(0, 1);
        UtilMain_SetScene(UtilSceneSetTestConfirm_Start);
    }
    UtilHeap_FreeAndClear(&sEdit);
}

static void UtilSceneSetEdit32_DrawText(void) {
    UtilTextBox box = {0};
    u16 glyph[2];
    int column, i;

    box.y = sRows[0];
    box.width = sGlyphSize.x;
    box.height = sGlyphSize.y;
    UtilFont_ClearCanvas(sEdit->canvas, 0);
    glyph[1] = 0;
    for (i = 0, column = 0; i < 32; i++, column++) {
        if (i == 16) {
            column = 0;
            box.y = sRows[1];
        }
        if (sEdit->text[i] == ' ') {
            glyph[0] = 0xe01d;
        } else {
            glyph[0] = sEdit->text[i];
        }
        box.x = sColumns[column];
        UtilFont_DrawTextRect(sEdit->canvas, box.x, box.y, box.width, box.height, 2,
                              NNS_G2D_HORIZONTALALIGN_CENTER | NNS_G2D_VERTICALALIGN_MIDDLE, glyph);
    }
    UtilFont_SetCanvasDirty(sEdit->canvas);
}

static void UtilSceneSetEdit32_UpdateCursor(void) {
    int column = sEdit->length & 15;
    int row = sEdit->length >> 4;

    if (sEdit->length >= 32) {
        row = 1;
        column = 15;
    }
    G2_SetOBJPosition(sEdit->cursor, sColumns[column], sRows[row]);
}

static void UtilSceneSetEdit32_WaitConfirmWindow(void) {
    sEdit->result = UtilWindow_GetSelection();
    switch (sEdit->result) {
        case 0:
            UtilSound_Play(7);
            break;
        case 1:
            UtilSound_Play(14);
            break;
        default:
            return;
    }
    UtilWindow_Close();
    UtilMain_SetScene(UtilSceneSetEdit32_WaitConfirmWindowClose);
}

static void UtilSceneSetEdit32_WaitConfirmWindowClose(void) {
    void (*setters[])(const u8 *) = {UtilSetting_SetSsid, UtilSetting_SetWepKey};
    int field;

    if (UtilWindow_IsOpen()) {
        return;
    }
    if (!sEdit->result) {
        G2_SetOBJEffect(sEdit->cursor, GX_OAM_EFFECT_NONE, 0);
        UtilMain_SetScene(UtilSceneSetEdit32_WaitFadeIn);
        return;
    }
    UtilMain_GetSceneArgs(&field, NULL);
    setters[field](sEdit->text);
    UtilMain_SetScene(UtilSceneSetEdit32_End);
}

static BOOL UtilSceneSetEdit32_IsTextValid(void) {
    int field, fromScan;
    int length, i;

    UtilMain_GetSceneArgs(&field, &fromScan);
    if (fromScan == 1) {
        UtilComment_Show(53, -1, 0);
    }
    UtilMain_GetSceneArgs(&field, &fromScan);
    if (field == 0) {
        return sEdit->text[0] != 0;
    }
    if (fromScan == 1 && !sEdit->text[0]) {
        return FALSE;
    }
    length = UtilStr_GetLength(sEdit->text, 32);
    switch (length) {
        case 0:
        case 5:
        case 13:
        case 16:
            return TRUE;
        case 10:
        case 26:
        case 32:
            for (i = 0; i < length; i++) {
                u8 c = sEdit->text[i];
                if (c >= '0' && c <= '9') {
                    continue;
                }
                if (c >= 'A' && c <= 'F') {
                    continue;
                }
                if (c >= 'a' && c <= 'f') {
                    continue;
                }
                return FALSE;
            }
            return TRUE;
        default:
            return FALSE;
    }
}

static void UtilSceneSetEdit32_WaitErrorWindow(void) {
    if (UtilWindow_GetSelection() != 0) {
        return;
    }
    UtilSound_Play(6);
    UtilWindow_Close();
    UtilMain_SetScene(UtilSceneSetEdit32_WaitErrorWindowClose);
}

static void UtilSceneSetEdit32_WaitErrorWindowClose(void) {
    if (UtilWindow_IsOpen()) {
        return;
    }
    G2_SetOBJEffect(sEdit->cursor, GX_OAM_EFFECT_NONE, 0);
    UtilMain_SetScene(UtilSceneSetEdit32_WaitFadeIn);
}
