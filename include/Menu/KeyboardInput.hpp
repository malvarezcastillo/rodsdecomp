#pragma once

// Name entry (Thumb) and multiplayer text input (ARM) each build a copy of the keyboard.
void Keyboard::Load() {
    {
        MenuCharacters chars;
        chars.Load(data_020ddb30->Get2DPath("/nameEntry/obj/sis15b0_name_obj.NCGR"));
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mChars, &chars);
    }
    {
        MenuPalette palette;
        palette.Load(data_020ddb30->Get2DPath("/nameEntry/obj/sis15b0_name_obj.NCLR"));
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mPalette, &palette);
    }
    mCells.Load(data_020ddb30->Get2DPath("/nameEntry/obj/sis15b0_name_obj.NCER"));
    mAnimations.Load(data_020ddb30->Get2DPath("/nameEntry/obj/sis15b0_name_obj.NANR"));
    mAnimation.Init(mCells.mData, mAnimations.mData, NULL);
    mAnimation.SetSequence(0, true);
    if (!mBuffer.mData) {
        mBuffer.func_02040528(data_020ddb30->GetLocalizedPath("msg_nameEntry.msg", 0));
        mMessage.SetData(mBuffer.mData);
        mMessage.SetMessage(0);
        mMessage.mLineSpacing = 4;
    }
}

void Keyboard::Update(fx32 step) {
    mTouch.Read();
    HandleTouch();
    mTimer += step >> FX32_SHIFT;
}

void Keyboard::HandleTouch() {
    if (data_020ddb30->mLanguage == 1) {
        mTouch.Check(28, 84, 32, 16, 3);
        mTouch.Check(28, 60, 32, 16, 2);
        mTouch.Check(72, 56, 16, 16, 4);
        mTouch.Check(88, 56, 16, 16, 5);
        mTouch.Check(104, 56, 32, 16, 6);
        mTouch.Check(136, 56, 32, 16, 7);
        if (mTouch.Pressed(168, 56, 32, 16) && mPage <= 3) {
            mTouch.Select(168, 56, 32, 16, 9);
        }
        mTouch.Check(104, 160, 48, 16, 8);
    } else {
        mTouch.Check(28, 60, 32, 16, 0);
        mTouch.Check(28, 84, 32, 16, 1);
        mTouch.Check(28, 132, 32, 16, 3);
        mTouch.Check(28, 108, 32, 16, 2);
        mTouch.Check(72, 56, 16, 16, 4);
        mTouch.Check(88, 56, 16, 16, 5);
        mTouch.Check(104, 56, 32, 16, 6);
        mTouch.Check(136, 56, 32, 16, 7);
        if (mTouch.Pressed(168, 56, 32, 16) && mPage <= 3) {
            mTouch.Select(168, 56, 32, 16, 9);
        }
        if (mTouch.Pressed(200, 56, 16, 16) && mPage <= 1) {
            mTouch.Select(200, 56, 16, 16, 11);
        }
        if (mTouch.Pressed(216, 56, 16, 16) && mPage <= 1) {
            mTouch.Select(216, 56, 16, 16, 12);
        }
        mTouch.Check(104, 160, 48, 16, 8);
    }
    if (mTouch.Pressed(72, 72, 159, 79)) {
        u8 index = (mTouch.mTouch.x - 72) / 16 + (mTouch.mTouch.y - 72) / 16 * 10;
        mTouch.Select(72 + (index % 10) * 16, 72 + (index / 10) * 16, 16, 16, index | 0x100);
    }

    if (mTouch.mTouch.flags & MenuTouch::Released) {
        u16 h = mTouch.mHeight;
        u16 w = mTouch.mWidth;
        u16 y = mTouch.mY;
        u16 x = mTouch.mX;
        if (mTouch.InButton(x, y, w, h, mTouch.mTouch.flags & MenuTouch::Released)) {
            if (mTouch.mButton == 0) {
                mPage = 0;
                data_020ddbd8->PlaySound(0);
            }
            if (mTouch.mButton == 1) {
                mPage = 1;
                data_020ddbd8->PlaySound(0);
            }
            if (mTouch.mButton == 3) {
                mPage = 4;
                data_020ddbd8->PlaySound(0);
            }
            if (mTouch.mButton == 2) {
                mPage = 2;
                data_020ddbd8->PlaySound(0);
            }
            if (mTouch.mButton == 4) {
                MoveLeft();
                data_020ddbd8->PlaySound(0);
            }
            if (mTouch.mButton == 5) {
                MoveRight();
                data_020ddbd8->PlaySound(0);
            }
            if (mTouch.mButton == 6) {
                Backspace();
                data_020ddbd8->PlaySound(1);
            }
            if (mTouch.mButton == 7) {
                Delete();
                data_020ddbd8->PlaySound(1);
            }
            if (mTouch.mButton == 9) {
                if (mPage == 2) {
                    mPage = 3;
                } else if (mPage == 3) {
                    mPage = 2;
                } else {
                    ToggleSmall();
                }
                data_020ddbd8->PlaySound(0);
            }
            if (mTouch.mButton == 11) {
                ToggleVoicing();
                data_020ddbd8->PlaySound(0);
            }
            if (mTouch.mButton == 12) {
                ToggleSemiVoicing();
                data_020ddbd8->PlaySound(0);
            }
            if (mTouch.mButton == 8) {
                if (HasText()) {
                    data_020ddbd8->PlaySound(0);
                    Accept();
                } else {
                    data_020ddbd8->PlaySound(2);
                }
            }
            if (mTouch.mButton & 0x100) {
                data_020ddbd8->PlaySound(0);
                Insert(mTouch.mButton & ~0x100);
            }
        }
    }
}

