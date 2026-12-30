#include "Map/CMapScript.hpp"
#include "Character/cAction.hpp"
#include "Effect/EffectManager.hpp"
#include "Guild/cGuildManager.hpp"
#include "Map/FieldController.hpp"
#include "Network/Network.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CAdvScript.hpp"
#include "Script/CFlag.hpp"
#include "Script/CommonScript.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/Random.hpp"
#include <nnsys/g3d.h>
#include <string.h>

#pragma thumb on

static CMapScript *sInstance;

CMapScript::CMapScript() {
    mAreas               = NULL;
    mPositions           = NULL;
    mNpcs                = NULL;
    mSpawnPositions      = NULL;
    mSummonPositions     = NULL;
    mEnemies             = NULL;
    mSummonEnemies       = NULL;
    mAreaCount           = 0;
    mPositionCount       = 0;
    mNpcCount            = 0;
    mSpawnPositionCount  = 0;
    mEnemyCount          = 0;
    mSummonPositionCount = 0;
    mSummonEnemyCount    = 0;
    mCameraMinX          = -FX32_CONST(1000);
    mCameraMinZ          = -FX32_CONST(1000);
    mCameraMaxX          = FX32_CONST(1000);
    mCameraMaxZ          = FX32_CONST(1000);
    mSpawnCount          = 0;
    mSpawnTime           = 0;
    mSpawned             = 0;
    mSummonCount         = 0;
    mSummoned            = 0;
    mLastSpawnPosition   = 255;
    mIcons               = NULL;
    mIconCount           = 0;
    mMiniMap             = new(1, NULL, 0) MiniMap;
    memset(mMiniMap->mFileName, 0, sizeof(mMiniMap->mFileName));
    mMapPoint        = 31;
    mAreaEffects     = NULL;
    mAreaEffectCount = 0;
    mEffects         = NULL;
    mEffectCount     = 0;
    mStopMotions     = false;
    memset(GetGameData()->mEnemyAnnihilationScript, 0, sizeof(GetGameData()->mEnemyAnnihilationScript));
}

CMapScript::~CMapScript() {
    this->Free();
    if (mMiniMap) {
        delete mMiniMap;
        mMiniMap = NULL;
    }
}

CMapScript *CMapScript::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) CMapScript;
    }
    return sInstance;
}

void CMapScript::DestroyInstance() {
    if (sInstance) {
        delete sInstance;
        sInstance = NULL;
    }
}

void CMapScript::Open() {
    mLua.Open();
    lua_settop(mLua.mState, 0);
}

void CMapScript::LoadType(const char *file) {
    LuaScript lua;
    lua.Open();
    lua_settop(lua.mState, 0);
    CommonScript::GetInstance()->RegisterFlags(&lua);
    lua.RunFile(file);
    const char *name = lua.GetStringField("%s%s%s", "MapTypeData", "MinMap", "FileName");
    if (name) {
        strcpy(mMiniMap->mFileName, name);
    }
    mMiniMap->mMsgIndex = lua.GetIntField("%s%s%s", "MapTypeData", "MinMap", "MsgIndex");
    mMiniMap->mInterval = lua.GetFixedField("%s%s%s", "MapTypeData", "MinMap", "Interval");
    for (s32 i = 0; i < 256; ++i) {
        mMiniMap->mAreas[i] = lua.GetIntField("%s%s%s%d", "MapTypeData", "MinMap", "Area", i + 1);
    }
    if (mIcons) {
        delete[] mIcons;
        mIcons = NULL;
    }
    mIconCount = 0;
    mMapPoint  = 31;
    mIconCount = lua.GetIntField("%s%s", "MapTypeData", "IconNum");
    mIcons     = new(0, NULL, 0) Icon[mIconCount];
    for (s32 i = 0; i < mIconCount; ++i) {
        Icon *icon  = &mIcons[i];
        s32 index   = i + 1;
        icon->mType = lua.GetIntField("%s%s%d%s", "MapTypeData", "Icon", index, "Type");
        icon->mX    = lua.GetIntField("%s%s%d%s", "MapTypeData", "Icon", index, "PosX");
        icon->mY    = lua.GetIntField("%s%s%d%s", "MapTypeData", "Icon", index, "PosY");
    }
    mMapPoint = lua.GetIntField("%s%s", "MapTypeData", "MapPoint");
    lua.Close();
}

