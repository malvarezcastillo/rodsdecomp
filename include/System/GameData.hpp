#pragma once

#include "Character/cCondition.hpp"
#include "Character/cUnit.hpp"
#include "Graphics/CellFileCache.hpp"
#include "Graphics/cVecFx32.hpp"
#include "types.h"
#include <base/dwc_account.h>
#include <string.h>

class CFlag;
class cCharacter;
struct SaveData;

struct GameData {
    struct SavedConditions {
        /* 000 */ s32 mUnitId;
        /* 004 */ u8 mCount;
        /* 008 */ cCondition::SavedEntry mEntries[53];
        /* 284 */
    };

    struct Camera {
        /* 00 */ u8 mChangingDistance;
        /* 04 */ s32 mDirection;
        /* 08 */ fx32 mBaseDistance;
        /* 0C */ u16 mDistance;
        /* 0E */ u8 mUnk_0E[2];
        /* 10 */ cVecFx32 mTarget;
        /* 20 */ cVecFx32 mPosition;
        /* 30 */ cVecFx32 mShake;
        /* 40 */ fx32 mStep;
        /* 44 */ u8 mUnit;
        /* 48 */ s32 mMode;
        /* 4C */
    };

    /* 0000 */ CellFileCache mCellFiles;
    /* 0008 */ CellPackCache mCellPacks;
    /* 0010 */ s32 mMode;
    /* 0014 */ s32 mMultiplayerMode;
    /* 0018 */ u8 mFieldLoaded;
    /* 0019 */ bool mChangingTask;
    /* 001A */ u8 mUnk_1A[2];
    /* 001C */ s32 mExitRequest;
    /* 0020 */ s32 mLanguage;
    /* 0024 */ s32 mOptions;
    /* 0028 */ s32 mTextSpeed;
    /* 002C */ s32 mSaveVersion;
    /* 0030 */ CFlag *mFlags;
    /* 0034 */ s32 mProgress;
    /* 0038 */ s8 mMapType;
    /* 0039 */ s8 mMapNo;
    /* 003A */ s8 mPosNo;
    /* 003B */ u8 mUnk_3B;
    /* 003C */ s32 mMapPoint;
    /* 0040 */ VecFx32 mPartyPositions[3];
    /* 0064 */ char mScript[64];
    /* 00A4 */ char mEnemyAnnihilationScript[64];
    /* 00E4 */ CFlag *mMapFlags;
    /* 00E8 */ s32 mFieldBgm;
    /* 00EC */ cUnit *mUnits;
    /* 00F0 */ s8 mPartyIds[3];
    /* 00F3 */ u8 mSavedPartyIds[3];
    /* 00F6 */ u8 mMemo[16][28][8];
    /* 0EF8 */ SavedConditions mSavedConditions[3];
    /* 1684 */ u32 mDay;
    /* 1688 */ s32 mDayKind;
    /* 168C */ u8 mUnk_168C[0x28];
    /* 16B4 */ char mLoginName[27];
    /* 16CF */ u8 mGender;
    /* 16D0 */ u8 mFace;
    /* 16D1 */ u8 mColor;
    /* 16D2 */ u16 mConnectedPlayers;
    /* 16D4 */ DWCUserData mWifiUser;
    /* 1714 */ bool mWifiSavePending;
    /* 1718 */ DWCFriendData mFriends[20];
    /* 1808 */ char mFriendNames[20][25];
    /* 19FC */ u8 mFriendCount;
    /* 19FD */ s8 mSaveSlot;
    /* 19FE */ u8 mBackupFailed;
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
    /* 1A78 */ u32 mGimmickData[4];
    /* 1A88 */ s8 mNextDungeonNo;
    /* 1A89 */ s8 mNextPosition;
    /* 1A8C */ s32 mMapCount;
    /* 1A90 */ u8 mDungeonSyncPhase;
    /* 1A91 */ char mQuickMessages[12][36];
    /* 1C44 */ s32 mGimmickRemaining;
    /* 1C48 */ s32 mShopPoints[5];
    /* 1C5C */ s32 mShopSpending[5];
    /* 1C70 */ u8 mNameEntryType;
    /* 1C74 */ VecFx32 mSavedPositions[3];
    /* 1C98 */ Camera mCamera;
    /* 1CE4 */ float mWork[8];
    /* 1D04 */ s8 mContinueTown;
    /* 1D05 */ u8 mMessageButtons[4];
    /* 1D09 */ bool mLoadUnitExtra;
    /* 1D0C */ s32 mUnk_1D0C;
    /* 1D10 */

