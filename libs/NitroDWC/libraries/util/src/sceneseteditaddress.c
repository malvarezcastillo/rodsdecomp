#include <util_private.h>

#include <string.h>
#include <stdlib.h>

typedef struct AddressWork {
    UtilCanvas *canvas;
    GXOamAttr *cursor;
    // The cursor reuses the terminator of the initial formatted address.
    union {
        u8 formatted[13];
        struct {
            u8 text[12];
            u8 octet;
        };
    };
    u8 result;
} AddressWork; // size: 0x18

static AddressWork *sEdit;
static const u8 sColumns[] = {49, 61, 73, 90, 102, 114, 131, 143, 155, 172, 184, 196};
static const UtilPoint sGlyphSize = {11, 16};

static void UtilSceneSetEditAddress_LoadGraphics(void);
static void UtilSceneSetEditAddress_FadeIn(void);
static void UtilSceneSetEditAddress_WaitFadeIn(void);
static void UtilSceneSetEditAddress_WaitKeyboardOpen(void);
static void UtilSceneSetEditAddress_Update(void);
static void UtilSceneSetEditAddress_UpdateInput(void);
static BOOL UtilSceneSetEditAddress_IsOctetFull(int limit);
static void UtilSceneSetEditAddress_UpdateAfterInput(void);
static void UtilSceneSetEditAddress_StartCloseDelay(void);
static void UtilSceneSetEditAddress_CloseKeyboard(void);
static void UtilSceneSetEditAddress_WaitKeyboardClose(void);
static void UtilSceneSetEditAddress_End(void);
static void UtilSceneSetEditAddress_DrawText(void);
static void UtilSceneSetEditAddress_UpdateCursor(void);
static void UtilSceneSetEditAddress_WaitConfirmWindow(void);
static void UtilSceneSetEditAddress_WaitConfirmWindowClose(void);
static void UtilSceneSetEditAddress_NormalizeText(void);
static BOOL UtilSceneSetEditAddress_IsTextValid(void);
static void UtilSceneSetEditAddress_WaitErrorWindow(void);
static void UtilSceneSetEditAddress_WaitErrorWindowClose(void);

void UtilSceneSetEditAddress_Start(void) {
    void (*getters[])(u8 *) = {UtilSetting_GetIp, UtilSetting_GetNetmask, UtilSetting_GetRouter, UtilSetting_GetDns1,
                               UtilSetting_GetDns2};
    u8 comments[] = {63, 64, 65, 66, 67};
    int field;

    sEdit = UtilHeap_AllocClear(sizeof(AddressWork), 4);
    UtilMain_GetSceneArgs(&field, NULL);
    getters[field](sEdit->formatted);
    if (memcmp(sEdit->text, "  0", 3) != 0) {
        sEdit->octet = 3;
    } else {
        MI_CpuClear8(sEdit->text, 12);
        sEdit->octet = 0;
    }
    UtilSceneSetEditAddress_LoadGraphics();
    UtilHeadline_Load(field + 11);
    UtilComment_Show(comments[field], -1, 0);
    UtilCommon_ShowStep(2);
    sEdit->canvas = UtilFont_CreateBgCanvas(0, 0);
    sEdit->cursor = UtilCellInfo_CreateObj(0, 63);
    G2_SetOBJPriority(sEdit->cursor, 3);
    UtilSceneSetEditAddress_UpdateCursor();
    UtilSceneSetEditAddress_DrawText();
    UtilMain_SetScene(UtilSceneSetEditAddress_FadeIn);
}

static void UtilSceneSetEditAddress_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/ybObjKb.ncl.l", GX_LoadOBJPltt);
    UtilCommon_LoadGraphics("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    UtilCommon_LoadGraphics("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    UtilCommon_LoadGraphics("char/xb4EditAddr.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(2);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetEditAddress_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneSetEditAddress_WaitFadeIn);
}

static void UtilSceneSetEditAddress_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilKeyboard10_Open();
    UtilSound_Play(20);
    if (!sEdit->octet) {
        UtilKeyboard10_SetDeleteEnabled(FALSE);
        UtilKeyboard10_SetAdvanceEnabled(FALSE);
    } else {
        if (UtilSceneSetEditAddress_IsOctetFull(26)) {
            UtilKeyboard10_SetDigitInputEnabled(FALSE);
        }
        UtilKeyboard10_SetAdvanceEnabled(FALSE);
    }
    UtilMain_SetScene(UtilSceneSetEditAddress_WaitKeyboardOpen);
}

static void UtilSceneSetEditAddress_WaitKeyboardOpen(void) {
    if (UtilKeyboard10_GetKey() == 0x1f) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetEditAddress_Update);
}

static void UtilSceneSetEditAddress_Update(void) {
    UtilSceneSetEditAddress_UpdateInput();
    UtilSceneSetEditAddress_UpdateAfterInput();
}

