#include "Script/CAdvMessage.hpp"
#include "Character/cUnit.hpp"
#include "System/GameData.hpp"

#include <string.h>

#pragma thumb on

struct MessageWindow {
    /* 00 */ u8 mUnk_00[0x1F];
    /* 1F */ u8 mUnk_1F;
    /* 20 ... */
};

struct MessageSystem {
    /* 0000 */ u8 mUnk_00[0x103C];
    /* 103C */ MessageWindow *mWindow;
    /* 1040 */
};

extern "C" {
MessageSystem *func_02060778();
void *func_02076984();
void func_02076a94(void *obj);
s32 DecodeUtf8(u16 *out, const char *src);
void func_ov008_02155518(MessageWindow *window, const char *file);
void func_ov008_0215554c(MessageWindow *window);
void func_ov008_0215555c(MessageWindow *window, u16 id);
void func_ov008_0215581c(MessageWindow *window, s32 arg);
void func_ov008_02155820(MessageWindow *window, s32 arg);
}

CAdvMessage::CAdvMessage() {
    ClearTalkInfo();
    mUnk_4D0 = 0;
}

CAdvMessage::~CAdvMessage() {}

s32 CAdvMessage::Init() {
    return 0;
}

void CAdvMessage::Update() {}

void CAdvMessage::LoadMesData(const char *file) {
    GameData *game        = data_020ddb30;
    MessageWindow *window = func_02060778()->mWindow;
    const char *path      = game->GetLocalizedPath(file, 0);
    func_ov008_02155518(window, path);
}

void CAdvMessage::UnloadMesData() {
    func_ov008_0215554c(func_02060778()->mWindow);
}

void CAdvMessage::SetMes(s32 id, s32 arg) {
    func_ov008_0215581c(func_02060778()->mWindow, arg);
    func_ov008_0215555c(func_02060778()->mWindow, id);
}

void CAdvMessage::ClearMes() {
    func_02076a94(func_02076984());
    func_ov008_02155820(func_02060778()->mWindow, 0);
}

u8 CAdvMessage::func_02086468() {
    return func_02060778()->mWindow->mUnk_1F;
}

void CAdvMessage::RegisterTalkInfo(const char *name, s32 id, fx32 arg, s32 arg2) {
    u16 buffer[32];
    memset(buffer, 0, sizeof(buffer));
    u16 *dst = buffer;
    if (strcmp(name, "<HERO>") == 0) {
        name = data_020ddb30->mUnits[0].mName;
    } else if (strcmp(name, "<HEROINE>") == 0) {
        name = data_020ddb30->mUnits[1].mName;
    }
    for (;;) {
        u16 ch;
        name += DecodeUtf8(&ch, name);
        if (!ch) {
            break;
        }
        if (ch != '\r') {
            *dst++ = ch;
        }
    }

    for (s32 i = 0; i < 16; ++i) {
        if (memcmp(mSpeakers[i].mName, buffer, sizeof(buffer)) == 0) {
            if (id != -1) {
                mSpeakers[i].mId     = id;
                mSpeakers[i].mUnk_04 = arg;
                mSpeakers[i].mUnk_08 = arg2;
            } else {
                mSpeakers[i].mId     = -1;
                mSpeakers[i].mUnk_04 = 100 << 12;
                mSpeakers[i].mUnk_08 = 0;
                memset(mSpeakers[i].mName, 0, sizeof(buffer));
            }
            return;
        }
    }
    if (id != -1) {
        for (s32 i = 0; i < 16; ++i) {
            if (mSpeakers[i].mId == -1) {
                mSpeakers[i].mId     = id;
                mSpeakers[i].mUnk_04 = arg;
                mSpeakers[i].mUnk_08 = arg2;
                memcpy(mSpeakers[i].mName, buffer, sizeof(buffer));
                return;
            }
        }
    }
}

void CAdvMessage::ClearTalkInfo() {
    mUnk_4C8   = 100 << 12;
    mUnk_4CC   = 0;
    mSpeakerId = -1;
    for (s32 i = 0; i < 16; ++i) {
        mSpeakers[i].mId     = -1;
        mSpeakers[i].mUnk_04 = 100 << 12;
        mSpeakers[i].mUnk_08 = 0;
        memset(mSpeakers[i].mName, 0, sizeof(mSpeakers[i].mName));
    }
}

void CAdvMessage::SelectSpeaker(const u16 *name) {
    mSpeakerId = -1;
    u16 buffer[32];
    memset(buffer, 0, sizeof(buffer));
    u16 *dst = buffer;
    for (;;) {
        u16 ch = *name;
        if (!ch) {
            break;
        }
        *dst = ch;
        ++name;
        ++dst;
    }
    if (buffer[0]) {
        for (s32 i = 0; i < 16; ++i) {
            if (memcmp(mSpeakers[i].mName, buffer, sizeof(buffer)) == 0) {
                mSpeakerId = mSpeakers[i].mId;
                mUnk_4C8   = mSpeakers[i].mUnk_04;
                mUnk_4CC   = mSpeakers[i].mUnk_08;
                return;
            }
        }
    }
}