bool Keyboard::HasText() {
    // The test uses the full-width space from the symbols page in all languages.
    for (u8 i = 0; i < mLength; ++i) {
        if (sWideKeys[8][84] != mText[i * 3] || sWideKeys[8][85] != mText[i * 3 + 1] || sWideKeys[8][86] != mText[i * 3 + 2]) {
            return true;
        }
    }
    return false;
}

void Keyboard::Insert(u16 index) {
    u32 table;
    switch (mPage) {
        case 0:
            table = 0;
            break;
        case 1:
            table = 4;
            break;
        case 2:
            table = 9;
            break;
        case 3:
            table = 10;
            break;
        case 4:
            table = 8;
            break;
        default:
            table = 0;
            break;
    }
    if (data_020ddb30->mLanguage == 1) {
        if (mLength < mCapacity && mCursor != mLength + 1) {
            for (s16 i = mLength - 1; i >= mCursor - 1; --i) {
                mText[i + 1] = mText[i];
            }
            ++mLength;
            mText[mLength] = 0;
        }
        if (mCursor == mLength + 1) {
            mText[mCursor - 1] = sAsciiKeys[table - 8][index];
            mText[mLength + 1] = 0;
            mLength += mLength < mCapacity ? 1 : 0;
        } else {
            mText[mCursor - 1] = sAsciiKeys[table - 8][index];
        }
        MoveRight();
    } else {
        if (mLength < mCapacity && mCursor != mLength + 1) {
            for (s16 i = mLength * 3 - 1; i >= (mCursor - 1) * 3; --i) {
                mText[i + 3] = mText[i];
            }
            ++mLength;
            mText[mLength * 3] = 0;
        }
        if (mCursor == mLength + 1) {
            u16 i           = 0;
            const char *key = sWideKeys[table] + index * 3;
            do {
                mText[i + (mCursor - 1) * 3] = key[i];
            } while (++i < 3);
            mText[mLength * 3 + i] = 0;
            mLength += mLength < mCapacity ? 1 : 0;
        } else {
            u16 i           = 0;
            const char *key = sWideKeys[table] + index * 3;
            do {
                mText[i + (mCursor - 1) * 3] = key[i];
            } while (++i < 3);
        }
        MoveRight();
    }
}

