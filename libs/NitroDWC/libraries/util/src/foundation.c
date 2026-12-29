#include <util_private.h>

const UtilRect gUtilScreenRect = {0, 0, 256, 192};

void UtilFoundation_SetPoint(u16 x, u16 y, UtilPoint *point) {
    point->x = x;
    point->y = y;
}

void UtilFoundation_SetRect(int left, int top, int right, int bottom, UtilRect *rect) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

void UtilFoundation_SetRectFromSize(const UtilPoint *position, const UtilPoint *size, UtilRect *rect) {
    rect->left = position->x;
    rect->top = position->y;
    rect->right = position->x + size->x;
    rect->bottom = position->y + size->y;
}
