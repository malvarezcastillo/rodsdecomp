#pragma once

#include "Character/cUnit.hpp"
#include "Graphics/CellFileCache.hpp"
#include "Graphics/cVecFx32.hpp"
#include "types.h"
#include <base/dwc_account.h>
#include <string.h>

class CFlag;
struct SaveData;

struct GameData {
    /* 0000 */ CellFileCache mCellFiles;
    /* 0008 */ CellPackCache mCellPacks;
    /* 0010 */ s32 mMode;
    /* 0014 */ s32 mUnk_14;
    /* 0018 */ u8 mUnk_18;
    /* 0019 */ bool mChangingTask;
    /* 001A */ u8 mUnk_1A[6];
    /* 0020 */ s32 mLanguage;
    /* 0024 */ s32 mOptions;
    /* 0028 */ s32 mTextSpeed;
    /* 002C */ s32 mUnk_2C;
    /* 0030 */ CFlag *mFlags;
    /* 0034 */ s32 mProgress;
    /* 0038 */ s8 mMapType;
    /* 0039 */ u8 mMapNo;
    /* 003A */ s8 mUnk_3A;
    /* 003B */ u8 mUnk_3B;
    /* 003C */ s32 mUnk_3C;
    /* 0040 */ VecFx32 mPartyPositions[3];
    /* 0064 */ char mScript[64];
    /* 00A4 */ char mEnemyAnnihilationScript[64];
    /* 00E4 */ CFlag *mMapFlags;
    /* 00E8 */ s32 mFieldBgm;
    /* 00EC */ cUnit *mUnits;
    /* 00F0 */ s8 mPartyIds[3];
    /* 00F3 */ u8 mUnk_F3[3];
    /* 00F6 */ u8 mMemo[16][28][8];
    /* 0EF6 */ u8 mUnk_EF6[0x792];
    /* 1688 */ s32 mUnk_1688;
    /* 168C */ u8 mUnk_168C[0x28];
    /* 16B4 */ char mLoginName[32];
    /* 16D4 */ DWCUserData mWifiUser;
    /* 1714 */ bool mWifiSavePending;
    /* 1718 */ DWCFriendData mFriends[20];
    /* 1808 */ char mFriendNames[20][25];
    /* 19FC */ u8 mFriendCount;
    /* 19FD */ s8 mSaveSlot;
    /* 19FE */ u8 mUnk_19FE[2];
    /* 1A00 */ SaveData *mSaveData;
    /* 1A04 */ s8 mFloor;
    /* 1A05 */ s8 mDungeonType;
    /* 1A06 */ s8 mDungeonNo;
    /* 1A07 */ s8 mGimmick;
    /* 1A08 */ s8 mStart;
    /* 1A09 */ s8 mGoal;
    /* 1A0A */ s8 mAreas[9];
    /* 1A13 */ u8 mRoutes[9];
    /* 1A1C */ s16 mEnemies[9][5];
    /* 1A76 */ u8 mUnk_1A76[0x1B];
    /* 1A91 */ char mQuickMessages[12][36];
    /* 1C41 */ u8 mUnk_1C41[0x2F];
    /* 1C70 */ u8 mUnk_1C70;
    /* 1C71 */ u8 mUnk_1C71[0x27];
    /* 1C98 */ u8 mChangingDistance;
    /* 1C99 */ u8 mUnk_1C99[0xB];
    /* 1CA4 */ u16 mCameraDistance;
    /* 1CA6 */ u8 mUnk_1CA6[2];
    /* 1CA8 */ cVecFx32 mCameraTarget;
    /* 1CB8 */ cVecFx32 mCameraPosition;
    /* 1CC8 */ cVecFx32 mCameraShake;
    /* 1CD8 */ s32 mUnk_1CD8;
    /* 1CDC */ u8 mCameraUnit;
    /* 1CE0 */ s32 mCameraMode;
    /* 1CE4 */ float mWork[8];
    /* 1D04 */ u8 mContinueTown;
    /* 1D05 */ u8 mMessageButtons[4];
    /* 1D09 */ bool mLoadUnitExtra;
    /* 1D0A ... */

    bool IsOptionEnabled(s32 mask) const {
        return (mOptions & mask) != 0;
    }
    void SetOption(s32 mask, bool enabled) {
        if (enabled) {
            mOptions |= mask;
        } else {
            mOptions &= ~mask;
        }
    }
    s32 GetTextSpeed() const {
        return mTextSpeed;
    }

    const char *GetLanguageSuffix(s32 language);
    const char *GetLocalizedPath(const char *name, s32 directory);
    const char *Get2DPath(const char *file);
    s16 GetTextCapacityMultiplier();
    void InitFlags();
    s32 func_02074208();
    s32 func_0207423c();
    void func_02076038(s32 value, s32 arg);
    cUnit *GetUnit(u8 id) {
        return &mUnits[id];
    }
    bool IsInParty(u8 unit);
    void SavePartyPositions();
    s32 GetLastFloorOption();
    void ResetMultiDungeon();
    s32 LoadSaveData(const SaveData *save);
    void CopyPartyIds() {
        memcpy(mUnk_F3, mPartyIds, sizeof(mPartyIds));
    }
    void SaveConditions(u8 id);
    void RestoreConditions(u8 id);
    void func_02074c2c(u8 value);
    DWCUserData *GetWifiUser();
    void SetWifiSavePending(bool pending);
    bool IsWifiSavePending();
    void CompactFriends();
    DWCFriendData *GetFriends();
    void ClearFriend(int index);
    u8 func_02074c38();
    u8 GetShopGoodwill(s8 town);
    u8 GetShopGoodwill2(s8 town);
    void SetShopGoodwill(u8 town, u8 level, s32 amount);
    bool func_02075458();
    bool func_020754b4();
    void SetShopGoodwill2(u8 town, u8 level, s32 amount);
    void AddShopSpending(s32 town, s32 amount);
};

extern GameData *data_020ddb30;

inline GameData *GetGameData() {
    return data_020ddb30;
}