void Keyboard::MoveLeft() {
    mCursor -= mCursor - 1 > 0 ? 1 : 0;
    mTimer = 0;
}

void Keyboard::MoveRight() {
    mCursor += mCursor + 1 <= mLength + 1 ? 1 : 0;
    mCursor = mCursor > mCapacity ? mCapacity : mCursor;
    mTimer  = 0;
}

// Both erase loops test the byte before the destination. For index zero that byte is mCapacity.
void Keyboard::Backspace() {
    if (!mLength || mCursor == 1) {
        return;
    }
    if (mCursor == mLength + 1) {
        if (data_020ddb30->mLanguage == 1) {
            mText[mLength - 1] = 0;
            MoveLeft();
        } else {
            mText[(mLength - 1) * 3] = 0;
            MoveLeft();
        }
    } else {
        if (data_020ddb30->mLanguage == 1) {
            for (u16 i = mCursor - 2; mText[i - 1]; ++i) {
                mText[i] = mText[i + 1];
            }
            MoveLeft();
        } else {
            for (u16 i = (mCursor - 2) * 3; mText[i - 1]; ++i) {
                mText[i] = mText[i + 3];
            }
            MoveLeft();
        }
    }
    --mLength;
}

void Keyboard::Delete() {
    if (!mLength || mCursor == mLength + 1) {
        return;
    }
    if (data_020ddb30->mLanguage == 1) {
        for (u16 i = mCursor - 1; mText[i - 1]; ++i) {
            mText[i] = mText[i + 1];
        }
    } else {
        for (u16 i = (mCursor - 1) * 3; mText[i - 1]; ++i) {
            mText[i] = mText[i + 3];
        }
    }
    --mLength;
}

void Keyboard::ToggleSmall() {
    if (!mLength) {
        return;
    }
    if (mPage != 1 && mPage != 0) {
        return;
    }
    u8 index;
    if (mCursor == mLength + 1) {
        index = mLength - 1;
    } else {
        index = mCursor - 1;
    }
    if (ReplaceKana(mText + index * 3, sWideKeys[13], sWideKeys[3])) {
        return;
    }
    if (ReplaceKana(mText + index * 3, sWideKeys[3], sWideKeys[13])) {
        return;
    }
    if (ReplaceKana(mText + index * 3, sWideKeys[16], sWideKeys[7])) {
        return;
    }
    if (ReplaceKana(mText + index * 3, sWideKeys[7], sWideKeys[16])) {
        return;
    }
}

void Keyboard::ToggleVoicing() {
    if (!mLength) {
        return;
    }
    if (mPage != 1 && mPage != 0) {
        return;
    }
    u8 index;
    if (mCursor == mLength + 1) {
        index = mLength - 1;
    } else {
        index = mCursor - 1;
    }
    if (ReplaceKana(mText + index * 3, sWideKeys[14], sWideKeys[5])) {
        return;
    }
    if (ReplaceKana(mText + index * 3, sWideKeys[5], sWideKeys[14])) {
        return;
    }
    if (ReplaceKana(mText + index * 3, sWideKeys[11], sWideKeys[1])) {
        return;
    }
    if (ReplaceKana(mText + index * 3, sWideKeys[1], sWideKeys[11])) {
        return;
    }
}

void Keyboard::ToggleSemiVoicing() {
    if (!mLength) {
        return;
    }
    if (mPage != 1 && mPage != 0) {
        return;
    }
    u8 index;
    if (mCursor == mLength + 1) {
        index = mLength - 1;
    } else {
        index = mCursor - 1;
    }
    if (ReplaceKana(mText + index * 3, sWideKeys[12], sWideKeys[2])) {
        return;
    }
    if (ReplaceKana(mText + index * 3, sWideKeys[2], sWideKeys[12])) {
        return;
    }
    if (ReplaceKana(mText + index * 3, sWideKeys[15], sWideKeys[6])) {
        return;
    }
    if (ReplaceKana(mText + index * 3, sWideKeys[6], sWideKeys[15])) {
        return;
    }
}

