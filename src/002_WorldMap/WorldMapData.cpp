#include "002_WorldMap/WorldMapData.hpp"
#include "Script/CommonScript.hpp"
#include "System/Memory.hpp"
#include <string.h>

static WorldMapData *sWorldMapData;

WorldMapData::WorldMapData() :
    mFunction(),
    mDistance(0),
    mVoxy(0),
    mAngleX(0),
    mScrollRect(),
    mScrollSpeed(0),
    mMoveSpeed(0),
    mBackSpeed(0),
    mWait(0),
    mMinRange(0),
    mUpperRect(),
    mUpperSize(),
    mLowerRect(),
    mLowerSize() {}

WorldMapData::~WorldMapData() {}

void WorldMapData::Create() {
    if (!sWorldMapData) {
        sWorldMapData = new(0, NULL, 0) WorldMapData();
    }
}

void WorldMapData::Destroy() {
    if (sWorldMapData) {
        delete sWorldMapData;
        sWorldMapData = NULL;
    }
}

WorldMapData *WorldMapData::GetInstance() {
    return sWorldMapData;
}

static inline int RoundCoordinate(fx32 value) {
    return (int) ((value & FX32_SIGN_MASK ? value - FX32_ONE / 2 : value + FX32_ONE / 2) / (float) FX32_ONE);
}

void WorldMapData::Load(const char *file) {
    Unload();
    mLua.Open();
    lua_settop(mLua.mState, 0);
    CommonScript::GetInstance()->Register(&mLua);
    mLua.RunFile(file);
    const char *format = "%s%s%s";
    const char *table  = "WorldMapData";
    const char *camera = "Camera";
    const char *scroll = "Scroll";
    const char *upper  = "RectUp";
    const char *lower  = "RectDn";
    const char *points = "MapPoint";
    mDistance          = mLua.GetFixedField(format, table, camera, "Dist");
    mVoxy              = (mLua.GetIntField(format, table, camera, "Voxy") << 16) / 360;
    mAngleX            = (mLua.GetIntField(format, table, camera, "AngleX") << 16) / 360;
    fx32 top           = mLua.GetFixedField(format, table, scroll, "RectUp");
    mScrollRect[0]     = top;
    fx32 bottom        = mLua.GetFixedField(format, table, scroll, "RectDn");
    mScrollRect[1]     = bottom;
    fx32 left          = mLua.GetFixedField(format, table, scroll, "RectLt");
    mScrollRect[2]     = left;
    fx32 right         = mLua.GetFixedField(format, table, scroll, "RectRt");
    mScrollRect[3]     = right;
    mScrollSpeed       = mLua.GetFixedField(format, table, scroll, "ScrollSpeed");
    mMoveSpeed         = mLua.GetFixedField(format, table, scroll, "MoveSpeed");
    mBackSpeed         = mLua.GetFixedField(format, table, scroll, "BackSpeed");
    mWait              = mLua.GetFixedField(format, table, scroll, "Wait");
    mMinRange          = mLua.GetFixedField(format, table, scroll, "MinRange");
    mPointRange        = mLua.GetFixedField(format, table, scroll, "MptRange");
    mUpperRect[0]      = mLua.GetIntField(format, table, upper, "Up");
    mUpperRect[1]      = mLua.GetIntField(format, table, upper, "Dn");
    mUpperRect[2]      = mLua.GetIntField(format, table, upper, "Lt");
    mUpperRect[3]      = mLua.GetIntField(format, table, upper, "Rt");
    mLowerRect[0]      = mLua.GetFixedField(format, table, lower, "Up");
    mLowerRect[1]      = mLua.GetFixedField(format, table, lower, "Dn");
    mLowerRect[2]      = mLua.GetFixedField(format, table, lower, "Lt");
    mLowerRect[3]      = mLua.GetFixedField(format, table, lower, "Rt");
    format             = "%s%s%d%s";
    mPointCount        = mLua.GetIntField("%s%s", table, "MapPointNum");
    for (u32 i = 0; i < mPointCount; ++i) {

        int index              = i + 1;
        mPoints[i].mIndex      = mLua.GetIntField(format, table, points, index, "Index");
        mPoints[i].mPosition.x = mLua.GetFixedField(format, table, points, index, "X");
        mPoints[i].mPosition.y = mLua.GetFixedField(format, table, points, index, "Y");
        mPoints[i].mPosition.z = mLua.GetFixedField(format, table, points, index, "Z");
    }
    mUpperSize[0] = mUpperRect[3] - mUpperRect[2];
    mUpperSize[1] = mUpperRect[1] - mUpperRect[0];
    mLowerSize[0] = mLowerRect[3] - mLowerRect[2];
    mLowerSize[1] = mLowerRect[1] - mLowerRect[0];
    for (u32 i = 0; i < mPointCount; ++i) {

        fx32 x = mPoints[i].mPosition.x;
        x -= mLowerRect[2];
        fx32 w        = mUpperSize[0] << FX32_SHIFT;
        mPoints[i].mX = mUpperRect[2] + RoundCoordinate(FX_Div(FX_MulInline(x, w), mLowerSize[0]));
        fx32 z        = mPoints[i].mPosition.z;
        z -= mLowerRect[0];
        fx32 h        = mUpperSize[1] << FX32_SHIFT;
        mPoints[i].mY = mUpperRect[0] + RoundCoordinate(FX_Div(FX_MulInline(z, h), mLowerSize[1]));
    }
}

