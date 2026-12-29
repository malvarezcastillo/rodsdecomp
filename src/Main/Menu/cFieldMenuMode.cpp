#include "Menu/cFieldMenuMode.hpp"
#include "Menu/MenuManager.hpp"
#include "Script/CAdvManager.hpp"
#include "System/GameData.hpp"
#include "Text/CFontManager.hpp"

#include <string.h>

#pragma thumb on

// Message codes 0xFFF5 down to 0xFFEF select these palette offsets.
static const s32 sTextColors[] = {0, 1, 2, 3, 6, 9, 12};

cFieldMenuMode::cFieldMenuMode() {
    mRedraw      = false;
    mPrinting    = false;
    mCharsShown  = 0;
    mCharDelay   = 0;
    mCharTimer   = 0;
    mUnk_19      = 0;
    mPage        = 0;
    mUnk_1C      = 0;
    mHasNextPage = false;
    mUnk_1F      = 0;
}

cFieldMenuMode::~cFieldMenuMode() {}

void cFieldMenuMode::Init() {}
void cFieldMenuMode::AllocateScreens() {}
void cFieldMenuMode::LoadGraphics() {}

void cFieldMenuMode::vfunc_14() {
    this->LoadGraphics();
}

void cFieldMenuMode::FreeGraphics() {}
void cFieldMenuMode::Release() {}
void cFieldMenuMode::VBlank(s32 arg) {}

s32 cFieldMenuMode::vfunc_24() {
    return 0;
}

s32 cFieldMenuMode::vfunc_28() {
    return 0;
}

s32 cFieldMenuMode::Update(fx32 step) {
    return 0xFF;
}

s32 cFieldMenuMode::Draw() {
    return 0;
}

void cFieldMenuMode::vfunc_34() {}
void cFieldMenuMode::vfunc_38() {}
void cFieldMenuMode::vfunc_3C() {}
void cFieldMenuMode::vfunc_40() {}

void cFieldMenuMode::Open() {
    mState = 6;
}

void cFieldMenuMode::Close() {
    mState = 7;
}

u16 cFieldMenuMode::DrawString(void *tiles, u16 stride, s32 color, const char *text, u16 x, u16 y, s32 font, u8 spacing) {
    u16 left = x;
    while (true) {
        char c = *text++;
        if (c == 0) {
            break;
        }
        if (c == '\n') {
            x = left;
            y += 12;
            continue;
        }
        u8 width = CFontManager::GetInstance()->mFonts[font].DrawChar(tiles, stride, c, x, y, color);
        if (!spacing) {
            x += width;
        } else {
            x += spacing;
        }
    }
    return x;
}

void cFieldMenuMode::ResetText() {
    this->SetCharDelay(0);
    mPrinting   = false;
    mCharsShown = 0;
}

void cFieldMenuMode::DrawShortMessage(void *tiles, u16 stride, s32 color, cMessage *message, bool partial, u16 x, u16 y,
                                      s32 font, u8 spacing) {
    Font *face        = &CFontManager::GetInstance()->mFonts[font];
    u16 previousWidth = 0;
    u16 lineWidth     = 0;
    u16 offset;
    u8 count = partial ? mCharsShown : 30;
    message->SetPosition(0);
    for (s32 i = 0; i < count; ++i) {
        u16 c = message->GetChar(true);
        if (!c) {
            mCharsShown = 30;
            return;
        }
        u16 width = face->GetWidth(c);
        offset    = 0;
        if (spacing == 0) {
            lineWidth += width;
        } else {
            if (width < spacing) {
                offset = (spacing - width) / 2;
                x += offset;
            }
            lineWidth += spacing;
        }
        if (lineWidth > 24) {
            x += 64 - previousWidth;
            if (spacing == 0) {
                lineWidth = width;
            } else {
                lineWidth = spacing;
            }
        }
        width = face->DrawChar(tiles, stride, c, x, y, color);
        if (spacing == 0) {
            x += width;
        } else {
            x += spacing - offset;
        }
        previousWidth = lineWidth;
    }
}

void cFieldMenuMode::DrawShortMessage(void *tiles, u16 stride, s32 color, cMessage *message, u16 x, u16 y, s32 font,
                                      u8 spacing) {
    this->DrawShortMessage(tiles, stride, color, message, false, x, y, font, spacing);
}

u16 cFieldMenuMode::DrawMessage(void *tiles, u16 stride, s32 color, cMessage *message, bool partial, u16 x, u16 y, s32 font,
                                u8 spacing) {
    return this->DrawMessage(tiles, stride, color, message, partial, x, y, 256, 192, font, spacing);
}

