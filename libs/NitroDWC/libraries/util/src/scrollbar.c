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

static void UtilScrollbar_Update(UtilTask *task, void *arg);
static void UtilScrollbar_UpdateDrag(void);
static void UtilScrollbar_UpdateDragSound(int offset);
static void UtilScrollbar_PressArrow(int direction);
static void UtilScrollbar_JumpToTouch(void);
static int UtilScrollbar_GetPressedPart(void);
static int UtilScrollbar_GetHeldArrow(int direction);
static void UtilScrollbar_GetPartRect(int part, UtilRect *rect);
static void UtilScrollbar_MoveThumb(int offset);

void UtilScrollbar_Create(int type, int height, u16 x, u16 y, int offset) {
    sScroll = UtilHeap_AllocClear(sizeof(ScrollbarWork), 4);
    sScroll->type = type;
    sScroll->height = height;
    sScroll->offset = offset;
    UtilFoundation_SetPoint(x, y, &sScroll->origin);
    sScroll->thumb = UtilCellInfo_CreateCell(0, sThumbCells[type], TRUE);
    UtilCell_SetPosition(sScroll->thumb, -1, x, y + offset);
    UtilCell_SetPriority(sScroll->thumb, -1, 1);
    sScroll->task = UtilTask_Add(0, UtilScrollbar_Update, NULL, 128);
}

void UtilScrollbar_Delete(void) {
    UtilTask_Remove(0, sScroll->task);
    UtilCell_Delete(sScroll->thumb);
    UtilHeap_FreeAndClear(&sScroll);
}

int UtilScrollbar_GetOffset(void) {
    return sScroll->offset;
}

int UtilScrollbar_GetEvent(void) {
    return sScroll->event;
}

void UtilScrollbar_SetOffset(int offset) {
    UtilScrollbar_MoveThumb(offset);
}

void UtilScrollbar_Enable(void) {
    sScroll->disabled = FALSE;
}

void UtilScrollbar_Disable(void) {
    sScroll->disabled = TRUE;
}

static void UtilScrollbar_Update(UtilTask *task, void *arg) {
    sScroll->event = 0;
    switch (sScroll->state) {
        case SCROLL_IDLE:
            if (sScroll->disabled) {
                return;
            }
            switch (UtilScrollbar_GetPressedPart()) {
                case SCROLL_THUMB:
                    if (sScroll->type == 0) {
                        return;
                    }
                    UtilSound_Play(22);
                    UtilSound_SetVolume(0);
                    sScroll->event = 1;
                    UtilInput_GetTouch(&sScroll->touch);
                    sScroll->startOffset = sScroll->offset;
                    sScroll->state = SCROLL_THUMB;
                    break;
                case SCROLL_UP:
                    UtilScrollbar_PressArrow(SCROLL_UP);
                    break;
                case SCROLL_DOWN:
                    UtilScrollbar_PressArrow(SCROLL_DOWN);
                    break;
                case SCROLL_TRACK:
                    UtilScrollbar_JumpToTouch();
                    break;
            }
            break;
        case SCROLL_THUMB:
            UtilScrollbar_UpdateDrag();
            break;
        case SCROLL_UP:
            if (UtilScrollbar_GetHeldArrow(SCROLL_UP) != SCROLL_UP) {
                sScroll->event = 5;
                sScroll->state = SCROLL_IDLE;
            } else if (UtilScrollbar_GetPressedPart() == SCROLL_UP) {
                UtilScrollbar_PressArrow(SCROLL_UP);
            }
            break;
        case SCROLL_DOWN:
            if (UtilScrollbar_GetHeldArrow(SCROLL_DOWN) != SCROLL_DOWN) {
                sScroll->event = 7;
                sScroll->state = SCROLL_IDLE;
            } else if (UtilScrollbar_GetPressedPart() == SCROLL_DOWN) {
                UtilScrollbar_PressArrow(SCROLL_DOWN);
            }
            break;
    }
}

static void UtilScrollbar_UpdateDrag(void) {
    UtilPoint point;
    int offset;

    if (UtilInput_IsTouchHeld(&gUtilScreenRect)) {
        UtilInput_GetTouch(&point);
        if (point.x >= sScroll->origin.x - 30) {
            offset = sScroll->startOffset + (point.y - sScroll->touch.y);
            if (offset < 0) {
                offset = 0;
            } else if (offset >= sScroll->height - sThumbHeights[sScroll->type]) {
                offset = sScroll->height - sThumbHeights[sScroll->type];
            }
            UtilScrollbar_UpdateDragSound(offset);
            UtilScrollbar_MoveThumb(offset);
            sScroll->event = 2;
            return;
        }
    }
    UtilSound_Stop();
    sScroll->state = SCROLL_IDLE;
    sScroll->event = 3;
}

// Adjust the sound of the thumb as its speed changes.
static void UtilScrollbar_UpdateDragSound(int offset) {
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
    UtilSound_SetVolume(volume);

    if (speed < 2) {
        pitch = -256;
    } else if (speed >= 6) {
        pitch = 256;
    } else {
        pitch = FX_DivS32(512, 6 - speed) - 256;
    }
    UtilSound_SetTrackPitch(0xffff, pitch);
}

static void UtilScrollbar_PressArrow(int direction) {
    sScroll->state = direction;
    sScroll->event = (direction == SCROLL_UP) ? 4 : 6;
}

static void UtilScrollbar_JumpToTouch(void) {
    UtilPoint point;
    int offset;

    UtilInput_GetTouch(&point);
    offset = point.y - sScroll->origin.y - ((unsigned)sThumbHeights[sScroll->type] >> 1);
    if (offset < 0) {
        offset = 0;
    } else if (offset >= sScroll->height - sThumbHeights[sScroll->type]) {
        offset = sScroll->height - sThumbHeights[sScroll->type];
    }
    UtilScrollbar_MoveThumb(offset);
    sScroll->event = 3;
}

static int UtilScrollbar_GetPressedPart(void) {
    UtilRect rect;
    int i;

    UtilScrollbar_GetPartRect(SCROLL_THUMB, &rect);
    if (UtilInput_IsTouchRepeated(&rect)) {
        return SCROLL_THUMB;
    }
    for (i = SCROLL_UP; i <= SCROLL_DOWN; i++) {
        UtilScrollbar_GetPartRect(i, &rect);
        if (UtilInput_IsTouchRepeated(&rect)) {
            return i;
        }
    }
    UtilScrollbar_GetPartRect(SCROLL_TRACK, &rect);
    if (UtilInput_IsTouchPressed(&rect)) {
        return SCROLL_TRACK;
    }
    return SCROLL_IDLE;
}

static int UtilScrollbar_GetHeldArrow(int direction) {
    UtilRect rect;
    int i;

    for (i = SCROLL_UP; i <= SCROLL_DOWN; i++) {
        UtilScrollbar_GetPartRect(i, &rect);
        if (UtilInput_IsTouchHeld(&rect)) {
            return i;
        }
    }
    return SCROLL_IDLE;
}

static void UtilScrollbar_GetPartRect(int part, UtilRect *rect) {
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

static void UtilScrollbar_MoveThumb(int offset) {
    UtilCell_SetPosition(sScroll->thumb, -1, sScroll->origin.x, offset + sScroll->origin.y);
    sScroll->offset = offset;
}