static void UtilSceneSetEditAddress_UpdateInput(void) {
    int key = UtilKeyboard10_GetKey();
    int pos;
    u8 *text;

    switch (key) {
        case 0:
            return;
        case 0x10:
            if (sEdit->octet == 0 && !sEdit->text[2]) {
                break;
            }
            UtilSound_Play(3);
            if (!sEdit->text[sEdit->octet * 3 + 2]) {
                sEdit->octet--;
            }
            MI_CpuClear8(sEdit->text + sEdit->octet * 3, 3);
            if (sEdit->octet == 0 && !sEdit->text[2]) {
                UtilKeyboard10_SetDeleteEnabled(FALSE);
            }
            UtilKeyboard10_SetDigitInputEnabled(TRUE);
            UtilKeyboard10_SetAdvanceEnabled(FALSE);
            break;
        case 0x11:
            if (sEdit->octet >= 3 || !sEdit->text[sEdit->octet * 3 + 2]) {
                break;
            }
            UtilSound_Play(1);
            sEdit->octet++;
            UtilKeyboard10_SetAdvanceEnabled(FALSE);
            break;
        case 0x12:
            sEdit->result = 0;
            UtilSound_Play(7);
            UtilMain_SetScene(UtilSceneSetEditAddress_StartCloseDelay);
            return;
        case 0x13:
            if (UtilSceneSetEditAddress_IsTextValid()) {
                UtilSound_Play(6);
                sEdit->result = 1;
            } else {
                sEdit->result = 2;
                UtilSound_Play(9);
            }
            sEdit->octet = 3;
            G2_SetOBJEffect(sEdit->cursor, GX_OAM_EFFECT_NODISPLAY, 0);
            UtilSceneSetEditAddress_UpdateCursor();
            UtilSceneSetEditAddress_NormalizeText();
            UtilMain_SetScene(UtilSceneSetEditAddress_StartCloseDelay);
            return;
        default:
            if (sEdit->octet == 3 && UtilSceneSetEditAddress_IsOctetFull(26)) {
                break;
            }
            UtilSound_Play(1);
            text = sEdit->text;
            pos = sEdit->octet * 3;
            if (!text[pos + 2]) {
                text[pos + 2] = key;
            } else if (!text[pos + 1]) {
                text[pos + 1] = text[pos + 2];
                text[pos + 2] = key;
                if (UtilSceneSetEditAddress_IsOctetFull(26) && sEdit->octet < 3) {
                    sEdit->octet++;
                }
            } else {
                text[pos] = text[pos + 1];
                text[pos + 1] = text[pos + 2];
                text[pos + 2] = key;
                if (sEdit->octet < 3) {
                    sEdit->octet++;
                }
            }
            UtilKeyboard10_SetDeleteEnabled(TRUE);
            if (sEdit->octet < 3) {
                UtilKeyboard10_SetAdvanceEnabled(TRUE);
            } else {
                UtilKeyboard10_SetAdvanceEnabled(FALSE);
            }
            if (sEdit->octet == 3 && UtilSceneSetEditAddress_IsOctetFull(26)) {
                UtilKeyboard10_SetDigitInputEnabled(FALSE);
            }
            break;
    }
    UtilSceneSetEditAddress_DrawText();
    UtilSceneSetEditAddress_UpdateCursor();
}

// After two digits, an octet of 26 or more cannot take another digit.
static BOOL UtilSceneSetEditAddress_IsOctetFull(int limit) {
    u8 digits[4];
    int pos = sEdit->octet * 3;
    int i;

    if (sEdit->text[pos] != 0 && sEdit->text[pos] != ' ') {
        return TRUE;
    }
    MI_CpuCopy8(sEdit->text + pos, digits, 3);
    digits[3] = 0;
    for (i = 0; i < 3; i++) {
        if (digits[i]) {
            break;
        }
        digits[i] = ' ';
    }
    return atoi((char *)digits) >= limit;
}

static void UtilSceneSetEditAddress_UpdateAfterInput(void) {}

static void UtilSceneSetEditAddress_StartCloseDelay(void) {
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneSetEditAddress_CloseKeyboard);
}

static void UtilSceneSetEditAddress_CloseKeyboard(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    UtilKeyboard10_Close();
    UtilSound_Play(21);
    UtilMain_SetScene(UtilSceneSetEditAddress_WaitKeyboardClose);
}

static void UtilSceneSetEditAddress_WaitKeyboardClose(void) {
    if (UtilKeyboard10_IsOpen()) {
        return;
    }
    if (sEdit->result == 0) {
        UtilMain_SetScene(UtilSceneSetEditAddress_End);
        return;
    }
    if (sEdit->result == 2) {
        UtilWindow_Open(6, 3, TRUE, -1, 0);
        UtilMain_SetScene(UtilSceneSetEditAddress_WaitErrorWindow);
        return;
    }
    UtilWindow_Open(71, 2, TRUE, -1, 0);
    UtilMain_SetScene(UtilSceneSetEditAddress_WaitConfirmWindow);
}

