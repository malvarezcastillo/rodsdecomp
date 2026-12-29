#pragma once

#include "Graphics/CellRenderer.hpp"
#include "Graphics/cDisplayObject.hpp"

class DisplayList {
public:
    /* 000 */ MtxFx44 mProjection;
    /* 040 */ CellRenderer mRenderer;
    /* 0DC */ CellSurface mSurface;
    /* 124 */ s32 mPolygonIndex;
    /* 128 */ s32 mFirstPolygon;
    /* 12C */ s32 mPolygonCount;
    /* 130 */ cDisplayObject *mHeads[3];
    /* 13C */ cDisplayObject **mTailLinks[3];
    /* 148 */ cDisplayObject *mTranslucent;
    /* 14C */ int mCurrentType;
    /* 150 */

    DisplayList();
    void SetPolygonRange(s32 first, s32 count);
    s32 NextPolygon();
    void Clear();
    void Add(cDisplayObject *object);
    void Begin(int type);
    void End(int type);
    void DrawObject(cDisplayObject *object);
    void Draw();
};

class Renderer : public DisplayList {
public:
    /* 150 */ fx32 mDistance;
    /* 154 */ fx32 mCameraDistance;
    /* 158 */ u16 mFov;
    /* 15A */ u16 mPitch;
    /* 15C */ u16 mYaw;
    /* 160 */

    Renderer();
    static Renderer *GetInstance();
    static void DestroyInstance();
    void SetFieldOfView(u16 angle);
    void SetDistance(fx32 distance);
    void SetPitch(u16 angle);
    VecFx32 GetSceneCameraPosition(const VecFx32 &target) const;
    void SetProjection();
    void LookAtScene(const VecFx32 &target);
    void LookAt(const VecFx32 &target);
    VecFx32 GetCameraPosition(const VecFx32 &target) const;
};