u16 cFieldMenuMode::DrawMessage(void *tiles, u16 stride, s32 color, cMessage *message, bool partial, u16 x, u16 y, u16 right,
                                u16 bottom, s32 font, u8 spacing) {
    Font *face = &CFontManager::GetInstance()->mFonts[font];
    u16 left   = x;
    message->SetPosition(0);
    // Both paths in the retail renderer test the newline code twice.
    if (partial) {
        u8 length = 0;
        u16 name[32];
        memset(name, 0, sizeof(name));
        while (true) {
            u16 c = message->GetChar(true);
            if (c == 0 || c == '\n') {
                x = left;
                y += 17;
                break;
            }
            name[length] = c;
            u8 width     = face->DrawChar(tiles, stride, c, x, y, 0);
            if (spacing == 0) {
                x += width;
            } else {
                x += spacing;
            }
            ++length;
        }
        CAdvManager::GetInstance()->mMessage->SelectSpeaker(name);
        for (s32 i = length; i < mCharsShown + length; ++i) {
            u16 c = message->GetChar(true);
            if (c == 0 || c == 0xFFFC) {
                this->FinishText();
                break;
            }
            if (c == '\n' || c == 0xA || x >= right) {
                x = left;
                y += 12 + message->mLineSpacing;
                if (c == '\n') {
                    continue;
                }
            }
            if (c >= 0xFFEF && c <= 0xFFF5) {
                color = sTextColors[0xFFF5 - c];
                continue;
            }
            u8 width = face->DrawChar(tiles, stride, c, x, y, color);
            if (spacing == 0) {
                x += width;
            } else {
                x += spacing;
            }
        }
    } else {
        for (s32 i = 0; i < message->mLength; ++i) {
            u16 c = message->GetChar(true);
            if (c == 0 || c == 0xFFFC) {
                break;
            }
            if (c == '\n' || c == 0xA || x >= right) {
                x = left;
                y += 12 + message->mLineSpacing;
                if (y >= bottom) {
                    break;
                }
                if (c == '\n' || c == 0xA) {
                    continue;
                }
            }
            if (c >= 0xFFEF && c <= 0xFFF5) {
                color = sTextColors[0xFFF5 - c];
                continue;
            }
            u8 width = face->DrawChar(tiles, stride, c, x, y, color);
            if (spacing == 0) {
                x += width;
            } else {
                x += spacing;
            }
        }
    }
    return x;
}

void cFieldMenuMode::SetCharDelay(u8 delay) {
    mCharDelay = delay;
    mCharTimer = mCharDelay;
}

u8 cFieldMenuMode::GetCharDelay() {
    return mCharDelay;
}

u8 cFieldMenuMode::GetCharTimer() {
    return mCharTimer;
}

bool cFieldMenuMode::AdvanceText(cMessage *message, bool enabled) {
    if (enabled) {
        if (mCharTimer == 0 && mCharDelay != 0) {
            mCharTimer = mCharDelay;
            if (data_020ddb30->mTextSpeed == 0) {
                ++mCharsShown;
            } else if (data_020ddb30->mTextSpeed == 1) {
                if (mCharsShown < message->mLength) {
                    mCharsShown += 3;
                    if (mCharsShown > message->mLength) {
                        mCharsShown = message->mLength;
                    }
                } else {
                    ++mCharsShown;
                }
            } else {
                if (mCharsShown != message->mLength) {
                    mCharsShown = message->mLength;
                } else {
                    ++mCharsShown;
                }
            }
            if (mCharsShown > message->mLength) {
                mCharsShown = message->mLength + 1;
                mCharDelay  = 0;
                mCharTimer  = 0;
                mPrinting   = false;
                MenuManager::GetInstance()->SetButtonState(37, 1, 0);
                if (mPage + 1 < message->mPageCount) {
                    mHasNextPage = true;
                } else {
                    mHasNextPage = false;
                }
            }
            return true;
        }
        if (mCharDelay != 0) {
            --mCharTimer;
        }
    }
    return false;
}

void cFieldMenuMode::FinishText() {
    mCharsShown = 90;
    mCharTimer  = 0;
    mCharDelay  = 1;
    mRedraw     = true;
}

void cFieldMenuMode::StartText(u8 delay) {
    this->ResetText();
    this->SetCharDelay(delay);
    // The original writes the printing flag twice.
    mPrinting = true;
    mPrinting = true;
}

void cFieldMenuMode::ShowNextPage() {}
void cFieldMenuMode::SetPrinting(bool printing) {}

bool cFieldMenuMode::CancelButton(MenuTouch *touch, u8 index) {
    return false;
}

u8 cFieldMenuMode::HandleTouch(MenuTouch *touch, u8 result) {
    return result;
}

bool cFieldMenuMode::HitButton(MenuTouch *touch, u8 index) {
    return false;
}

void cFieldMenuMode::ResetButtons() {}

s32 cFieldMenuMode::DrawStroke(s32 id, s32 arg, s16 *values, u16 count) {
    return 0;
}

void cFieldMenuMode::ClearAllText() {}
