#include "Menu/MenuGraphics.hpp"
#include "System/Touch.hpp"

#pragma thumb on

static u16 DrawPixel(void *tiles, u16 tileOffset, u8 x, u8 y, s32 color);
static u16 DrawLine(void *tiles, u16 tileOffset, u8 x1, u8 y1, u8 x2, u8 y2, s32 color, s32 size, u16 limit);

template <bool Down>
static inline void DrawBrush(void *tiles, u16 tileOffset, const u16 &x, const u16 &y, s32 color, s32 size, u16 &count) {
    switch (size) {
        case 2:
// Only the center of the large brush counts towards the limit.
            DrawPixel(tiles, tileOffset, x, y - 2, color);
            DrawPixel(tiles, tileOffset, x - 1, y - 1, color);
            DrawPixel(tiles, tileOffset, x, y - 1, color);
// Dragging repeats the pixel below the center in place of the upper right diagonal.
            if (Down) {
                DrawPixel(tiles, tileOffset, x + 1, y - 1, color);
            } else {
                DrawPixel(tiles, tileOffset, x, y + 1, color);
            }
            DrawPixel(tiles, tileOffset, x - 2, y, color);
            DrawPixel(tiles, tileOffset, x - 1, y, color);
            count += DrawPixel(tiles, tileOffset, x, y, color);
            DrawPixel(tiles, tileOffset, x + 1, y, color);
            DrawPixel(tiles, tileOffset, x + 2, y, color);
            DrawPixel(tiles, tileOffset, x - 1, y + 1, color);
            DrawPixel(tiles, tileOffset, x, y + 1, color);
            DrawPixel(tiles, tileOffset, x + 1, y + 1, color);
            DrawPixel(tiles, tileOffset, x, y + 2, color);
            break;
        case 1:
            count += DrawPixel(tiles, tileOffset, x, y - 1, color);
            count += DrawPixel(tiles, tileOffset, x - 1, y, color);
            count += DrawPixel(tiles, tileOffset, x, y, color);
            count += DrawPixel(tiles, tileOffset, x + 1, y, color);
            count += DrawPixel(tiles, tileOffset, x, y + 1, color);
            break;
        case 0:
            count += DrawPixel(tiles, tileOffset, x, y, color);
            break;
    }
}

u16 DrawTouchStroke(void *tiles, u16 tileOffset, s32 color, s32 size, u16 limit) {
    MenuTouch touch;
    GetTouch(&touch);
    u16 count = 0;
    if ((touch.flags & MenuTouch::Down) && !(touch.flags & MenuTouch::Held)) {
        DrawBrush<true>(tiles, tileOffset, touch.x, touch.y, color, size, count);
    } else if (touch.flags & MenuTouch::Held) {
        count += DrawLine(tiles, tileOffset, touch.previousX, touch.previousY, touch.x, touch.y, color, size, limit);
        if (touch.flags & MenuTouch::Released) {
            return 0xFFFF;
        }
        if (count >= limit) {
            return limit;
        }
    }
    return count;
}

static u16 DrawPixel(void *tiles, u16 tileOffset, u8 x, u8 y, s32 color) {
    u16 count = 0;
    u8 shift  = x % 2 ? 4 : 0;
    u8 mask   = shift == 4 ? 0xF0 : 0x0F;
    u16 tile  = tileOffset + (y / 8) * 32 + (x / 8);
    if (y > 191) {
        return 0;
    }
    s32 index  = tile * 32 + y % 8 * 4 + x % 8 / 2;
    u8 *pixels = (u8 *) tiles;
    if (color == 0) {
        if (shift == 0) {
            pixels[index] &= 0xF0 | (color << shift);
        } else {
            pixels[index] &= 0x0F | (color << shift);
        }
    } else if (!(pixels[index] & mask)) {
        pixels[index] |= color << shift;
        count++;
    }
    return count;
}

static u16 DrawLine(void *tiles, u16 tileOffset, u8 x1, u8 y1, u8 x2, u8 y2, s32 color, s32 size, u16 limit) {
    u16 count = 0;
    u16 dx    = x1 >= x2 ? x1 - x2 : x2 - x1;
    u16 dy    = y1 >= y2 ? y1 - y2 : y2 - y1;
    u16 start, end, base;
    u16 x, y;
    if (dx > dy) {

        if (x1 >= x2) {
            start = x2;
            end   = x1;
            base  = y2;
        } else {
            start = x1;
            end   = x2;
            base  = y1;
        }
        for (x = start; x <= end; x++) {
            y = base + (x - start) * (y2 - y1) / (x2 - x1);
            DrawBrush<false>(tiles, tileOffset, x, y, color, size, count);
        }
    } else {
        if (y1 >= y2) {
            start = y2;
            end   = y1;
            base  = x2;
        } else {
            start = y1;
            end   = y2;
            base  = x1;
        }
        for (y = start; y <= end; y++) {
            x = base + (y - start) * (x2 - x1) / (y2 - y1);
            DrawBrush<false>(tiles, tileOffset, x, y, color, size, count);
        }
    }
    return count;
}
