#pragma once

#include "Character/cUnit.hpp"

// The save image stores a copy of each unit, including its vtable pointer.
struct SaveData {
    /* 0000 */ s32 mUnk_00;
    /* 0004 */ u32 mUnk_04;
    /* 0008 */ s32 mUnk_08;
    /* 000C */ s32 mLanguage;
    /* 0010 */ u32 mFrameCount;
    /* 0014 */ s32 mOptions;
    /* 0018 */ s32 mTextSpeed;
    /* 001C */ s32 mProgress;
    /* 0020 */ u32 mFlags[128];
    /* 0220 */ u32 mUnk_220[4];
    /* 0230 */ u8 mUnits[16][sizeof(cUnit)];
    /* 25B0 */ u8 mInventory[0xE28];
    /* 33D8 */ u8 mShortcuts[0xC0];
    /* 3498 */ s32 mPartyIds[3];
    /* 34A4 */ s32 mMapType;
    /* 34A8 */ s32 mMapNo;
    /* 34AC */ u8 mUnk_34AC[0x1F54];
    /* 5400 */

    const cUnit *GetUnit(s32 id) const {
        return reinterpret_cast<const cUnit *>(mUnits[id]);
    }
};
