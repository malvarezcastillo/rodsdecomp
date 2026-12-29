#pragma once

#include "Menu/KeyboardState.hpp"

namespace TextInput {
    class TextKeyboard : public KeyboardState {
    public:
        s32 ConfirmLabel() const {
            return mChat ? 16 : 15;
        }

        TextKeyboard(char *out, u8 capacity, const char *initial);
        ~TextKeyboard();
        void Start(u8 capacity, const char *initial);
        void Start(const char *initial);
        void Reset();
        void SetText(const char *text);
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
} // namespace TextInput
