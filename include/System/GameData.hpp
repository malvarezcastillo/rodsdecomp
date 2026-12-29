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
    enum MapType {
        MAP_GEFFEN                  = 0,
        MAP_MOROCC                  = 1,
        MAP_PRONTERA                = 2,
        MAP_JUNO                    = 3,
        MAP_LIGHTHALZEN             = 4,
        MAP_GUILD_1                 = 5,
        MAP_GUILD_2                 = 6,
        MAP_GUILD_3                 = 7,
        MAP_GEFFEN_BRIDGE           = 8,
        MAP_WEST_PRONTERA_WOODS     = 12,
        MAP_EAST_MJOLNIR            = 14,
        MAP_LABORATORY_B1F          = 22,
        MAP_LABORATORY_B2F          = 23,
        MAP_LABORATORY_B3F          = 24,
        MAP_GLAST_HEIM_ROOM_1       = 31,
        MAP_GLAST_HEIM_ROOM_2       = 32,
        MAP_WORLD                   = 34,
        MAP_YUSIDRA_CAVES           = 35,
        MAP_GEFFEN_HOTEL            = 36,
        MAP_GEFFEN_ITEM_SHOP        = 37,
        MAP_GEFFEN_WEAPON_SHOP      = 38,
        MAP_MOROCC_HOTEL            = 39,
        MAP_MOROCC_WEAPON_SHOP      = 40,
        MAP_MOROCC_SMITHY           = 41,
        MAP_MOROCC_BAR              = 42,
        MAP_PRONTERA_HOTEL          = 43,
        MAP_PRONTERA_ITEM_SHOP      = 44,
        MAP_PRONTERA_WEAPON_SHOP    = 45,
        MAP_PRONTERA_SMITHY         = 46,
        MAP_PRONTERA_BAR            = 47,
        MAP_JUNO_ITEM_SHOP          = 48,
        MAP_JUNO_WEAPON_SHOP        = 49,
        MAP_JUNO_SMITHY             = 50,
        MAP_LIGHTHALZEN_HOTEL       = 51,
        MAP_LIGHTHALZEN_ITEM_SHOP   = 52,
        MAP_LIGHTHALZEN_WEAPON_SHOP = 53,
        MAP_SWORDSMAN_GUILD         = 54,
        MAP_MAGICIAN_GUILD          = 55,
        MAP_ARCHER_GUILD            = 56,
        MAP_ACOLYTE_GUILD           = 57,
        MAP_THIEF_GUILD             = 58,
        MAP_MERCHANT_GUILD          = 59,
        MAP_TOWER_LOW               = 67,
        MAP_TOWER_MIDDLE            = 68,
        MAP_TOWER_HIGH              = 69,
        MAP_TOWER_LOBBY             = 70,
        MAP_TAEKWON_GUILD           = 72,
        MAP_TOWER_CHAT              = 74,
        MAP_DEAD_PIT_B4F            = 77,
        MAP_GEFFEN_BAR              = 82,
        MAP_MOROCC_ITEM_SHOP        = 83,
        MAP_JUNO_HOTEL              = 84,
        MAP_JUNO_BAR                = 85,
        MAP_LIGHTHALZEN_BAR         = 86,
        MAP_GEFFEN_MENU             = 90,
        MAP_MOROCC_MENU             = 91,
        MAP_PRONTERA_MENU           = 92,
        MAP_JUNO_MENU               = 93,
        MAP_LIGHTHALZEN_MENU        = 94
    };

    enum MapCategory {
        CATEGORY_TOWN        = 0,
        CATEGORY_GUILD       = 1,
        CATEGORY_FIELD       = 2,
        CATEGORY_DUNGEON     = 3,
        CATEGORY_JOB_GUILD   = 4,
        CATEGORY_HOTEL       = 6,
        CATEGORY_ITEM_SHOP   = 7,
        CATEGORY_WEAPON_SHOP = 8,
        CATEGORY_SMITHY      = 9,
        CATEGORY_BAR         = 10,
        CATEGORY_WORLD       = 13,
        CATEGORY_TOWN_MENU   = 14
    };

    // Flags in mFlags. The others belong to the story, the quests and the treasure chests.
    enum GameFlag {
        FLAG_AI_SKILLS             = 54, // before the story allows them
        FLAG_CONTINUE_GEFFEN       = 64,
        FLAG_CONTINUE_MOROCC       = 65,
        FLAG_CONTINUE_PRONTERA     = 66,
        FLAG_CONTINUE_JUNO         = 67,
        FLAG_CONTINUE_LIGHTHALZEN  = 68,
        FLAG_FACES_HIDDEN          = 81,
        FLAG_SHORTCUTS_HIDDEN      = 82,
        FLAG_QUEST_CLEARED         = 85,
        FLAG_AIRSHIP_TO_JUNO       = 86,
        FLAG_FIELD_INTRO_SHOWN     = 87,
        FLAG_RETURN_TO_TOWN_MENU   = 88,
        FLAG_TOWER_15_CLEARED      = 89,
        FLAG_TOWER_30_CLEARED      = 90,
        FLAG_RETURN_TO_TOWER_LOBBY = 91,
        FLAG_SWITCHES              = 97, // of a gimmick, up to three
        FLAG_NO_AI                 = 4000, // set during events
        FLAG_NO_SPAWNS             = 4001,
        FLAG_NO_SUMMONS            = 4002,
        FLAG_NO_AREAS              = 4004,
        FLAG_NO_FIELD_INPUT        = 4005,
        FLAG_NO_WINGS              = 4006,
        FLAG_NO_TEMPORARY_SAVE     = 4007,
        FLAG_NO_ATTACKING          = 4008,
        FLAG_NO_SHORTCUTS          = 4009,
        FLAG_NO_MENU_BUTTON        = 4010,
        FLAG_NO_PARTY_PICKING      = 4011,
        FLAG_SCRIPT_CURSOR         = 4012, // the script shows the cursor
        FLAG_SHOW_CONTROLS         = 4013, // also while a script runs
        FLAG_WARP_BY_SKILL         = 4014, // without a Butterfly Wing
        FLAG_NO_INITIAL_SPAWNS     = 4015,
        FLAG_CONTINUING            = 4016, // after a game over
        FLAG_NO_MOVING             = 4017,
        FLAG_NO_ENEMY_AI           = 4018,
        FLAG_FLY_WING_USED         = 4019,
        FLAG_FIXED_GUILD_MAP       = 4020, // not the one for the guild rank

        FLAG_SKIP_TITLE_INTRO = FLAG_NO_AI // the title screen uses the same flag
    };

    enum DungeonSyncPhase {
        DUNGEON_SYNC_NONE,
        DUNGEON_SYNC_REQUESTED,
        DUNGEON_SYNC_LAYOUT,
        DUNGEON_SYNC_FIRST_ENEMY_BLOCK,
        DUNGEON_SYNC_SECOND_ENEMY_BLOCK
    };

    struct SavedConditions {
        /* 000 */ s32 mUnitId;
        /* 004 */ u8 mCount;
        /* 008 */ cCondition::SavedEntry mEntries[cCondition::COUNT];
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
