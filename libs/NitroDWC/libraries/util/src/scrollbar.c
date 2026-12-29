#include <util_private.h>

enum { SCROLL_IDLE, SCROLL_THUMB, SCROLL_UP, SCROLL_DOWN, SCROLL_TRACK };

typedef struct ScrollbarWork {
    UtilCell *thumb;
    u8 unk_04[8];
    UtilTask *task;
    UtilPoint origin;
    UtilPoint touch;
    u8 startOffset;
    u8 height;
    u8 offset;
    u8 type;
    u8 state;
    u8 event;
    u8 disabled;
} ScrollbarWork; // size: 0x20

static const u8 sThumbHeights[] = {85, 54, 30};
static const u8 sThumbCells[] = {16, 15, 14};
static ScrollbarWork *sScroll;

static void func_ov062_02191bfc(UtilTask *task, void *arg);
static void func_ov062_02191d80(void);
static void func_ov062_02191e50(int offset);
static void func_ov062_02191ec8(int direction);
static void func_ov062_02191ef4(void);
static int func_ov062_02191f5c(void);
static int func_ov062_02191fe8(int direction);
static void func_ov062_02192034(int part, UtilRect *rect);
static void func_ov062_0219210c(int offset);

void func_ov062_02191a84(int type, int height, u16 x, u16 y, int offset) {
    sScroll = func_ov062_02199914(sizeof(ScrollbarWork), 4);
    sScroll->type = type;
    sScroll->height = height;
    sScroll->offset = offset;
    func_ov062_021994d8(x, y, &sScroll->origin);
    sScroll->thumb = func_ov062_02198838(0, sThumbCells[type], TRUE);
    func_ov062_021985a0(sScroll->thumb, -1, x, y + offset);
    func_ov062_02198690(sScroll->thumb, -1, 1);
    sScroll->task = func_ov062_0219abe0(0, func_ov062_02191bfc, NULL, 128);
}

void func_ov062_02191b5c(void) {
    func_ov062_0219aca8(0, sScroll->task);
    func_ov062_021983e8(sScroll->thumb);
    func_ov062_02199938(&sScroll);
}

int func_ov062_02191b98(void) {
    return sScroll->offset;
}

int func_ov062_02191bac(void) {
    return sScroll->event;
}

void func_ov062_02191bc0(int offset) {
    func_ov062_0219210c(offset);
}

void func_ov062_02191bcc(void) {
    sScroll->disabled = FALSE;
}

void func_ov062_02191be4(void) {
    sScroll->disabled = TRUE;
}

static void func_ov062_02191bfc(UtilTask *task, void *arg) {
    sScroll->event = 0;
    switch (sScroll->state) {
        case SCROLL_IDLE:
            if (sScroll->disabled) {
                return;
            }
            switch (func_ov062_02191f5c()) {
                case SCROLL_THUMB:
                    if (sScroll->type == 0) {
                        return;
                    }
                    func_ov062_02193240(22);
                    func_ov062_02193264(0);
                    sScroll->event = 1;
                    func_ov062_0219a064(&sScroll->touch);
                    sScroll->startOffset = sScroll->offset;
                    sScroll->state = SCROLL_THUMB;
                    break;
                case SCROLL_UP:
                    func_ov062_02191ec8(SCROLL_UP);
                    break;
                case SCROLL_DOWN:
                    func_ov062_02191ec8(SCROLL_DOWN);
                    break;
                case SCROLL_TRACK:
                    func_ov062_02191ef4();
                    break;
            }
            break;
        case SCROLL_THUMB:
            func_ov062_02191d80();
            break;
        case SCROLL_UP:
            if (func_ov062_02191fe8(SCROLL_UP) != SCROLL_UP) {
                sScroll->event = 5;
                sScroll->state = SCROLL_IDLE;
            } else if (func_ov062_02191f5c() == SCROLL_UP) {
                func_ov062_02191ec8(SCROLL_UP);
            }
            break;
        case SCROLL_DOWN:
            if (func_ov062_02191fe8(SCROLL_DOWN) != SCROLL_DOWN) {
                sScroll->event = 7;
                sScroll->state = SCROLL_IDLE;
            } else if (func_ov062_02191f5c() == SCROLL_DOWN) {
                func_ov062_02191ec8(SCROLL_DOWN);
            }
            break;
    }
}

