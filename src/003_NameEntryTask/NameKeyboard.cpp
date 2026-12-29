#include "003_NameEntryTask/NameKeyboard.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Sound/SoundManager.hpp"
#include "Text/CFontManager.hpp"
#include <string.h>

#pragma thumb on

static void DrawLabel(s32 id, void *tiles, cMessage *message, u16 x, u16 y, s32 color, u8 spacing) {
    Font *font = &CFontManager::GetInstance()->mFonts[0];
    message->SetMessage(id);
    message->SetPosition(0);
    for (u8 i = 0; i < message->mLength; ++i) {
        u16 c = message->GetChar(true);
        if (!c || c == 0xFFFC) {
            break;
        }
        u8 width = font->DrawChar(tiles, 32, c, x, y, color);
        if (!spacing) {
            x += width;
        } else {
            x += spacing;
        }
    }
}

static void DrawKeys(const char *text, void *tiles, cMessage *message, u16 x, u16 y) {
    Font *font = &CFontManager::GetInstance()->mFonts[0];
    message->Format(text);
    message->SetPosition(0);
    for (u8 i = 0; i < message->mLength;) {
        u16 c = message->GetChar(true);
        if (!c || c == 0xFFFC) {
            break;
        }
        font->DrawChar(tiles, 32, c, x, y, 0);
        ++i;
        x += i % 10 ? 16 : -144;
        y += i % 10 ? 0 : 16;
    }
}

static void DrawInput(const char *text, void *tiles, cMessage *message, u16 x, u16 y, bool fixed) {
    Font *font = &CFontManager::GetInstance()->mFonts[0];
    u8 spacing = 16;
    if (data_020ddb30->mLanguage == 1) {
        spacing = 8;
    }
    message->Format(text);
    message->SetPosition(0);
    for (u8 i = 0; i < message->mLength; ++i) {
        u16 c = message->GetChar(true);
        if (!c || c == 0xFFFC) {
            break;
        }
        u8 width = font->DrawChar(tiles, 32, c, x, y, 1);
        if (fixed) {
            x += spacing;
        } else {
            x += width;
        }
    }
}

static bool ReplaceKana(char *text, const char *from, const char *to) {
    u8 count = strlen(from) / 3;
    for (u8 i = 0; i < count; ++i) {
        u32 offset = i * 3;
        if (text[0] == from[offset] && text[1] == from[offset + 1] && text[2] == from[offset + 2]) {
            text[0] = to[offset];
            text[1] = to[offset + 1];
            text[2] = to[offset + 2];
            return true;
        }
    }
    return false;
}

// UTF-8. Each key in these tables occupies three bytes.
static char sHiragana[] =
    "\xE3\x81\x82\xE3\x81\x8B\xE3\x81\x95\xE3\x81\x9F\xE3\x81\xAA\xE3\x81\xAF\xE3\x81\xBE\xE3\x82\x84\xE3\x82\x89\xE3\x82\x8F"
    "\xE3\x81\x84\xE3\x81\x8D\xE3\x81\x97\xE3\x81\xA1\xE3\x81\xAB\xE3\x81\xB2\xE3\x81\xBF\xE3\x82\x86\xE3\x82\x8A\xE3\x82\x92"
    "\xE3\x81\x86\xE3\x81\x8F\xE3\x81\x99\xE3\x81\xA4\xE3\x81\xAC\xE3\x81\xB5\xE3\x82\x80\xE3\x82\x88\xE3\x82\x8B\xE3\x82\x93"
    "\xE3\x81\x88\xE3\x81\x91\xE3\x81\x9B\xE3\x81\xA6\xE3\x81\xAD\xE3\x81\xB8\xE3\x82\x81\xE3\x83\xBC\xE3\x82\x8C\xE3\x80\x81"
    "\xE3\x81\x8A\xE3\x81\x93\xE3\x81\x9D\xE3\x81\xA8\xE3\x81\xAE\xE3\x81\xBB\xE3\x82\x82\xE3\x80\x80\xE3\x82\x8D\xE3\x80\x82";
