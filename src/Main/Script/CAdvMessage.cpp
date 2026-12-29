#include "Script/CAdvMessage.hpp"
#include "008_MainEffect/cMainEffect.hpp"
#include "Character/cUnit.hpp"
#include "Map/FieldCursor.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "System/GameData.hpp"

#include <string.h>

#pragma thumb on

extern "C" {
s32 DecodeUtf8(u16 *out, const char *src);
}

CAdvMessage::CAdvMessage() {
    ClearTalkInfo();
    mUnitNameId = 0;
}

CAdvMessage::~CAdvMessage() {}

s32 CAdvMessage::Init() {
    return 0;
}

void CAdvMessage::Update() {}

void CAdvMessage::LoadMesData(const char *file) {
    GameData *game         = data_020ddb30;
    cFieldMenuMode *window = MenuManager::GetInstance()->mMainMenu;
    const char *path       = game->GetLocalizedPath(file, 0);
    static_cast<cMainEffect *>(window)->LoadMessage(path);
}

void CAdvMessage::UnloadMesData() {
    static_cast<cMainEffect *>(MenuManager::GetInstance()->mMainMenu)->UnloadMessage();
}

void CAdvMessage::SetMes(s32 id, s32 arg) {
    static_cast<cMainEffect *>(MenuManager::GetInstance()->mMainMenu)->SetMessageNumber(arg);
    static_cast<cMainEffect *>(MenuManager::GetInstance()->mMainMenu)->ShowMessage(id);
}

void CAdvMessage::ClearMes() {
    FieldCursor::GetInstance()->Reset();
    static_cast<cMainEffect *>(MenuManager::GetInstance()->mMainMenu)->func_ov008_02155820(false);
}

u8 CAdvMessage::func_02086468() {
    return MenuManager::GetInstance()->mMainMenu->mUnk_1F;
}

void CAdvMessage::RegisterTalkInfo(const char *name, s32 id, fx32 offsetY, s32 offsetX) {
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
                mSpeakers[i].mId      = id;
                mSpeakers[i].mOffsetY = offsetY;
                mSpeakers[i].mOffsetX = offsetX;
            } else {
                mSpeakers[i].mId      = -1;
                mSpeakers[i].mOffsetY = 100 << 12;
                mSpeakers[i].mOffsetX = 0;
                memset(mSpeakers[i].mName, 0, sizeof(buffer));
            }
            return;
        }
    }
    if (id != -1) {
        for (s32 i = 0; i < 16; ++i) {
            if (mSpeakers[i].mId == -1) {
                mSpeakers[i].mId      = id;
                mSpeakers[i].mOffsetY = offsetY;
                mSpeakers[i].mOffsetX = offsetX;
                memcpy(mSpeakers[i].mName, buffer, sizeof(buffer));
                return;
            }
        }
    }
}

void CAdvMessage::ClearTalkInfo() {
    mOffsetY   = 100 << 12;
    mOffsetX   = 0;
    mSpeakerId = -1;
    for (s32 i = 0; i < 16; ++i) {
        mSpeakers[i].mId      = -1;
        mSpeakers[i].mOffsetY = 100 << 12;
        mSpeakers[i].mOffsetX = 0;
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
                mOffsetY   = mSpeakers[i].mOffsetY;
                mOffsetX   = mSpeakers[i].mOffsetX;
                return;
            }
        }
    }
}
