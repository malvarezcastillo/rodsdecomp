#pragma once

#include "types.h"

class CAdvMessage {
public:
    struct TalkInfo {
        /* 00 */ s32 mId;
        /* 04 */ fx32 mOffsetY;
        /* 08 */ s32 mOffsetX;
        /* 0C */ u16 mName[32];
        /* 4C */
    };

    /* 000 (vtable) */
    /* 004 */ TalkInfo mSpeakers[16];
    /* 4C4 */ s32 mSpeakerId;
    /* 4C8 */ fx32 mOffsetY;
    /* 4CC */ s32 mOffsetX;
    /* 4D0 */ s32 mUnitNameId;
    /* 4D4 */

    CAdvMessage();
    virtual ~CAdvMessage();

    s32 Init();
    void Update();
    void LoadMesData(const char *file);
    void UnloadMesData();
    void SetMes(s32 id, s32 arg);
    void ClearMes();
    u8 func_02086468();
    void RegisterTalkInfo(const char *name, s32 id, fx32 offsetY, s32 offsetX);
    void ClearTalkInfo();
    void SelectSpeaker(const u16 *name);
};