static void UtilSceneSetEditAddress_End(void) {
    int field;

    UtilComment_Hide();
    UtilObj_FreeOam(sEdit->cursor);
    UtilFont_DeleteBgCanvasOfScreen(0);
    UtilCommon_LoadGraphics("char/ybObjMain.ncl.l", GX_LoadOBJPltt);
    UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    UtilMain_GetSceneArgs(&field, NULL);
    if (field >= 3) {
        field++;
    }
    UtilMain_SetStepButtonModes(2, 1);
    UtilMain_SetSceneArgs(0, field + 3);
    UtilMain_SetScene(UtilSceneSetList_Start);
    UtilHeap_FreeAndClear(&sEdit);
}

static void UtilSceneSetEditAddress_DrawText(void) {
    UtilTextBox box = {0, 41, 0, 0};
    u16 glyph[2];
    int i;

    box.width = sGlyphSize.x;
    box.height = sGlyphSize.y;
    UtilFont_ClearCanvas(sEdit->canvas, 0);
    glyph[1] = 0;
    for (i = 0; i < 12; i++) {
        glyph[0] = sEdit->text[i];
        box.x = sColumns[i];
        UtilFont_DrawTextRect(sEdit->canvas, box.x, box.y, box.width, box.height, 2,
                              NNS_G2D_HORIZONTALALIGN_CENTER | NNS_G2D_VERTICALALIGN_MIDDLE, glyph);
    }
    UtilFont_SetCanvasDirty(sEdit->canvas);
}

static void UtilSceneSetEditAddress_UpdateCursor(void) {
    int octet = sEdit->octet;

    if (octet > 3) {
        octet = 3;
    }
    G2_SetOBJPosition(sEdit->cursor, sColumns[octet * 3 + 2], 40);
}

static void UtilSceneSetEditAddress_WaitConfirmWindow(void) {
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
    UtilMain_SetScene(UtilSceneSetEditAddress_WaitConfirmWindowClose);
}

static void UtilSceneSetEditAddress_WaitConfirmWindowClose(void) {
    void (*setters[])(const u8 *) = {UtilSetting_SetIp, UtilSetting_SetNetmask, UtilSetting_SetRouter,
                                     UtilSetting_SetDns1, UtilSetting_SetDns2};
    int field;

    if (UtilWindow_IsOpen()) {
        return;
    }
    if (!sEdit->result) {
        G2_SetOBJEffect(sEdit->cursor, GX_OAM_EFFECT_NONE, 0);
        UtilMain_SetScene(UtilSceneSetEditAddress_WaitFadeIn);
        return;
    }
    UtilMain_GetSceneArgs(&field, NULL);
    setters[field](sEdit->text);
    UtilMain_SetScene(UtilSceneSetEditAddress_End);
}

static void UtilSceneSetEditAddress_NormalizeText(void) {
    u8 *digits;
    int i, j;

    for (i = 0; i < 4; i++) {
        digits = sEdit->text + i * 3;
        for (j = 0; j < 3; j++) {
            if (digits[j] != '0' && digits[j] != ' ' && digits[j] != 0) {
                break;
            }
            digits[j] = j == 2 ? '0' : ' ';
        }
    }
    UtilSceneSetEditAddress_DrawText();
}

static BOOL UtilSceneSetEditAddress_IsTextValid(void) {
    u8 max[] = "255";
    int field;
    u8 address[4];
    u8 *digits;
    int i, j;
    BOOL zero;

    for (i = 0; i < 4; i++) {
        digits = sEdit->text + i * 3;
        if (digits[0] == ' ') {
            continue;
        }
        for (j = 0; j < 3; j++) {
            if (digits[j] > max[j]) {
                return FALSE;
            }
            if (digits[j] < max[j]) {
                break;
            }
        }
    }
    UtilSetting_ParseAddress(sEdit->text, address);
    UtilMain_GetSceneArgs(&field, NULL);
    if (field == 1) {
        zero = FALSE;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 8; j++) {
                if (zero) {
                    if (address[i] & (1 << (7 - j))) {
                        return FALSE;
                    }
                } else if (!(address[i] & (1 << (7 - j)))) {
                    zero = TRUE;
                }
            }
        }
        return TRUE;
    }
    return DWC_BACKUPlCheckAddress(address) != 0;
}

static void UtilSceneSetEditAddress_WaitErrorWindow(void) {
    if (UtilWindow_GetSelection() != 0) {
        return;
    }
    UtilSound_Play(6);
    UtilWindow_Close();
    UtilMain_SetScene(UtilSceneSetEditAddress_WaitErrorWindowClose);
}

static void UtilSceneSetEditAddress_WaitErrorWindowClose(void) {
    if (UtilWindow_IsOpen()) {
        return;
    }
    G2_SetOBJEffect(sEdit->cursor, GX_OAM_EFFECT_NONE, 0);
    UtilMain_SetScene(UtilSceneSetEditAddress_WaitFadeIn);
}
