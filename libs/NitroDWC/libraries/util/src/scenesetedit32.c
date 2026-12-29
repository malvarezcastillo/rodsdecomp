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

static void func_ov062_021896dc(void);
static void func_ov062_02189798(void);
static void func_ov062_021897ec(void);
static void func_ov062_02189868(void);
static void func_ov062_02189888(void);
static void func_ov062_02189898(void);
static void func_ov062_02189a58(void);
static void func_ov062_02189a5c(void);
static void func_ov062_02189a78(void);
static void func_ov062_02189aa8(void);
static void func_ov062_02189b80(void);
static void func_ov062_02189c84(void);
static void func_ov062_02189d78(void);
static void func_ov062_02189de0(void);
static void func_ov062_02189e3c(void);
static BOOL func_ov062_02189eec(void);
static void func_ov062_0218a078(void);
static void func_ov062_0218a0a4(void);

void func_ov062_021895a8(void) {
    int field, fromScan;
    u8 comments[] = {62, 61};

    sEdit = func_ov062_02199914(sizeof(EditWork), 4);
    func_ov062_02183ee8(&field, &fromScan);
    if (field == 0) {
        func_ov062_021928d4(sEdit->text);
        sEdit->length = func_ov062_0219a6fc(sEdit->text, 32);
    }
    func_ov062_021896dc();
    func_ov062_02180380(field + 9);
    if (fromScan == 1) {
        func_ov062_0217fd54(53, -1, 0);
    } else {
        func_ov062_0217fd54(comments[field], -1, 0);
    }
    func_ov062_0217ff00(2);
    sEdit->canvas = func_ov062_02198f28(0, 0);
    sEdit->cursor = func_ov062_0219880c(0, 62);
    G2_SetOBJPriority(sEdit->cursor, 3);
    func_ov062_02189d78();
    func_ov062_02189c84();
    func_ov062_02183e88(func_ov062_02189798);
}

static void func_ov062_021896dc(void) {
    func_ov062_0217fec0("char/ybObjKb.ncl.l", GX_LoadOBJPltt);
    func_ov062_0217fec0("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    func_ov062_0217fec0("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    func_ov062_0217fec0("char/xb4Edit.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(2);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_02189798(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(1, GX_PLANEMASK_BG0);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_021897ec);
}

static void func_ov062_021897ec(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_021805f0();
    func_ov062_02193240(20);
    if (sEdit->length == 0) {
        func_ov062_0218099c(FALSE);
    }
    if (sEdit->length == 32) {
        func_ov062_021809b0(FALSE);
    }
    func_ov062_02183e88(func_ov062_02189868);
}

static void func_ov062_02189868(void) {
    if (func_ov062_02180988() == 0xff) {
        return;
    }
    func_ov062_02183e88(func_ov062_02189888);
}

static void func_ov062_02189888(void) {
    func_ov062_02189898();
    func_ov062_02189a58();
}

static void func_ov062_02189898(void) {
    int key = func_ov062_02180988();

    switch (key) {
        case 0:
            break;
        case 0x80:
            if (sEdit->length == 0) {
                break;
            }
            func_ov062_02193240(3);
            sEdit->length--;
            sEdit->text[sEdit->length] = 0;
            if (sEdit->length == 0) {
                func_ov062_0218099c(FALSE);
            }
            func_ov062_021809b0(TRUE);
            break;
        case 0x82:
            func_ov062_02193240(7);
            sEdit->result = 0;
            func_ov062_02183e88(func_ov062_02189a5c);
            return;
        case 0x83:
            if (func_ov062_02189eec()) {
                func_ov062_02193240(6);
                sEdit->result = 1;
            } else {
                sEdit->result = 2;
                func_ov062_02193240(9);
            }
            G2_SetOBJEffect(sEdit->cursor, GX_OAM_EFFECT_NODISPLAY, 0);
            func_ov062_02183e88(func_ov062_02189a5c);
            return;
        case 0xe01d:
        default:
            if (sEdit->length == 32) {
                break;
            }
            func_ov062_02193240(1);
            sEdit->text[sEdit->length] = key;
            sEdit->length++;
            func_ov062_0218099c(TRUE);
            if (sEdit->length == 32) {
                func_ov062_021809b0(FALSE);
            }
            break;
    }
    func_ov062_02189c84();
    func_ov062_02189d78();
}

static void func_ov062_02189a58(void) {}

static void func_ov062_02189a5c(void) {
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_02189a78);
}

static void func_ov062_02189a78(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    func_ov062_02180954();
    func_ov062_02193240(21);
    func_ov062_02183e88(func_ov062_02189aa8);
}

static void func_ov062_02189aa8(void) {
    int messages[] = {71, 72};
    int fromScan;

    if (func_ov062_021809c4()) {
        return;
    }
    if (sEdit->result == 0) {
        func_ov062_02183e88(func_ov062_02189b80);
        return;
    }
    if (sEdit->result == 2) {
        func_ov062_021944f4(6, 3, TRUE, -1, 0);
        func_ov062_02183e88(func_ov062_0218a078);
        return;
    }
    func_ov062_02183ee8(NULL, &fromScan);
    func_ov062_021944f4(messages[fromScan], 2, TRUE, -1, 0);
    func_ov062_02183e88(func_ov062_02189de0);
}

static void func_ov062_02189b80(void) {
    int field, fromScan;

    func_ov062_0217fe28();
    func_ov062_0219a420(sEdit->cursor);
    func_ov062_0219918c(0);
    func_ov062_0217fec0("char/ybObjMain.ncl.l", GX_LoadOBJPltt);
    func_ov062_02199584(1, GX_PLANEMASK_BG0);
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    func_ov062_02183ee8(&field, &fromScan);
    if (!fromScan) {
        func_ov062_02183e98(2, 1);
        func_ov062_02183ed4(0, field);
        func_ov062_02183e88(func_ov062_0218b3ec);
    } else if (!sEdit->result) {
        func_ov062_02183e98(0, 1);
        func_ov062_02183ed4(1, 0);
        func_ov062_02183e88(func_ov062_0218800c);
    } else {
        func_ov062_02183e98(0, 0);
        func_ov062_02183ed4(0, 1);
        func_ov062_02183e88(func_ov062_02190a88);
    }
    func_ov062_02199938(&sEdit);
}

static void func_ov062_02189c84(void) {
    UtilTextBox box = {0};
    u16 glyph[2];
    int column, i;

    box.y = sRows[0];
    box.width = sGlyphSize.x;
    box.height = sGlyphSize.y;
    func_ov062_02199408(sEdit->canvas, 0);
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
        func_ov062_02199348(sEdit->canvas, box.x, box.y, box.width, box.height, 2,
                            NNS_G2D_HORIZONTALALIGN_CENTER | NNS_G2D_VERTICALALIGN_MIDDLE, glyph);
    }
    func_ov062_021994b4(sEdit->canvas);
}

