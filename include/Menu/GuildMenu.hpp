#pragma once

#include "Guild/cGuildManager.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Sound/SoundManager.hpp"
#include "System/cFile.hpp"

struct GuildButton {
    /* 00 */ u8 x;
    /* 01 */ u8 y;
    /* 02 */ u8 width;
    /* 03 */ u8 height;
    /* 04 */
};

struct GuildCell {
    /* 00 */ u8 sequence;
    /* 01 */ u8 x;
    /* 02 */ u8 y;
    /* 03 */
};

inline bool HitGuildButton(const MenuTouch &touch, const GuildButton &button) {
    if (button.x <= touch.x && touch.x <= button.x + button.width && button.y <= touch.y &&
        touch.y <= button.y + button.height) {
        return true;
    }
    return false;
}