static inline void SortBounds(fx32 &lo, fx32 &hi) {
    if (lo > hi) {
        fx32 tmp = lo;
        lo       = hi;
        hi       = tmp;
    }
}

void CMapScript::Load(const char *typeFile, const char *mapFile) {
    this->Free();
    this->LoadType(typeFile);
    this->Open();
    CommonScript::GetInstance()->Register(&mLua);
    CommonScript::GetInstance()->RegisterMultiDungeon(&mLua);
    mLua.RunFile(mapFile);
    const char *info    = "MapInfo";
    const char *format  = "%s%s%s";
    const char *camera  = "Camera";
    const char *npcInfo = "FixNpcInfo";
    mCameraMinX         = mLua.GetFixedField(format, info, camera, "X0");
    mCameraMinZ         = mLua.GetFixedField(format, info, camera, "Z0");
    mCameraMaxX         = mLua.GetFixedField(format, info, camera, "X1");
    mCameraMaxZ         = mLua.GetFixedField(format, info, camera, "Z1");
    SortBounds(mCameraMinX, mCameraMaxX);
    SortBounds(mCameraMinZ, mCameraMaxZ);

    u8 effectCount = 1;
    mAreaCount     = mLua.GetIntField("%s%s", info, "AreaNum");
    mAreas         = new(0, NULL, 0) Area[mAreaCount];
    for (s32 i = 0; i < mAreaCount; ++i) {
        Area *area         = &mAreas[i];
        s32 index          = i + 1;
        area->mType        = mLua.GetIntField("%s%s%d%s", info, "Area", index, "Type");
        area->mAction      = mLua.GetIntField("%s%s%d%s", info, "Area", index, "Action");
        area->mEffectIndex = 255;
        switch (area->mType) {
            case 0:
                if (area->mAction == 1 || area->mAction == 3 || area->mAction == 4 || area->mAction == 5) {
                    area->mEffectIndex = effectCount;
                    ++effectCount;
                }
                area->mStart.x = mLua.GetFixedField("%s%s%d%s", info, "Area", index, "X");
                area->mStart.y = mLua.GetFixedField("%s%s%d%s", info, "Area", index, "Y");
                area->mStart.z = mLua.GetFixedField("%s%s%d%s", info, "Area", index, "Z");
                area->mRadius  = mLua.GetFixedField("%s%s%d%s", info, "Area", index, "Radius");
                break;
            case 1:
                area->mStart.x = mLua.GetFixedField("%s%s%d%s", info, "Area", index, "X0");
                area->mStart.y = mLua.GetFixedField("%s%s%d%s", info, "Area", index, "Y0");
                area->mStart.z = mLua.GetFixedField("%s%s%d%s", info, "Area", index, "Z0");
                area->mEnd.x   = mLua.GetFixedField("%s%s%d%s", info, "Area", index, "X1");
                area->mEnd.y   = mLua.GetFixedField("%s%s%d%s", info, "Area", index, "Y1");
                area->mEnd.z   = mLua.GetFixedField("%s%s%d%s", info, "Area", index, "Z1");
                SortBounds(area->mStart.x, area->mEnd.x);
                SortBounds(area->mStart.y, area->mEnd.y);
                SortBounds(area->mStart.z, area->mEnd.z);
                break;
            case 2:
                area->mStart.x    = mLua.GetFixedField("%s%s%d%s", info, "Area", index, "X0");
                area->mStart.y    = mLua.GetFixedField("%s%s%d%s", info, "Area", index, "Y0");
                area->mStart.z    = mLua.GetFixedField("%s%s%d%s", info, "Area", index, "Z0");
                area->mEnd.x      = mLua.GetFixedField("%s%s%d%s", info, "Area", index, "X1");
                area->mEnd.y      = mLua.GetFixedField("%s%s%d%s", info, "Area", index, "Y1");
                area->mEnd.z      = mLua.GetFixedField("%s%s%d%s", info, "Area", index, "Z1");
                area->mLineRadius = mLua.GetFixedField("%s%s%d%s", info, "Area", index, "Radius");
                break;
        }
        switch (area->mAction) {
            case 0:
            case 1:
            case 3:
            case 4:
                area->mMapType = mLua.GetIntField("%s%s%d%s", info, "Area", index, "MapType");
                area->mMapNo   = mLua.GetIntField("%s%s%d%s", info, "Area", index, "MapNo");
                area->mPosNo   = mLua.GetIntField("%s%s%d%s", info, "Area", index, "PosNo");
                break;
            case 2:
                strcpy(area->mScript, mLua.GetStringField("%s%s%d%s", info, "Area", index, "Script"));
                area->mProgressLow  = mLua.GetIntField("%s%s%d%s", info, "Area", index, "GameProgL");
                area->mProgressHigh = mLua.GetIntField("%s%s%d%s", info, "Area", index, "GameProgH");
                area->mEnableFlag   = mLua.GetIntField("%s%s%d%s", info, "Area", index, "EnableFlag");
                area->mDisableFlag  = mLua.GetIntField("%s%s%d%s", info, "Area", index, "DisableFlag");
                break;
            case 5:
                strcpy(area->mScript, mLua.GetStringField("%s%s%d%s", info, "Area", index, "Script"));
                break;
        }
    }

    if (effectCount) {
        mAreaEffectCount = effectCount;
        mAreaEffects     = new(0, NULL, 0) u16[mAreaEffectCount];
        for (s32 i = 0; i < mAreaEffectCount; ++i) {
            mAreaEffects[i] = 255;
        }
    }
    const char *pos = "Pos";
    mPositionCount  = mLua.GetIntField("%s%s", info, "PosNum");
    mPositions      = new(0, NULL, 0) VecFx32[mPositionCount];
    for (s32 i = 0; i < mPositionCount; ++i) {
        VecFx32 *p = &mPositions[i];
        s32 index  = i + 1;
        p->x       = mLua.GetFixedField("%s%s%d%s", info, pos, index, "X");
        p->y       = mLua.GetFixedField("%s%s%d%s", info, pos, index, "Y");
        p->z       = mLua.GetFixedField("%s%s%d%s", info, pos, index, "Z");
    }

    mNpcCount = mLua.GetIntField("%s%s", info, "FixNpcInfoNum");
    mNpcs     = new(0, NULL, 0) Npc[mNpcCount];
    for (s32 i = 0; i < mNpcCount; ++i) {
        Npc *npc = &mNpcs[i];
        u8 index = i + 1;
        npc->mId = mLua.GetIntField("%s%s%d%s", info, npcInfo, index, "ID");
        if (npc->mId == 18 && GetGameData()->mMapType >= GameData::MAP_GUILD_1 &&
            GetGameData()->mMapType <= GameData::MAP_GUILD_3) {
            npc->mId += cGuildManager::GetInstance()->mKafra;
            npc->mId += cGuildManager::GetInstance()->mKafra == 5 ? 46 : 0;
        }
        npc->mSize = mLua.GetIntField("%s%s%d%s", info, npcInfo, index, "Size");
        npc->mAttr = mLua.GetIntField("%s%s%d%s", info, npcInfo, index, "Attr");
        strcpy(npc->mScriptName, mLua.GetStringField("%s%s%d%s", info, npcInfo, index, "ScriptName"));
        if (!strcmp(npc->mScriptName, "TREASURE")) {
            npc->mType         = mLua.GetIntField("%s%s%d%s", info, npcInfo, index, "TreasureType");
            npc->mTreasureId   = mLua.GetIntField("%s%s%d%s", info, npcInfo, index, "TreasureID");
            npc->mTreasureNum  = mLua.GetIntField("%s%s%d%s", info, npcInfo, index, "TreasureNum");
            npc->mTreasureFlag = mLua.GetIntField("%s%s%d%s", info, npcInfo, index, "TreasureFlag");
        } else if (!strcmp(npc->mScriptName, "GIMMICK")) {
            npc->mType         = mLua.GetIntField("%s%s%d%s", info, npcInfo, index, "GimmickType");
            npc->mTreasureId   = 0;
            npc->mTreasureNum  = 0;
            npc->mTreasureFlag = -1;
        } else {
            npc->mType         = 0;
            npc->mTreasureId   = 0;
            npc->mTreasureNum  = 0;
            npc->mTreasureFlag = -1;
        }
        npc->mPosition.x = mLua.GetFixedField("%s%s%d%s", info, npcInfo, index, "X");
        npc->mPosition.y = mLua.GetFixedField("%s%s%d%s", info, npcInfo, index, "Y");
        npc->mPosition.z = mLua.GetFixedField("%s%s%d%s", info, npcInfo, index, "Z");
        npc->mRotation   = mLua.GetIntField("%s%s%d%s", info, npcInfo, index, "Rot");
    }

    const char *spawn   = "PopPos";
    mSpawnPositionCount = mLua.GetIntField("%s%s", info, "PopPosNum");
    mSpawnPositions     = new(0, NULL, 0) VecFx32[mSpawnPositionCount];
    for (s32 i = 0; i < mSpawnPositionCount; ++i) {
        VecFx32 *p = &mSpawnPositions[i];
        s32 index  = i + 1;
        p->x       = mLua.GetFixedField("%s%s%d%s", info, spawn, index, "X");
        p->y       = mLua.GetFixedField("%s%s%d%s", info, spawn, index, "Y");
        p->z       = mLua.GetFixedField("%s%s%d%s", info, spawn, index, "Z");
    }
    const char *enemyInfo = "PopEnmInfo";
    mEnemyCount           = mLua.GetIntField("%s%s", info, "PopEnmNum");
    mEnemies              = new(0, NULL, 0) u16[mEnemyCount];
    for (s32 i = 0; i < mEnemyCount; ++i) {
        u16 *enemy = &mEnemies[i];
        *enemy     = mLua.GetIntField("%s%s%d%s", info, enemyInfo, (u8) (i + 1), "ID");
    }
    mSpawnCount = mLua.GetIntField("%s%s", info, "PopNum");
    mSpawnTime  = mLua.GetIntField("%s%s", info, "PopTime");

    const char *effectInfo = "SurroundEffect";
    mEffectCount           = mLua.GetIntField("%s%s", info, "EfcNum");
    mEffects               = new(0, NULL, 0) SurroundEffect[mEffectCount];
    for (s32 i = 0; i < mEffectCount; ++i) {
        SurroundEffect *effect = &mEffects[i];
        u8 index               = i + 1;
        effect->mId            = mLua.GetIntField("%s%s%d%s", info, effectInfo, index, "EfcID");
        effect->mPosition.x    = mLua.GetFixedField("%s%s%d%s", info, effectInfo, index, "EfcPosX");
        effect->mPosition.y    = mLua.GetFixedField("%s%s%d%s", info, effectInfo, index, "EfcPosY");
        effect->mPosition.z    = mLua.GetFixedField("%s%s%d%s", info, effectInfo, index, "EfcPosZ");
        effect->mHandle        = -1;
        effect->mEnableFlag    = mLua.GetIntField("%s%s%d%s", info, effectInfo, index, "EnableFlag");
    }
    mStopMotions = mLua.GetIntField("%s%s", info, "NoMotionFlag") != 0;

    const char *summon   = "BossSummonPos";
    mSummonPositionCount = mLua.GetIntField("%s%s", info, "BossSummonPosNum");
    mSummonPositions     = new(0, NULL, 0) VecFx32[mSummonPositionCount];
    for (s32 i = 0; i < mSummonPositionCount; ++i) {
        VecFx32 *p = &mSummonPositions[i];
        s32 index  = i + 1;
        p->x       = mLua.GetFixedField("%s%s%d%s", info, summon, index, "X");
        p->y       = mLua.GetFixedField("%s%s%d%s", info, summon, index, "Y");
        p->z       = mLua.GetFixedField("%s%s%d%s", info, summon, index, "Z");
    }
    const char *summonInfo = "BossSummonInfo";
    mSummonEnemyCount      = mLua.GetIntField("%s%s", info, "BossSummonEnmNum");
    mSummonEnemies         = new(0, NULL, 0) u16[mSummonEnemyCount];
    for (s32 i = 0; i < mSummonEnemyCount; ++i) {
        u16 *enemy = &mSummonEnemies[i];
        *enemy     = mLua.GetIntField("%s%s%d%s", info, summonInfo, (u8) (i + 1), "ID");
    }
    mSummonCount = mLua.GetIntField("%s%s", info, "BossSummonNum");
    mLua.Close();
}