static char sUnvoicedKatakana[] = "\xE3\x82\xAB\xE3\x82\xAD\xE3\x82\xAF\xE3\x82\xB1\xE3\x82\xB3\xE3\x82\xB5\xE3\x82\xB7\xE3"
                                  "\x82\xB9\xE3\x82\xBB\xE3\x82\xBD\xE3\x82\xBF\xE3\x83\x81\xE3\x83\x84\xE3\x83\x86\xE3\x83"
                                  "\x88\xE3\x83\x8F\xE3\x83\x92\xE3\x83\x95\xE3\x83\x98\xE3\x83\x9B\xE3\x82\xA6";
static char sPlainHiraganaH[]   = "\xE3\x81\xAF\xE3\x81\xB2\xE3\x81\xB5\xE3\x81\xB8\xE3\x81\xBB";
static char sLargeHiragana[] =
    "\xE3\x81\x82\xE3\x81\x84\xE3\x81\x86\xE3\x81\x88\xE3\x81\x8A\xE3\x81\xA4\xE3\x82\x84\xE3\x82\x86\xE3\x82\x88\xE3\x82\x8F";
static char sKatakana[] =
    "\xE3\x82\xA2\xE3\x82\xAB\xE3\x82\xB5\xE3\x82\xBF\xE3\x83\x8A\xE3\x83\x8F\xE3\x83\x9E\xE3\x83\xA4\xE3\x83\xA9\xE3\x83\xAF"
    "\xE3\x82\xA4\xE3\x82\xAD\xE3\x82\xB7\xE3\x83\x81\xE3\x83\x8B\xE3\x83\x92\xE3\x83\x9F\xE3\x83\xA6\xE3\x83\xAA\xE3\x83\xB2"
    "\xE3\x82\xA6\xE3\x82\xAF\xE3\x82\xB9\xE3\x83\x84\xE3\x83\x8C\xE3\x83\x95\xE3\x83\xA0\xE3\x83\xA8\xE3\x83\xAB\xE3\x83\xB3"
    "\xE3\x82\xA8\xE3\x82\xB1\xE3\x82\xBB\xE3\x83\x86\xE3\x83\x8D\xE3\x83\x98\xE3\x83\xA1\xE3\x83\xBC\xE3\x83\xAC\xE3\x80\x81"
    "\xE3\x82\xAA\xE3\x82\xB3\xE3\x82\xBD\xE3\x83\x88\xE3\x83\x8E\xE3\x83\x9B\xE3\x83\xA2\xE3\x80\x80\xE3\x83\xAD\xE3\x80\x82";
static char sVoicedHiragana[] = "\xE3\x81\x8C\xE3\x81\x8E\xE3\x81\x90\xE3\x81\x92\xE3\x81\x94\xE3\x81\x96\xE3\x81\x98\xE3\x81"
                                "\x9A\xE3\x81\x9C\xE3\x81\x9E\xE3\x81\xA0\xE3\x81\xA2\xE3\x81\xA5\xE3\x81\xA7\xE3\x81\xA9\xE3"
                                "\x81\xB0\xE3\x81\xB3\xE3\x81\xB6\xE3\x81\xB9\xE3\x81\xBC\xE3\x83\xB4";
static char sSemiVoicedHiragana[] = "\xE3\x81\xB1\xE3\x81\xB4\xE3\x81\xB7\xE3\x81\xBA\xE3\x81\xBD";
static char sSmallKatakana[] =
    "\xE3\x82\xA1\xE3\x82\xA3\xE3\x82\xA5\xE3\x82\xA7\xE3\x82\xA9\xE3\x83\x83\xE3\x83\xA3\xE3\x83\xA5\xE3\x83\xA7\xE3\x83\xAE";
static char sSymbols[] =
    "\xE2\x80\x9D\xEF\xBC\x83\xEF\xBC\x84\xEF\xBC\x85\xEF\xBC\x86\xE2\x80\x99\xEF\xBC\x88\xEF\xBC\x89\xEF\xBC\x9D\xEF\xBC\x8D"
    "\xEF\xBC\xA0\xE3\x80\x8C\xE3\x80\x8D\xEF\xBD\x9B\xEF\xBD\x9D\xEF\xBC\x9B\xEF\xBC\x9A\xEF\xBC\x8B\xEF\xBC\x8A\xE3\x80\x80"
    "\xEF\xBC\x9C\xEF\xBC\x9E\xE3\x83\xBB\xEF\xBC\x8F\xEF\xBF\xA5\xEF\xBC\x81\xEF\xBC\x9F\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80"
    "\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80"
    "\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80";
