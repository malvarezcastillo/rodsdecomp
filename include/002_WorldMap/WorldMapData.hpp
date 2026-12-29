#pragma once

#include "Graphics/cVecFx32.hpp"
#include "Script/LuaScript.hpp"

class WorldMapData {
public:
    struct Point {
        /* 00 */ u16 mIndex;
        /* 04 */ cVecFx32 mPosition;
        /* 14 */ s16 mX;
        /* 16 */ s16 mY;
        /* 18 */
    };

    /* 000 */ LuaScript mLua;
    /* 068 */ char mFunction[32];
    /* 088 */ fx32 mDistance;
    /* 08C */ u16 mVoxy;
    /* 08E */ u16 mAngleX;
    /* 090 */ fx32 mScrollRect[4];
    /* 0A0 */ fx32 mScrollSpeed;
    /* 0A4 */ fx32 mMoveSpeed;
    /* 0A8 */ fx32 mBackSpeed;
    /* 0AC */ fx32 mWait;
    /* 0B0 */ fx32 mMinRange;
    /* 0B4 */ fx32 mPointRange;
    /* 0B8 */ s32 mMapType;
    /* 0BC */ s32 mMapNo;
    /* 0C0 */ u16 mPointCount;
    /* 0C4 */ Point mPoints[31];
    /* 3AC */ s16 mUpperRect[4];
    /* 3B4 */ s16 mUpperSize[2];
    /* 3B8 */ fx32 mLowerRect[4];
    /* 3C8 */ fx32 mLowerSize[2];
    /* 3D0 */

    WorldMapData();
    ~WorldMapData();
    static void Create();
    static void Destroy();
    static WorldMapData *GetInstance();
    void Load(const char *file);
    void Unload();
    void CallPoint(int index);
    bool HasPoint(int index);
    cVecFx32 GetPosition(int index);
    fx32 GetX(int index);
    fx32 GetZ(int index);
    s16 GetScreenX(int index);
    s16 GetScreenY(int index);
    void Reset();
};

static inline int RoundCoordinate(fx32 value) {
    return (int) ((value & FX32_SIGN_MASK ? value - FX32_ONE / 2 : value + FX32_ONE / 2) / (float) FX32_ONE);
}