static void func_ov062_02191d80(void) {
    UtilPoint point;
    int offset;

    if (func_ov062_02199ddc(&gUtilScreenRect)) {
        func_ov062_0219a064(&point);
        if (point.x >= sScroll->origin.x - 30) {
            offset = sScroll->startOffset + (point.y - sScroll->touch.y);
            if (offset < 0) {
                offset = 0;
            } else if (offset >= sScroll->height - sThumbHeights[sScroll->type]) {
                offset = sScroll->height - sThumbHeights[sScroll->type];
            }
            func_ov062_02191e50(offset);
            func_ov062_0219210c(offset);
            sScroll->event = 2;
            return;
        }
    }
    func_ov062_021932a8();
    sScroll->state = SCROLL_IDLE;
    sScroll->event = 3;
}

// Adjust the sound of the thumb as its speed changes.
static void func_ov062_02191e50(int offset) {
    int speed = sScroll->offset - offset;
    int volume, pitch;

    if (speed < 0) {
        speed = -speed;
    }
    if (speed < 2) {
        volume = 0;
    } else if (speed >= 6) {
        volume = 127;
    } else {
        volume = FX_DivS32(127, 6 - speed);
    }
    func_ov062_02193264(volume);

    if (speed < 2) {
        pitch = -256;
    } else if (speed >= 6) {
        pitch = 256;
    } else {
        pitch = FX_DivS32(512, 6 - speed) - 256;
    }
    func_ov062_02193284(0xffff, pitch);
}

static void func_ov062_02191ec8(int direction) {
    sScroll->state = direction;
    sScroll->event = (direction == SCROLL_UP) ? 4 : 6;
}

static void func_ov062_02191ef4(void) {
    UtilPoint point;
    int offset;

    func_ov062_0219a064(&point);
    offset = point.y - sScroll->origin.y - ((unsigned)sThumbHeights[sScroll->type] >> 1);
    if (offset < 0) {
        offset = 0;
    } else if (offset >= sScroll->height - sThumbHeights[sScroll->type]) {
        offset = sScroll->height - sThumbHeights[sScroll->type];
    }
    func_ov062_0219210c(offset);
    sScroll->event = 3;
}

static int func_ov062_02191f5c(void) {
    UtilRect rect;
    int i;

    func_ov062_02192034(SCROLL_THUMB, &rect);
    if (func_ov062_02199eec(&rect)) {
        return SCROLL_THUMB;
    }
    for (i = SCROLL_UP; i <= SCROLL_DOWN; i++) {
        func_ov062_02192034(i, &rect);
        if (func_ov062_02199eec(&rect)) {
            return i;
        }
    }
    func_ov062_02192034(SCROLL_TRACK, &rect);
    if (func_ov062_02199e64(&rect)) {
        return SCROLL_TRACK;
    }
    return SCROLL_IDLE;
}

static int func_ov062_02191fe8(int direction) {
    UtilRect rect;
    int i;

    for (i = SCROLL_UP; i <= SCROLL_DOWN; i++) {
        func_ov062_02192034(i, &rect);
        if (func_ov062_02199ddc(&rect)) {
            return i;
        }
    }
    return SCROLL_IDLE;
}

static void func_ov062_02192034(int part, UtilRect *rect) {
    rect->left = sScroll->origin.x;
    rect->right = rect->left + 12;
    switch (part) {
        case SCROLL_THUMB:
            rect->top = sScroll->origin.y + sScroll->offset;
            rect->bottom = rect->top + sThumbHeights[sScroll->type];
            break;
        case SCROLL_UP:
            rect->top = sScroll->origin.y - 13;
            rect->bottom = sScroll->origin.y;
            break;
        case SCROLL_DOWN:
            rect->top = sScroll->origin.y + sScroll->height;
            rect->bottom = rect->top + 13;
            break;
        case SCROLL_TRACK:
            rect->top = sScroll->origin.y;
            rect->bottom = rect->top + sScroll->height;
            break;
    }
}

static void func_ov062_0219210c(int offset) {
    func_ov062_021985a0(sScroll->thumb, -1, sScroll->origin.x, offset + sScroll->origin.y);
    sScroll->offset = offset;
}