    static GameData *GetInstance();
    GameData();
    void Init();
    void InitUnits();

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
    s32 GetRecruitCount();
    s32 GetMainMemberCount();
    s32 AddRecruit(s32 index);
    void RemoveRecruit(s32 unit);
    void UpdateDay();
    bool IsGimmickCleared();
    void SetNextDungeonNo(s8 value);
    s8 GetNextDungeonNo();
    void SetNextPosition(s8 value);
    s8 GetNextPosition();
    void IncrementMapCount();
    s32 GetMapCount();
    cCharacter *GetCameraCharacter();
    void InitCamera(u16 distance, bool reset);
    void UpdateCameraDistance();
    void ChangeCameraDistance(s32 distance, s32 duration);
    cUnit *GetUnit(u8 id) {
        return &mUnits[id];
    }
    bool IsInParty(u8 unit);
    void SavePartyPositions();
    void SavePosition(s32 slot);
    const char *GetDefaultMessage(s32 index);
    s32 GetLastFloorOption();
    void ResetMultiDungeon();
    void InitSaveRegions();
    void WriteSaveData(SaveData *save);
    s32 ValidateSaveData(const SaveData *save);
    s32 LoadSaveData(const SaveData *save);
    void CopyPartyIds() {
        memcpy(mSavedPartyIds, mPartyIds, sizeof(mPartyIds));
    }
    void SaveConditions(u8 id);
    void RestoreConditions(u8 id);
    void SetDungeonSyncPhase(u8 phase);
    s8 GetFloor() const {
        return mFloor;
    }
    void SetFloor(s8 floor) {
        mFloor = floor;
    }
    s8 GetDungeonType() const {
        return mDungeonType;
    }
    void SetDungeonType(s8 type) {
        mDungeonType = type;
    }
    s8 GetDungeonNo() const {
        return mDungeonNo;
    }
    void SetDungeonNo(s8 number) {
        mDungeonNo = number;
    }
    s8 GetGimmick() const {
        return mGimmick;
    }
    void SetGimmick(s8 gimmick) {
        mGimmick = gimmick;
    }
    s8 GetStart() const {
        return mStart;
    }
    void SetStart(s8 start) {
        mStart = start;
    }
    s8 GetGoal() const {
        return mGoal;
    }
    void SetGoal(s8 goal) {
        mGoal = goal;
    }
    s8 GetArea(s32 index) const {
        return mAreas[index];
    }
    void SetArea(s32 index, s8 area) {
        mAreas[index] = area;
    }
    u8 GetRoutes(s32 index) const {
        return mRoutes[index];
    }
    void SetRoutes(s32 index, u8 routes) {
        mRoutes[index] = routes;
    }
    s16 GetEnemy(s32 area, s32 index) const {
        return mEnemies[area][index];
    }
    void SetEnemy(s32 area, s32 index, s16 enemy) {
        mEnemies[area][index] = enemy;
    }
    const u32 *GetGimmickData() {
        return mGimmickData;
    }
    u32 GetGimmickData(s32 index) const {
        return mGimmickData[index];
    }
    void SetGimmickData(s32 index, u32 data) {
        mGimmickData[index] = data;
    }
    void InitWifiUser();
    DWCUserData *GetWifiUser();
    void SetWifiSavePending(bool pending);
    bool IsWifiSavePending();
    bool UpdateFriend(const DWCFriendData *data, s32 action, const char *name);
    bool UpdateFriendName(const DWCFriendData *data, const char *name);
    void CompactFriends();
    DWCFriendData GetFriend(s32 index);
    DWCFriendData *GetFriends();
    char *GetFriendName(u32 index);
    u8 GetFriendCount();
    void ClearFriend(int index);
    u8 GetDungeonSyncPhase();
    u8 GetShopGoodwill(s8 town);
    u8 GetShopGoodwill2(s8 town);
    void SetShopGoodwill(u8 town, u8 level, s32 amount);
    bool CanUseButterfly();
    bool CanUseFly();
    void SetShopGoodwill2(u8 town, u8 level, s32 amount);
    void AddShopPoints(s32 town, s32 amount);
    void AddShopSpending(s32 town, s32 amount);
    void UpdateOverlayHeap();
    void SaveContinueTown();
    u16 GetContinueMap();
    void UpdateContinueTown();
};

extern GameData *data_020ddb30;

inline GameData *GetGameData() {
    return data_020ddb30;
}