void CMapScript::Free() {
    if (mIcons) {
        delete[] mIcons;
        mIcons = NULL;
    }
    if (mAreas) {
        delete[] mAreas;
        mAreas = NULL;
    }
    if (mPositions) {
        delete[] mPositions;
        mPositions = NULL;
    }
    if (mNpcs) {
        delete[] mNpcs;
        mNpcs = NULL;
    }
    if (mSpawnPositions) {
        delete[] mSpawnPositions;
        mSpawnPositions = NULL;
    }
    if (mEnemies) {
        delete[] mEnemies;
        mEnemies = NULL;
    }
    if (mSummonPositions) {
        delete[] mSummonPositions;
        mSummonPositions = NULL;
    }
    if (mSummonEnemies) {
        delete[] mSummonEnemies;
        mSummonEnemies = NULL;
    }
    mIconCount           = 0;
    mAreaCount           = 0;
    mPositionCount       = 0;
    mNpcCount            = 0;
    mSpawnPositionCount  = 0;
    mEnemyCount          = 0;
    mSummonPositionCount = 0;
    mSummonEnemyCount    = 0;
    mCameraMinX          = -FX32_CONST(1000);
    mCameraMinZ          = -FX32_CONST(1000);
    mCameraMaxX          = FX32_CONST(1000);
    mCameraMaxZ          = FX32_CONST(1000);
    mSpawnCount          = 0;
    mSpawnTime           = 0;
    mSpawned             = 0;
    mSummonCount         = 0;
    mSummoned            = 0;
    mStopMotions         = false;
    for (s32 i = 0; i < mAreaEffectCount; ++i) {
        if (mAreaEffects[i] != 255) {
            EffectManager *effects = EffectManager::GetInstance();
            effects->RemoveEffect(mAreaEffects[i]);
        }
    }
    if (mAreaEffects) {
        delete[] mAreaEffects;
        mAreaEffects = NULL;
    }
    mAreaEffectCount = 0;
    if (mEffects) {
        delete[] mEffects;
        mEffects = NULL;
    }
    memset(GetGameData()->mEnemyAnnihilationScript, 0, sizeof(GetGameData()->mEnemyAnnihilationScript));
    mLua.Close();
}

