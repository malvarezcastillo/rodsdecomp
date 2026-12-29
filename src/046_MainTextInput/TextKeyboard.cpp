#include "046_MainTextInput/TextKeyboard.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Sound/SoundManager.hpp"
#include "Text/CFontManager.hpp"
#include <string.h>

#include "Menu/KeyboardLayout.hpp"

namespace TextInput {
    TextKeyboard::TextKeyboard(char *out, u8 capacity, const char *initial) :
        KeyboardState(out, capacity, true) {
        strcpy(mText, initial);
        Reset();
        Load();
    }

    TextKeyboard::~TextKeyboard() {
        Unload();
    }

    void TextKeyboard::Start(u8 capacity, const char *initial) {
        mCapacity = capacity;
        Start(initial);
    }

    void TextKeyboard::Start(const char *initial) {
        strcpy(mText, initial);
        Reset();
    }

    void TextKeyboard::Reset() {
        ResetCursor(MESSAGE);
    }

    void TextKeyboard::SetText(const char *text) {
        ResetCursor(REPLACE, text);
    }
} // namespace TextInput

typedef TextInput::TextKeyboard Keyboard;
#include "Menu/KeyboardInput.hpp"