static char sUppercase[] =
    "\xEF\xBC\x91\xEF\xBC\x92\xEF\xBC\x93\xEF\xBC\x94\xEF\xBC\x95\xEF\xBC\x96\xEF\xBC\x97\xEF\xBC\x98\xEF\xBC\x99\xEF\xBC\x90"
    "\xEF\xBC\xA1\xEF\xBC\xA2\xEF\xBC\xA3\xEF\xBC\xA4\xEF\xBC\xA5\xEF\xBC\xA6\xEF\xBC\xA7\xEF\xBC\xA8\xEF\xBC\xA9\xEF\xBC\xAA"
    "\xEF\xBC\xAB\xEF\xBC\xAC\xEF\xBC\xAD\xEF\xBC\xAE\xEF\xBC\xAF\xEF\xBC\xB0\xEF\xBC\xB1\xEF\xBC\xB2\xEF\xBC\xB3\xEF\xBC\xB4"
    "\xEF\xBC\xB5\xEF\xBC\xB6\xEF\xBC\xB7\xEF\xBC\xB8\xEF\xBC\xB9\xEF\xBC\xBA\xEF\xBC\x8C\xEF\xBC\x8E\xE3\x80\x80\xE3\x80\x80"
    "\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80";
static char sLowercase[] =
    "\xEF\xBC\x91\xEF\xBC\x92\xEF\xBC\x93\xEF\xBC\x94\xEF\xBC\x95\xEF\xBC\x96\xEF\xBC\x97\xEF\xBC\x98\xEF\xBC\x99\xEF\xBC\x90"
    "\xEF\xBD\x81\xEF\xBD\x82\xEF\xBD\x83\xEF\xBD\x84\xEF\xBD\x85\xEF\xBD\x86\xEF\xBD\x87\xEF\xBD\x88\xEF\xBD\x89\xEF\xBD\x8A"
    "\xEF\xBD\x8B\xEF\xBD\x8C\xEF\xBD\x8D\xEF\xBD\x8E\xEF\xBD\x8F\xEF\xBD\x90\xEF\xBD\x91\xEF\xBD\x92\xEF\xBD\x93\xEF\xBD\x94"
    "\xEF\xBD\x95\xEF\xBD\x96\xEF\xBD\x97\xEF\xBD\x98\xEF\xBD\x99\xEF\xBD\x9A\xEF\xBC\x8C\xEF\xBC\x8E\xE3\x80\x80\xE3\x80\x80"
    "\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80\xE3\x80\x80";
static char sUnvoicedHiragana[]   = "\xE3\x81\x8B\xE3\x81\x8D\xE3\x81\x8F\xE3\x81\x91\xE3\x81\x93\xE3\x81\x95\xE3\x81\x97\xE3"
                                    "\x81\x99\xE3\x81\x9B\xE3\x81\x9D\xE3\x81\x9F\xE3\x81\xA1\xE3\x81\xA4\xE3\x81\xA6\xE3\x81"
                                    "\xA8\xE3\x81\xAF\xE3\x81\xB2\xE3\x81\xB5\xE3\x81\xB8\xE3\x81\xBB\xE3\x81\x86";
static char sSemiVoicedKatakana[] = "\xE3\x83\x91\xE3\x83\x94\xE3\x83\x97\xE3\x83\x9A\xE3\x83\x9D";
static char sLargeKatakana[] =
    "\xE3\x82\xA2\xE3\x82\xA4\xE3\x82\xA6\xE3\x82\xA8\xE3\x82\xAA\xE3\x83\x84\xE3\x83\xA4\xE3\x83\xA6\xE3\x83\xA8\xE3\x83\xAF";
static char sVoicedKatakana[] = "\xE3\x82\xAC\xE3\x82\xAE\xE3\x82\xB0\xE3\x82\xB2\xE3\x82\xB4\xE3\x82\xB6\xE3\x82\xB8\xE3\x82"
                                "\xBA\xE3\x82\xBC\xE3\x82\xBE\xE3\x83\x80\xE3\x83\x82\xE3\x83\x85\xE3\x83\x87\xE3\x83\x89\xE3"
                                "\x83\x90\xE3\x83\x93\xE3\x83\x96\xE3\x83\x99\xE3\x83\x9C\xE3\x83\xB4";