static inline fx32 LengthSquared(const VecFx32 &v) {
    return FX_MulInline(v.x, v.x) + FX_MulInline(v.y, v.y) + FX_MulInline(v.z, v.z);
}

s32 CMapScript::FindArea(const cVecFx32 *position) {
    for (s32 i = 0; i < mAreaCount; ++i) {
        Area *area = &mAreas[i];
        switch (area->mType) {
            case 0:
                if (VEC_Distance(position, &area->mStart) <= area->mRadius) {
                    return i;
                }
                break;
            case 1:
                if (position->y >= area->mStart.y && position->y <= area->mEnd.y && position->x >= area->mStart.x &&
                    position->x <= area->mEnd.x && position->z >= area->mStart.z && position->z <= area->mEnd.z) {
                    return i;
                }
                break;
            case 2: {
                VecFx32 line, offset, projection, delta;
                VEC_Subtract(&area->mEnd, &area->mStart, &line);
                VEC_Subtract(position, &area->mStart, &offset);
                fx32 t = FX_Div(VEC_DotProduct(&line, &offset), LengthSquared(line));
                if (t >= 0 && t <= FX32_ONE) {
                    projection.x = FX_MulInline(line.x, t);
                    projection.y = FX_MulInline(line.y, t);
                    projection.z = FX_MulInline(line.z, t);
                    VEC_Subtract(&projection, &offset, &delta);
                    if (FX_Sqrt(LengthSquared(delta)) <= area->mLineRadius) {
                        return i;
                    }
                }
                break;
            }
        }
    }
    return -1;
}

