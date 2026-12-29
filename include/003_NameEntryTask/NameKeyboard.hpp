#pragma once

#include "Menu/KeyboardState.hpp"

class NameKeyboard : public KeyboardState {
public:
    s32 ConfirmLabel() const {
        return 15;
    }

    NameKeyboard(char *out, u8 capacity, const char *initial);
    ~NameKeyboard();
    void Reset();
    void Load();
    void Update(fx32 step);
    void HandleTouch();
    bool HasText();
    void Insert(u16 index);
    void MoveLeft();
    void MoveRight();
    void Backspace();
    void Delete();
    void ToggleSmall();
    void ToggleVoicing();
    void ToggleSemiVoicing();
    void DrawText(void *tiles);
    void DrawObjects();
    void Accept();
    void Unload();
};
