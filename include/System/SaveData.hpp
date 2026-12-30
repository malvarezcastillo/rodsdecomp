#pragma once

#include "Character/cUnit.hpp"
#include "System/Nitro.hpp"
#include <base/dwc_account.h>

// The save image stores a copy of each unit, including its vtable pointer.
struct SaveData {
    /* 0000 */ s32 mVersion;
    /* 0004 */ u32 mSize;
    /* 0008 */ s32 mSaveSlot;
    /* 000C */ s32 mLanguage;
    /* 0010 */ u32 mFrameCount;
    /* 0014 */ s32 mOptions;
    /* 0018 */ s32 mTextSpeed;
    /* 001C */ s32 mProgress;
    /* 0020 */ u32 mFlags[128];
    /* 0220 */ u32 mMapFlags[4];
    /* 0230 */ u8 mUnits[16][sizeof(cUnit)];
    /* 25B0 */ u8 mInventory[0xE28];
    /* 33D8 */ u8 mShortcuts[0xC0];
    /* 3498 */ s32 mPartyIds[3];
    /* 34A4 */ s32 mMapType;
    /* 34A8 */ s32 mMapNo;
    /* 34AC */ s32 mKafra;
    /* 34B0 */ u32 mGuildRank;
    /* 34B4 */ u32 mGuildFame;
    /* 34B8 */ s16 mMainQuestId;
    /* 34BA */ s16 mQuestId;
    /* 34BC */ s16 mQuestTown;
    /* 34BE */ s16 mClearQuestCount;
    /* 34C0 */ char mGuildName[64];
    /* 3500 */ s8 mOrderAble[8];
    /* 3508 */ u8 mQuestStates[100];
    /* 356C */ VecFx32 mPartyPositions[3];
    /* 3590 */ u8 mMemo[16][28][8];
    /* 4390 */ char mQuickMessages[12][36];
    /* 4540 */ u8 mLoginName[28];
    /* 455C */ u8 mAppearance[4];
    /* 4560 */ DWCUserData mWifiUser;
    /* 45A0 */ DWCFriendData mFriends[20];
    /* 4690 */ char mFriendNames[20][25];
    /* 4884 */ s32 mFriendCount;
    /* 4888 */ s32 mShopPoints[5];
    /* 489C */ s32 mShopSpending[5];
    /* 48B0 */ s32 mCameraDistance;
    /* 48B4 */ u8 mMessageButtons[4];
    /* 48B8 */ u8 mPadding[0xB40];
    /* 53F8 */ u64 mChecksum;
    /* 5400 */

    const cUnit *GetUnit(s32 id) const {
        return reinterpret_cast<const cUnit *>(mUnits[id]);
    }
};
// GameData::InitSaveRegions puts the save slots this far apart. To save more data, make mPadding smaller.
SDK_COMPILER_ASSERT(sizeof(SaveData) == 0x5400);