bool CMapScript::ClampCamera(cVecFx32 &position) {
    cVecFx32 corner, center;
    gFieldController->ScreenToWorld(255, 191, &corner, 0);
    center.Set(GetGameData()->mCamera.mTarget);
    corner.Subtract(center);
    bool clamped = false;
    fx32 x       = corner.x / 2;
    if (position.x < mCameraMinX + x) {
        position.x = mCameraMinX + x;
        clamped    = true;
    } else if (mCameraMaxX - x < position.x) {
        position.x = mCameraMaxX - x;
        clamped    = true;
    }
    fx32 z = corner.z / 2;
    if (position.z < mCameraMinZ + z) {
        position.z = mCameraMinZ + z;
        clamped    = true;
    } else if (mCameraMaxZ - z < position.z) {
        position.z = mCameraMaxZ - z;
        clamped    = true;
    }
    return clamped;
}

void CMapScript::UpdateAreaEffects(const cVecFx32 &) {
    bool enabled = !GetGameData()->mFlags->Test(GameData::FLAG_NO_AREAS);
    bool running = false;
    if (CAdvManager::GetInstance()->mScript->IsRunning()) {
        running = true;
    }

    EffectParams params;
    params.mType        = EffectParams::Particle;
    params.mModelType   = 0;
    params.mId          = 0;
    params.mAlpha       = 31;
    params.mColor       = 0x7FFF;
    params.mRotationX   = 0;
    params.mRotationY   = 0;
    params.mRotationZ   = 0;
    params.mScale       = FX32_ONE;
    params.mDepthOffset = 0;
    params.mSpeed       = FX32_ONE;
    params.mStartFrame  = 0;
    params.mFlags       = 0;

    for (s32 i = 0; i < mAreaCount; ++i) {
        Area *area = &mAreas[i];
        if (area->mEffectIndex == 255 || (area->mAction == 4 && !GetGameData()->IsGimmickCleared())) {
            continue;
        }
        cVecFx32 pos, offset;
        pos.Set(area->mStart.x, area->mStart.y, area->mStart.z);
        int x, y;
        NNS_G3dWorldPosToScrPos(&pos, &x, &y);
        if ((enabled == true && running == true) || (enabled == true && x >= -30 && x <= 286 && y >= -30 && y <= 222)) {
            if (mAreaEffects[area->mEffectIndex] == 255) {
                u8 effect;
                if (area->mMapType == GameData::MAP_WORLD) {
                    effect = EffectManager::GetInstance()->CreateEffect(&params, pos, true, 2, 147);
                } else {
                    effect = EffectManager::GetInstance()->CreateEffect(&params, pos, true, 2, 148);
                }
                mAreaEffects[area->mEffectIndex] = effect;
            } else {
                EffectManager *manager = EffectManager::GetInstance();
                if (!manager->GetEffect(mAreaEffects[area->mEffectIndex])) {
                    mAreaEffects[area->mEffectIndex] = 255;
                }
            }
        } else if (mAreaEffects[area->mEffectIndex] != 255) {
            EffectManager *manager = EffectManager::GetInstance();
            manager->RemoveEffect(mAreaEffects[area->mEffectIndex]);
            mAreaEffects[area->mEffectIndex] = 255;
        }
    }
}

