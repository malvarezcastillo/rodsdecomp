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

static void func_ov062_0218a25c(void);
static void func_ov062_0218a318(void);
static void func_ov062_0218a36c(void);
static void func_ov062_0218a3f8(void);
static void func_ov062_0218a418(void);
static void func_ov062_0218a428(void);
static BOOL func_ov062_0218a738(int limit);
static void func_ov062_0218a7cc(void);
static void func_ov062_0218a7d0(void);
static void func_ov062_0218a7ec(void);
static void func_ov062_0218a81c(void);
static void func_ov062_0218a8a8(void);
static void func_ov062_0218a94c(void);
static void func_ov062_0218aa10(void);
static void func_ov062_0218aa64(void);
static void func_ov062_0218aac0(void);
static void func_ov062_0218ab74(void);
static BOOL func_ov062_0218abec(void);
static void func_ov062_0218ad40(void);
static void func_ov062_0218ad6c(void);

void func_ov062_0218a0e8(void) {
    void (*getters[])(u8 *) = {func_ov062_021928f8, func_ov062_02192938, func_ov062_02192978, func_ov062_021929bc,
                               func_ov062_02192a00};
    u8 comments[] = {63, 64, 65, 66, 67};
    int field;

    sEdit = func_ov062_02199914(sizeof(AddressWork), 4);
    func_ov062_02183ee8(&field, NULL);
    getters[field](sEdit->formatted);
    if (memcmp(sEdit->text, "  0", 3) != 0) {
        sEdit->octet = 3;
    } else {
        MI_CpuClear8(sEdit->text, 12);
        sEdit->octet = 0;
    }
    func_ov062_0218a25c();
    func_ov062_02180380(field + 11);
    func_ov062_0217fd54(comments[field], -1, 0);
    func_ov062_0217ff00(2);
    sEdit->canvas = func_ov062_02198f28(0, 0);
    sEdit->cursor = func_ov062_0219880c(0, 63);
    G2_SetOBJPriority(sEdit->cursor, 3);
    func_ov062_0218aa10();
    func_ov062_0218a94c();
    func_ov062_02183e88(func_ov062_0218a318);
}