static void func_ov062_02189d78(void) {
    int column = sEdit->length & 15;
    int row = sEdit->length >> 4;

    if (sEdit->length >= 32) {
        row = 1;
        column = 15;
    }
    G2_SetOBJPosition(sEdit->cursor, sColumns[column], sRows[row]);
}

static void func_ov062_02189de0(void) {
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
    func_ov062_02183e88(func_ov062_02189e3c);
}

static void func_ov062_02189e3c(void) {
    void (*setters[])(const u8 *) = {func_ov062_02192674, func_ov062_021926a4};
    int field;

    if (func_ov062_02194878()) {
        return;
    }
    if (!sEdit->result) {
        G2_SetOBJEffect(sEdit->cursor, GX_OAM_EFFECT_NONE, 0);
        func_ov062_02183e88(func_ov062_021897ec);
        return;
    }
    func_ov062_02183ee8(&field, NULL);
    setters[field](sEdit->text);
    func_ov062_02183e88(func_ov062_02189b80);
}

static BOOL func_ov062_02189eec(void) {
    int field, fromScan;
    int length, i;

    func_ov062_02183ee8(&field, &fromScan);
    if (fromScan == 1) {
        func_ov062_0217fd54(53, -1, 0);
    }
    func_ov062_02183ee8(&field, &fromScan);
    if (field == 0) {
        return sEdit->text[0] != 0;
    }
    if (fromScan == 1 && !sEdit->text[0]) {
        return FALSE;
    }
    length = func_ov062_0219a6fc(sEdit->text, 32);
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

static void func_ov062_0218a078(void) {
    if (func_ov062_02194864() != 0) {
        return;
    }
    func_ov062_02193240(6);
    func_ov062_02194820();
    func_ov062_02183e88(func_ov062_0218a0a4);
}

static void func_ov062_0218a0a4(void) {
    if (func_ov062_02194878()) {
        return;
    }
    G2_SetOBJEffect(sEdit->cursor, GX_OAM_EFFECT_NONE, 0);
    func_ov062_02183e88(func_ov062_021897ec);
}