void CMapScript::UpdateEffects(const cVecFx32 &) {
    EffectParams params;
    params.Init();
    params.mType = EffectParams::Particle;
    for (s32 i = 0; i < mEffectCount; ++i) {
        SurroundEffect *effect = &mEffects[i];
        if (GetGameData()->mFlags->Test(effect->mEnableFlag) || effect->mEnableFlag == -1) {
            cVecFx32 pos, offset;
            pos.Set(effect->mPosition.x, effect->mPosition.y, effect->mPosition.z);
            int x, y;
            NNS_G3dWorldPosToScrPos(&pos, &x, &y);
            if (x >= -80 && x <= 336 && y >= -80 && y <= 272) {
                if (effect->mHandle == -1) {
                    params.mId      = effect->mId;
                    effect->mHandle = EffectManager::GetInstance()->CreateEffect(&params, pos, true);
                }
            } else if (effect->mHandle != -1) {
                EffectManager *manager = EffectManager::GetInstance();
                manager->RemoveEffect(effect->mHandle);
                effect->mHandle = -1;
            }
        }
    }
}

void CMapScript::RemoveEffects() {
    for (s32 i = 0; i < mEffectCount; ++i) {
        SurroundEffect *effect = &mEffects[i];
        if (effect && effect->mHandle != -1) {
            EffectManager *manager = EffectManager::GetInstance();
            manager->RemoveEffect(effect->mHandle);
            effect->mHandle = -1;
        }
    }
}

static u16 sGimmickHp[] = {20, 30, 35, 40, 50, 65, 70, 85, 90, 100};