static void func_ov062_0218a25c(void) {
    func_ov062_0217fec0("char/ybObjKb.ncl.l", GX_LoadOBJPltt);
    func_ov062_0217fec0("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    func_ov062_0217fec0("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    func_ov062_0217fec0("char/xb4EditAddr.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(2);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_0218a318(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(1, GX_PLANEMASK_BG0);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_0218a36c);
}

static void func_ov062_0218a36c(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0218229c();
    func_ov062_02193240(20);
    if (!sEdit->octet) {
        func_ov062_02182620(FALSE);
        func_ov062_02182648(FALSE);
    } else {
        if (func_ov062_0218a738(26)) {
            func_ov062_02182634(FALSE);
        }
        func_ov062_02182648(FALSE);
    }
    func_ov062_02183e88(func_ov062_0218a3f8);
}

static void func_ov062_0218a3f8(void) {
    if (func_ov062_0218260c() == 0x1f) {
        return;
    }
    func_ov062_02183e88(func_ov062_0218a418);
}

static void func_ov062_0218a418(void) {
    func_ov062_0218a428();
    func_ov062_0218a7cc();
}

static void func_ov062_0218a428(void) {
    int key = func_ov062_0218260c();
    int pos;
    u8 *text;

    switch (key) {
        case 0:
            return;
        case 0x10:
            if (sEdit->octet == 0 && !sEdit->text[2]) {
                break;
            }
            func_ov062_02193240(3);
            if (!sEdit->text[sEdit->octet * 3 + 2]) {
                sEdit->octet--;
            }
            MI_CpuClear8(sEdit->text + sEdit->octet * 3, 3);
            if (sEdit->octet == 0 && !sEdit->text[2]) {
                func_ov062_02182620(FALSE);
            }
            func_ov062_02182634(TRUE);
            func_ov062_02182648(FALSE);
            break;
        case 0x11:
            if (sEdit->octet >= 3 || !sEdit->text[sEdit->octet * 3 + 2]) {
                break;
            }
            func_ov062_02193240(1);
            sEdit->octet++;
            func_ov062_02182648(FALSE);
            break;
        case 0x12:
            sEdit->result = 0;
            func_ov062_02193240(7);
            func_ov062_02183e88(func_ov062_0218a7d0);
            return;
        case 0x13:
            if (func_ov062_0218abec()) {
                func_ov062_02193240(6);
                sEdit->result = 1;
            } else {
                sEdit->result = 2;
                func_ov062_02193240(9);
            }
            sEdit->octet = 3;
            G2_SetOBJEffect(sEdit->cursor, GX_OAM_EFFECT_NODISPLAY, 0);
            func_ov062_0218aa10();
            func_ov062_0218ab74();
            func_ov062_02183e88(func_ov062_0218a7d0);
            return;
        default:
            if (sEdit->octet == 3 && func_ov062_0218a738(26)) {
                break;
            }
            func_ov062_02193240(1);
            text = sEdit->text;
            pos = sEdit->octet * 3;
            if (!text[pos + 2]) {
                text[pos + 2] = key;
            } else if (!text[pos + 1]) {
                text[pos + 1] = text[pos + 2];
                text[pos + 2] = key;
                if (func_ov062_0218a738(26) && sEdit->octet < 3) {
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
            func_ov062_02182620(TRUE);
            if (sEdit->octet < 3) {
                func_ov062_02182648(TRUE);
            } else {
                func_ov062_02182648(FALSE);
            }
            if (sEdit->octet == 3 && func_ov062_0218a738(26)) {
                func_ov062_02182634(FALSE);
            }
            break;
    }
    func_ov062_0218a94c();
    func_ov062_0218aa10();
}

// After two digits, an octet of 26 or more cannot take another digit.
static BOOL func_ov062_0218a738(int limit) {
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

static void func_ov062_0218a7cc(void) {}

static void func_ov062_0218a7d0(void) {
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_0218a7ec);
}

static void func_ov062_0218a7ec(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    func_ov062_021825d8();
    func_ov062_02193240(21);
    func_ov062_02183e88(func_ov062_0218a81c);
}

static void func_ov062_0218a81c(void) {
    if (func_ov062_0218265c()) {
        return;
    }
    if (sEdit->result == 0) {
        func_ov062_02183e88(func_ov062_0218a8a8);
        return;
    }
    if (sEdit->result == 2) {
        func_ov062_021944f4(6, 3, TRUE, -1, 0);
        func_ov062_02183e88(func_ov062_0218ad40);
        return;
    }
    func_ov062_021944f4(71, 2, TRUE, -1, 0);
    func_ov062_02183e88(func_ov062_0218aa64);
}

static void func_ov062_0218a8a8(void) {
    int field;

    func_ov062_0217fe28();
    func_ov062_0219a420(sEdit->cursor);
    func_ov062_0219918c(0);
    func_ov062_0217fec0("char/ybObjMain.ncl.l", GX_LoadOBJPltt);
    func_ov062_02199584(1, GX_PLANEMASK_BG0);
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    func_ov062_02183ee8(&field, NULL);
    if (field >= 3) {
        field++;
    }
    func_ov062_02183e98(2, 1);
    func_ov062_02183ed4(0, field + 3);
    func_ov062_02183e88(func_ov062_0218b3ec);
    func_ov062_02199938(&sEdit);
}

static void func_ov062_0218a94c(void) {
    UtilTextBox box = {0, 41, 0, 0};
    u16 glyph[2];
    int i;

    box.width = sGlyphSize.x;
    box.height = sGlyphSize.y;
    func_ov062_02199408(sEdit->canvas, 0);
    glyph[1] = 0;
    for (i = 0; i < 12; i++) {
        glyph[0] = sEdit->text[i];
        box.x = sColumns[i];
        func_ov062_02199348(sEdit->canvas, box.x, box.y, box.width, box.height, 2,
                            NNS_G2D_HORIZONTALALIGN_CENTER | NNS_G2D_VERTICALALIGN_MIDDLE, glyph);
    }
    func_ov062_021994b4(sEdit->canvas);
}

static void func_ov062_0218aa10(void) {
    int octet = sEdit->octet;

    if (octet > 3) {
        octet = 3;
    }
    G2_SetOBJPosition(sEdit->cursor, sColumns[octet * 3 + 2], 40);
}

static void func_ov062_0218aa64(void) {
    sEdit->result = func_ov062_02194864();
    switch (sEdit->result) {
        case 0:
            func_ov062_02193240(7);
            break;
        case 1:
            func_ov062_02193240(14);
            break;
        default:
            return;
    }
    func_ov062_02194820();
    func_ov062_02183e88(func_ov062_0218aac0);
}

static void func_ov062_0218aac0(void) {
    void (*setters[])(const u8 *) = {func_ov062_0219283c, func_ov062_02192858, func_ov062_02192874, func_ov062_02192894,
                                     func_ov062_021928b4};
    int field;

    if (func_ov062_02194878()) {
        return;
    }
    if (!sEdit->result) {
        G2_SetOBJEffect(sEdit->cursor, GX_OAM_EFFECT_NONE, 0);
        func_ov062_02183e88(func_ov062_0218a36c);
        return;
    }
    func_ov062_02183ee8(&field, NULL);
    setters[field](sEdit->text);
    func_ov062_02183e88(func_ov062_0218a8a8);
}

static void func_ov062_0218ab74(void) {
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
    func_ov062_0218a94c();
}

static BOOL func_ov062_0218abec(void) {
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
    func_ov062_021930a0(sEdit->text, address);
    func_ov062_02183ee8(&field, NULL);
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

static void func_ov062_0218ad40(void) {
    if (func_ov062_02194864() != 0) {
        return;
    }
    func_ov062_02193240(6);
    func_ov062_02194820();
    func_ov062_02183e88(func_ov062_0218ad6c);
}

static void func_ov062_0218ad6c(void) {
    if (func_ov062_02194878()) {
        return;
    }
    G2_SetOBJEffect(sEdit->cursor, GX_OAM_EFFECT_NONE, 0);
    func_ov062_02183e88(func_ov062_0218a36c);
}