void Keyboard::DrawText(void *tiles) {
    if (data_020ddb30->mLanguage != 1) {
        DrawLabel(11, tiles, &mMessage, 33, 62, 0, 0);
        DrawLabel(12, tiles, &mMessage, 33, 86, 0, 0);
    }
    if (data_020ddb30->mLanguage == 1) {
        DrawLabel(13, tiles, &mMessage, 33, 62, 0, 0);
        DrawLabel(14, tiles, &mMessage, 33, 86, 0, 0);
    } else {
        DrawLabel(13, tiles, &mMessage, 33, 110, 0, 0);
        DrawLabel(14, tiles, &mMessage, 33, 134, 0, 0);
    }
    int x = 0, y = 0;
    if (data_020ddb30->mLanguage == 1) {
        x = -6;
        y = -1;
    }
    DrawLabel(19, tiles, &mMessage, 115 + x, 60 + y, 0, 0);
    DrawLabel(20, tiles, &mMessage, 144, 60 + y, 0, 0);
    int spacing = 24;
    x           = 0;
    y           = 0;
    if (data_020ddb30->mLanguage == 1) {
        spacing = 0;
        x       = 12;
        y       = 1;
    }
    if (mTouch.Held() && mTouch.mButton == 8) {
        DrawLabel(ConfirmLabel(), tiles, &mMessage, 110 + x, 164 + y, 0, spacing);
    } else {
        DrawLabel(ConfirmLabel(), tiles, &mMessage, 110 + x, 163 + y, 0, spacing);
    }
    y = 0;
    switch (mPage) {
        case 0:
        case 1:
            DrawLabel(23, tiles, &mMessage, 173, 59, 0, 0);
            DrawLabel(21, tiles, &mMessage, 210, 60, 0, 0);
            DrawLabel(22, tiles, &mMessage, 226, 60, 0, 0);
            break;
        case 2:
        case 3:
            x = 0;
            if (data_020ddb30->mLanguage == 1) {
                x = 6;
                y = -1;
            }
            DrawLabel(24, tiles, &mMessage, 170 + x, 60 + y, 0, 0);
            break;
    }
    switch (mPage) {
        case 0:
            DrawKeys(sWideKeys[0], tiles, &mMessage, 75, 75);
            break;
        case 1:
            DrawKeys(sWideKeys[4], tiles, &mMessage, 75, 75);
            break;
        case 4:
            if (data_020ddb30->mLanguage == 1) {
                DrawKeys(sAsciiKeys[0], tiles, &mMessage, 79, 75);
            } else {
                DrawKeys(sWideKeys[8], tiles, &mMessage, 75, 75);
            }
            break;
        case 2:
            if (data_020ddb30->mLanguage == 1) {
                DrawKeys(sAsciiKeys[1], tiles, &mMessage, 79, 75);
            } else {
                DrawKeys(sWideKeys[9], tiles, &mMessage, 75, 75);
            }
            break;
        case 3:
            if (data_020ddb30->mLanguage == 1) {
                DrawKeys(sAsciiKeys[2], tiles, &mMessage, 79, 75);
            } else {
                DrawKeys(sWideKeys[10], tiles, &mMessage, 75, 75);
            }
            break;
    }
    x = 0;
    if (data_020ddb30->mLanguage == 1) {
        x = -1;
    }
    DrawInput(mText, tiles, &mMessage, 19 + x, 35, true);
}