void CMapScript::LoadNpcs() {
    GameData *game             = GetGameData();
    cCharacterManager *manager = gCharacterManager;
    u8 slot                    = 0;
    for (s32 i = 0; i < mNpcCount; ++i) {
        Npc *npc = &mNpcs[i];
        switch (npc->mAttr) {
            case 1:
                slot = manager->LoadUnit(19, npc->mId, 5, NULL);
                break;
            case 2:
                slot = manager->LoadUnit(20, npc->mId, 5, NULL);
                break;
            case 3:
                if (npc->mId >= 90 && npc->mId <= 109) {
                    slot = manager->LoadUnit(21, npc->mId, 5, NULL);
                } else {
                    slot = manager->LoadUnit(npc->mId, 0, 5, NULL);
                }
                break;
        }
        if (slot == 255) {
            continue;
        }
        cVecFx32 pos;
        pos.x                 = npc->mPosition.x;
        pos.y                 = npc->mPosition.y;
        pos.z                 = npc->mPosition.z;
        cCharacter *character = gCharacterManager->GetCharacter(slot);
        character->SetPosition(pos);
        if (!strcmp(npc->mScriptName, "TREASURE")) {
            character->SetTreasure(npc->mType, npc->mTreasureId, npc->mTreasureNum, npc->mTreasureFlag);
        } else if (!strcmp(npc->mScriptName, "GIMMICK")) {
            character->SetGimmick(npc->mType);
        } else {
            strcpy(character->mScriptFile, npc->mScriptName);
        }
        character->SetFlag(cCharacter::FLAG_IMMOVABLE);
        u16 angle = 0;
        switch (npc->mRotation) {
            case 0:
                angle = 0xE000;
                break;
            case 1:
                angle = 0x2000;
                break;
            case 2:
                angle = 0x6000;
                break;
            case 3:
                angle = 0xA000;
                break;
        }
        character->SetDirection(angle);
        if (game->mMapType >= GameData::MAP_TOWER_LOW && game->mMapType <= GameData::MAP_TOWER_HIGH) {
            switch (game->mGimmick) {
                case 5:
                    if (npc->mId == 83) {
                        s32 tier = (game->mFloor - 1) / 5;
                        if (tier < 0) {
                            tier = 0;
                        } else if (tier > 9) {
                            tier = 9;
                        }
                        u16 hp = sGimmickHp[tier];
                        character->mStats.SetMaxHp(hp, character->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY);
                        character->mStats.SetHp(hp);
                    }
                    break;
                case 4:
                    if (npc->mId == 70 && game->IsGimmickCleared()) {
                        character->PlayMotion(14, FX32_ONE);
                        character->SetFlag(cCharacter::FLAG_FIX_MOTION);
                    }
                    break;
                case 6:
                    if (npc->mId == 71) {
                        for (u32 j = 0; j < game->mGimmickData[0]; ++j) {
                            u32 area = game->mGimmickData[j + 1];
                            if (area == game->mDungeonNo) {
                                if (game->mFlags->Test(GameData::FLAG_SWITCHES + j)) {
                                    character->PlayMotion(15, FX32_ONE);
                                    character->SetFlag(cCharacter::FLAG_FIX_MOTION);
                                }
                                break;
                            }
                        }
                    }
                    break;
                case 7:
                    if (npc->mId >= 72 && npc->mId <= 74 && game->mGimmickData[1] > npc->mId - 72) {
                        character->PlayMotion(15, FX32_ONE);
                        character->SetFlag(cCharacter::FLAG_FIX_MOTION);
                    }
                    break;
            }
        }
    }
}

void CMapScript::SpawnEnemies() {
    if (GetGameData()->mFlags->Test(GameData::FLAG_NO_SPAWNS) ||
        GetGameData()->mFlags->Test(GameData::FLAG_NO_INITIAL_SPAWNS) || !mSpawnPositionCount) {
        return;
    }
    u8 *positions = new(2, NULL, 0) u8[mSpawnPositionCount];
    this->ShufflePositions(positions, mSpawnPositionCount);
    for (s32 i = 0; i < mSpawnCount; ++i) {
        u8 index         = RandomRangeInclusive(0, mEnemyCount - 1);
        u16 enemy        = mEnemies[index];
        Network *network = Network::GetInstance();
        network->SendSpawn(i, positions[i], enemy);
        ++mSpawned;
    }
    if (positions) {
        delete[] positions;
    }
}

