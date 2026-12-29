#pragma once
#include "Graphics/cVecFx32.hpp"

#include "Script/LuaScript.hpp"

class CMapScript {
public:
    struct Area {
        /* 00 */ VecFx32 mStart;
        /* 0C */ union {
            fx32 mRadius;
            VecFx32 mEnd;
        };
        /* 18 */ fx32 mLineRadius;
        /* 1C */ union {
            struct {
                /* 1C */ u8 mMapType;
                /* 1D */ u8 mMapNo;
                /* 1E */ s8 mPosNo;
            };
            char mScript[64];
        };
        /* 5C */ s16 mProgressLow;
        /* 5E */ s16 mProgressHigh;
        /* 60 */ s16 mEnableFlag;
        /* 62 */ s16 mDisableFlag;
        /* 64 */ u8 mType;
        /* 65 */ u8 mAction;
        /* 66 */ u8 mEffectIndex;
        /* 68 */
    };

    struct Npc {
        /* 00 */ u16 mId;
        /* 02 */ u8 mSize;
        /* 03 */ u8 mAttr;
        /* 04 */ char mScriptName[64];
        /* 44 */ s32 mType;
        /* 48 */ s32 mTreasureId;
        /* 4C */ s32 mTreasureNum;
        /* 50 */ s32 mTreasureFlag;
        /* 54 */ VecFx32 mPosition;
        /* 60 */ u16 mRotation;
        /* 64 */
    };

    struct MiniMap {
        /* 000 */ fx32 mInterval;
        /* 004 */ u8 mAreas[256];
        /* 104 */ char mFileName[16];
        /* 114 */ u16 mMsgIndex;
        /* 118 */
    };

    struct Icon {
        /* 00 */ s32 mType;
        /* 04 */ u8 mX;
        /* 05 */ u8 mY;
        /* 08 */
    };

    struct SurroundEffect {
        /* 00 */ s32 mId;
        /* 04 */ VecFx32 mPosition;
        /* 10 */ s16 mHandle;
        /* 12 */ s16 mEnableFlag;
        /* 14 */
    };

    /* 00 (vtable) */
    /* 04 */ LuaScript mLua;
    /* 6C */ Area *mAreas;
    /* 70 */ VecFx32 *mPositions;
    /* 74 */ Npc *mNpcs;
    /* 78 */ VecFx32 *mSpawnPositions;
    /* 7C */ u16 *mEnemies;
    /* 80 */ u16 *mAreaEffects;
    /* 84 */ u8 mUnk_84[4];
    /* 88 */ u8 mAreaCount;
    /* 89 */ u8 mPositionCount;
    /* 8A */ u8 mNpcCount;
    /* 8B */ u8 mSpawnPositionCount;
    /* 8C */ u8 mEnemyCount;
    /* 8D */ u8 mSummonPositionCount;
    /* 8E */ u8 mSummonEnemyCount;
    /* 8F */ u8 mUnk_8F[1];
    /* 90 */ fx32 mCameraMinX;
    /* 94 */ fx32 mCameraMinZ;
    /* 98 */ fx32 mCameraMaxX;
    /* 9C */ fx32 mCameraMaxZ;
    /* A0 */ u8 mSpawnCount;
    /* A1 */ u8 mUnk_A1[3];
    /* A4 */ s32 mSpawnTime;
    /* A8 */ u8 mSpawned;
    /* A9 */ u8 mSummonCount;
    /* AA */ u8 mSummoned;
    /* AB */ u8 mLastSpawnPosition;
    /* AC */ MiniMap *mMiniMap;
    /* B0 */ s8 mIconCount;
    /* B1 */ u8 mUnk_B1[3];
    /* B4 */ Icon *mIcons;
    /* B8 */ s32 mMapPoint;
    /* BC */ u8 mAreaEffectCount;
    /* BD */ u8 mUnk_BD[3];
    /* C0 */ SurroundEffect *mEffects;
    /* C4 */ u8 mEffectCount;
    /* C5 */ bool mStopMotions;
    /* C8 */ VecFx32 *mSummonPositions;
    /* CC */ u16 *mSummonEnemies;
    /* D0 */
    virtual ~CMapScript();
    static CMapScript *GetInstance();
    void LoadType(const char *file);
    void Load(const char *typeFile, const char *mapFile);
    void Free();
    bool func_02064988(cVecFx32 &position);
    void func_02064a3c(const cVecFx32 &position);
    void func_02064c44(const cVecFx32 &position);
    void RemoveEffects();
    void func_02064d74();
    void func_0206506c();

    CMapScript();
    static void DestroyInstance();
    void Open();
    s32 FindArea(const cVecFx32 *position);
    void func_0206511c();
    void SummonEnemies(u32 count);
    void SpawnEnemy(u8 position, u8 enemy);
    void SpawnSummon(u8 position, u8 enemy);
    void ShufflePositions(u8 *positions, s32 count);
};