void WorldMapData::Unload() {
    Reset();
    mLua.Close();
}

void WorldMapData::CallPoint(int index) {
    int number = 0;
    for (u32 i = 0; i < mPointCount; ++i) {
        if (index == mPoints[i].mIndex) {
            number = i + 1;
            break;
        }
    }
    strcpy(mFunction, mLua.GetStringField("%s%s%d%s", "WorldMapData", "MapPoint", number, "Func"));
    mLua.Call(2, mFunction, NULL);
    mUnk_BC = mLua.GetInt(mLua.GetCount());
    mUnk_B8 = mLua.GetInt(mLua.GetCount() - 1);
    lua_pop(mLua.mState, 2);
}

bool WorldMapData::HasPoint(int index) {
    bool found = false;
    for (u32 i = 0; i < mPointCount; ++i) {
        if (index == mPoints[i].mIndex) {
            found = true;
            break;
        }
    }
    return found;
}

cVecFx32 WorldMapData::GetPosition(int index) {
    cVecFx32 position(0, 0, 0);
    for (u32 i = 0; i < mPointCount; ++i) {
        if (index == mPoints[i].mIndex) {
            position = mPoints[i].mPosition;
            break;
        }
    }
    return position;
}

fx32 WorldMapData::GetX(int index) {
    fx32 result = 0;
    for (u32 i = 0; i < mPointCount; ++i) {
        if (index == mPoints[i].mIndex) {
            result = mPoints[i].mPosition.x;
            break;
        }
    }
    return result;
}

fx32 WorldMapData::GetZ(int index) {
    fx32 result = 0;
    for (u32 i = 0; i < mPointCount; ++i) {
        if (index == mPoints[i].mIndex) {
            result = mPoints[i].mPosition.z;
            break;
        }
    }
    return result;
}

s16 WorldMapData::GetScreenX(int index) {
    s16 result = 0;
    for (u32 i = 0; i < mPointCount; ++i) {
        if (index == mPoints[i].mIndex) {
            result = mPoints[i].mX;
            break;
        }
    }
    return result;
}

s16 WorldMapData::GetScreenY(int index) {
    s16 result = 0;
    for (u32 i = 0; i < mPointCount; ++i) {
        if (index == mPoints[i].mIndex) {
            result = mPoints[i].mY;
            break;
        }
    }
    return result;
}

void WorldMapData::Reset() {
    cVecFx32 zero(0, 0, 0);
    MI_CpuFill8(mFunction, 0, sizeof(mFunction));
    mDistance    = 0;
    mVoxy        = 0;
    mAngleX      = 0;
    mScrollSpeed = 0;
    mMoveSpeed   = 0;
    mBackSpeed   = 0;
    mWait        = 0;
    mMinRange    = 0;
    for (u32 i = 0; i < 4; i++) {
        mScrollRect[i] = 0;
        mUpperRect[i]  = 0;
        mLowerRect[i]  = 0;
    }
    for (u32 i = 0; i < 2; ++i) {
        mUpperSize[i] = 0;
        mLowerSize[i] = 0;
    }
    for (u32 i = 0; i < 31; ++i) {
        mPoints[i].mPosition = zero;
        mPoints[i].mX        = 0;
        mPoints[i].mY        = 0;
    }
}