void Keyboard::DrawObjects() {
    u16 sequence;
    u16 touchY, touchX;
    u16 height = mTouch.mHeight;
    u16 width  = mTouch.mWidth;
    touchY     = mTouch.mY;
    touchX     = mTouch.mX;
    u32 held   = mTouch.mTouch.flags & MenuTouch::Down;
    if (mTouch.InButton(touchX, touchY, width, height, held)) {
        if (mTouch.mButton == 4) {
            sequence = 9;
        } else if (mTouch.mButton == 5) {
            sequence = 10;
        } else if (mTouch.mButton == 8) {
            sequence = 1;
        } else if (width == 16) {
            sequence = 5;
        } else if (width == 32) {
            sequence = 4;
        }
        int top = touchY;
        if (mTouch.InButton(touchX, touchY, width, height, held) && mTouch.mButton == 8) {
            ++top;
        }
        DrawMainCell(&mCells, &mAnimations, touchX, (u16) top, mChars, mPalette, 2, sequence, 0);
    }
    if (!mTouch.Held() || mTouch.mButton != 8) {
        DrawMainCell(&mCells, &mAnimations, 104, 160, mChars, mPalette, 2, 0, 0);
    }

    u16 x, y;
    if (data_020ddb30->mLanguage == 1) {
        u8 button = (mPage == 2 || mPage == 3) ? 3 : 2;
        DrawMainCell(&mCells, &mAnimations, 28, 60, mChars, mPalette, 2, button, 0);
        button = mPage == 4 ? 3 : 2;
        x      = 28;
        y      = 84;
        DrawMainCell(&mCells, &mAnimations, x, y, mChars, mPalette, 2, button, 0);
    } else {
        u8 button = mPage == 0 ? 3 : 2;
        DrawMainCell(&mCells, &mAnimations, 28, 60, mChars, mPalette, 2, button, 0);
        button = mPage == 1 ? 3 : 2;
        x      = 28;
        y      = 84;
        DrawMainCell(&mCells, &mAnimations, x, y, mChars, mPalette, 2, button, 0);
    }
    if (data_020ddb30->mLanguage != 1) {
        u8 button = (mPage == 2 || mPage == 3) ? 3 : 2;
        DrawMainCell(&mCells, &mAnimations, 28, 108, mChars, mPalette, 2, button, 0);
        button = mPage == 4 ? 3 : 2;
        x      = 28;
        y      = 132;
        DrawMainCell(&mCells, &mAnimations, x, y, mChars, mPalette, 2, button, 0);
    }
    if (data_020ddb30->mLanguage == 1) {
        switch (mPage) {
            case 2:
            case 3:
                x = 28;
                y = 60;
                break;
            case 4:
                x = 28;
                y = 84;
                break;
        }
        DrawMainCell(&mCells, &mAnimations, x, y, mChars, mPalette, 2, 6, 0);
    } else {
        switch (mPage) {
            case 0:
                x = 28;
                y = 60;
                break;
            case 1:
                x = 28;
                y = 84;
                break;
            case 2:
            case 3:
                x = 28;
                y = 108;
                break;
            case 4:
                x = 28;
                y = 132;
                break;
        }
        DrawMainCell(&mCells, &mAnimations, x, y, mChars, mPalette, 2, 6, 0);
    }

    int advance = 16;
    if (data_020ddb30->mLanguage == 1) {
        advance = 8;
    }
    u16 target = 16 + (mCursor - 1) * advance;
    s32 delta  = (s16) ((target - mCursorX) / 6);
    if (mCursorX < target) {
        delta += 1;
    } else if (mCursorX > target) {
        delta -= 1;
    } else {
        delta = 0;
    }
    mCursorX += delta;
    x = mCursorX;
    if (mTimer % 60 < 30) {
        DrawMainCell(&mCells, &mAnimations, x, 32, mChars, mPalette, 2, 11, 0);
    }
    if (data_020ddb30->mLanguage == 1) {
        if (mCapacity > 22) {
            sequence = 15;
        } else if (mCapacity > 14) {
            sequence = 16;
        } else {
            sequence = 14;
        }
    } else {
        if (mCapacity > 11) {
            sequence = 15;
        } else if (mCapacity > 8) {
            sequence = 16;
        } else {
            sequence = 14;
        }
    }
    DrawMainCell(&mCells, &mAnimations, 16, 32, mChars, mPalette, 2, sequence, 0);
}

void Keyboard::Accept() {
    strcpy(mOutput, mText);
    mDone = true;
}

void Keyboard::Unload() {
    mBuffer.Free();
}
