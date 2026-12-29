#include "003_NameEntryTask/NameKeyboard.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Sound/SoundManager.hpp"
#include "Text/CFontManager.hpp"
#include <string.h>

#pragma thumb on

#include "Menu/KeyboardLayout.hpp"

NameKeyboard::NameKeyboard(char *out, u8 capacity, const char *initial) :
    KeyboardState(out, capacity, false) {
    strcpy(mText, initial);
    Reset();
    Load();
}

NameKeyboard::~NameKeyboard() {
    Unload();
}

void NameKeyboard::Reset() {
    ResetCursor(NAME);
}

typedef NameKeyboard Keyboard;
#include "Menu/KeyboardInput.hpp"