void CMapScript::RespawnEnemy() {
    if (!GetGameData()->mFlags->Test(GameData::FLAG_NO_SPAWNS) && mSpawnPositionCount) {
        u8 *positions = new(2, NULL, 0) u8[mSpawnPositionCount];
        this->ShufflePositions(positions, mSpawnPositionCount);
        for (u8 slot = 0; slot < 13; ++slot) {
            if (gCharacterManager->GetCharacter(slot)) {
                continue;
            }
            for (s32 i = 0; i < mSpawnPositionCount; ++i) {
                if (mLastSpawnPosition != 255 && mLastSpawnPosition == positions[i]) {
                    continue;
                }
                s8 type   = GetGameData()->mMapType;
                s8 number = GetGameData()->mMapNo;
                u8 count  = mEnemyCount;
                if (type == 8) {
                    if (number == 1 || number == 2 || number == 4 || number == 5 || number == 6) {
                        --count;
                    }
                } else if (type == 12) {
                    if (number == 0 || number == 1 || number == 2 || number == 3) {
                        --count;
                    }
                } else if (type == 13) {
                    if (number == 4 || number == 7 || number == 11 || number == 13) {
                        --count;
                    }
                }
                u8 index         = RandomRangeInclusive(0, count - 1);
                u16 enemy        = mEnemies[index];
                Network *network = Network::GetInstance();
                network->SendSpawn(0, positions[i], enemy);
                mLastSpawnPosition = positions[i];
                ++mSpawned;
                break;
            }
            break;
        }
        if (positions) {
            delete[] positions;
        }
    }
}

void CMapScript::SummonEnemies(u32 count) {
    if (GetGameData()->mFlags->Test(GameData::FLAG_NO_SUMMONS) || !mSummonPositionCount) {
        return;
    }
    u8 *positions = new(2, NULL, 0) u8[mSummonPositionCount];
    this->ShufflePositions(positions, mSummonPositionCount);
    for (u32 i = 0; i < count; ++i) {
        u8 index         = RandomRangeInclusive(0, mSummonEnemyCount - 1);
        u16 enemy        = mSummonEnemies[index];
        Network *network = Network::GetInstance();
        network->SendSummon(i, positions[i], enemy);
        ++mSummoned;
    }
    if (positions) {
        delete[] positions;
    }
}

void CMapScript::SpawnEnemy(u8 position, u8 enemy) {
    cCharacterManager &manager = *gCharacterManager;
    u8 slot                    = manager.LoadUnit(19, enemy, 5, NULL);
    if (slot != 255) {
        cCharacter *character = manager.GetCharacter(slot);
        cVecFx32 pos;
        pos.x = mSpawnPositions[position].x;
        pos.y = mSpawnPositions[position].y;
        pos.z = mSpawnPositions[position].z;
        character->SetPosition(pos);
        character->SetAlpha(0);
        character->SetFlag(cCharacter::FLAG_NO_CHARACTER_COLLISION);
        character->mStats.mSettings.mBits.mAppearing = 1;
        manager.ActivateEnemy(slot);
    }
}

void CMapScript::SpawnSummon(u8 position, u8 enemy) {
    cCharacterManager &manager = *gCharacterManager;
    u8 slot                    = manager.LoadUnit(19, enemy, 5, NULL);
    if (slot != 255) {
        cCharacter *character = manager.GetCharacter(slot);
        cVecFx32 pos;
        pos.x = mSummonPositions[position].x;
        pos.y = mSummonPositions[position].y;
        pos.z = mSummonPositions[position].z;
        character->SetPosition(pos);
        character->SetAlpha(0);
        character->SetFlag(cCharacter::FLAG_NO_CHARACTER_COLLISION);
        character->mStats.mSettings.mBits.mAppearing = 1;
        character->mStats.mSettings.mBits.mSummoned  = 1;
        manager.ActivateEnemy(slot);
        EffectParams params;
        params.Init();
        cVecFx32 offset(0, 0, 0);
        params.mId             = 60;
        params.mDepthOffset    = FX32_CONST(0.6);
        params.mFlags          = 0x1000;
        u8 id                  = character->GetId();
        EffectManager *effects = EffectManager::GetInstance();
        effects->AttachEffect(&params, id, offset, false);
    }
}

void CMapScript::ShufflePositions(u8 *positions, s32 count) {
    u8 swaps;
    if (count == 2) {
        swaps = RandomRangeInclusive(0, 1);
    } else {
        swaps = 30;
    }
    for (s32 i = 0; i < count; ++i) {
        positions[i] = i;
    }
    for (s32 i = 0; i < swaps; ++i) {
        u8 first  = RandomRangeInclusive(0, count - 1);
        u8 second = RandomRangeInclusive(0, count - 1);
        if (first == second) {
            ++second;
            if (second > count - 1) {
                second = 0;
            }
        }
        u8 tmp            = positions[first];
        positions[first]  = positions[second];
        positions[second] = tmp;
    }
}