static char sPlainKatakanaH[] = "\xE3\x83\x8F\xE3\x83\x92\xE3\x83\x95\xE3\x83\x98\xE3\x83\x9B";
static char sSmallHiragana[] =
    "\xE3\x81\x81\xE3\x81\x83\xE3\x81\x85\xE3\x81\x87\xE3\x81\x89\xE3\x81\xA3\xE3\x82\x83\xE3\x82\x85\xE3\x82\x87\xE3\x82\x8E";
static const char *sWideKeys[] = {
    sHiragana,           sVoicedHiragana, sSemiVoicedHiragana,
    sSmallHiragana,      sKatakana,       sVoicedKatakana,
    sSemiVoicedKatakana, sSmallKatakana,  sSymbols,
    sUppercase,          sLowercase,      sUnvoicedHiragana,
    sPlainHiraganaH,     sLargeHiragana,  sUnvoicedKatakana,
    sPlainKatakanaH,     sLargeKatakana,  NULL,
};

static char sAsciiUppercase[]   = "1234567890ABCDEFGHIJKLMNOPQRSTUVWXYZ,.            ";
static char sAsciiSymbols[]     = "\"#$%&'()=-@  {};:+* <> /|!?                       ";
static char sAsciiLowercase[]   = "1234567890abcdefghijklmnopqrstuvwxyz,.            ";
static const char *sAsciiKeys[] = {
    sAsciiSymbols,
    sAsciiUppercase,
    sAsciiLowercase,
    NULL,
};

NameKeyboard::NameKeyboard(char *out, u8 capacity, const char *initial) :
    mMessage(60),
    mBuffer(0),
    mOutput(out),
    mCapacity(capacity) {
    strcpy(mText, initial);
    Reset();
    Load();
}

NameKeyboard::~NameKeyboard() {
    Unload();
}

void NameKeyboard::Reset() {
    if (data_020ddb30->mLanguage == 1) {
        mLength  = strlen(mText);
        mCursor  = mLength < mCapacity ? mLength + 1 : mCapacity;
        mPage    = 2;
        mTimer   = 0;
        mCursorX = 16 + (mCursor - 1) * 8;
        mTouch.Read();
        mDone = false;
    } else {
        mLength  = strlen(mText) / 3;
        mCursor  = mLength < mCapacity ? mLength + 1 : mCapacity;
        mPage    = 0;
        mTimer   = 0;
        mCursorX = 16 + (mCursor - 1) * 16;
        mTouch.Read();
        mDone = false;
    }
}

void NameKeyboard::Load() {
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

void NameKeyboard::Update(fx32 step) {
    mTouch.Read();
    HandleTouch();
    mTimer += step >> FX32_SHIFT;
}

void NameKeyboard::HandleTouch() {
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

bool NameKeyboard::HasText() {
    // The test uses the full-width space from the symbols page in all languages.
    for (u8 i = 0; i < mLength; ++i) {
        if (sWideKeys[8][84] != mText[i * 3] || sWideKeys[8][85] != mText[i * 3 + 1] || sWideKeys[8][86] != mText[i * 3 + 2]) {
            return true;
        }
    }
    return false;
}

void NameKeyboard::Insert(u16 index) {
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

void NameKeyboard::MoveLeft() {
    mCursor -= mCursor - 1 > 0 ? 1 : 0;
    mTimer = 0;
}

void NameKeyboard::MoveRight() {
    mCursor += mCursor + 1 <= mLength + 1 ? 1 : 0;
    mCursor = mCursor > mCapacity ? mCapacity : mCursor;
    mTimer  = 0;
}

// Both erase loops test the byte before the destination. For index zero that byte is mCapacity.
void NameKeyboard::Backspace() {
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

void NameKeyboard::Delete() {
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

void NameKeyboard::ToggleSmall() {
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

void NameKeyboard::ToggleVoicing() {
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

void NameKeyboard::ToggleSemiVoicing() {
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

void NameKeyboard::DrawText(void *tiles) {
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
        DrawLabel(15, tiles, &mMessage, 110 + x, 164 + y, 0, spacing);
    } else {
        DrawLabel(15, tiles, &mMessage, 110 + x, 163 + y, 0, spacing);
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

void NameKeyboard::DrawObjects() {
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

void NameKeyboard::Accept() {
    strcpy(mOutput, mText);
    mDone = true;
}

void NameKeyboard::Unload() {
    mBuffer.Free();
}
