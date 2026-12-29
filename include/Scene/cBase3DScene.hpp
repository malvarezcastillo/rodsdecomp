#pragma once

#include "Scene/cBaseScene.hpp"

struct Scene3DSettings {
    /* 000 */ u8 mUnk_00[0x178];
    /* 178 */ u16 mClearColor;
    /* 17A */ u8 mClearAlpha;
    /* 17B */ u8 mClearPolygonId;
    /* 17C */ u16 mClearDepth;
    /* 180 */ BOOL mClearFog;
    /* 184 */
};

extern const Scene3DSettings data_020b4580;

class cBase3DScene : public cBaseScene {
public:
    /* 1D0 */ GXRgb mLightColors[4];
    /* 1D8 */

    cBase3DScene();
    virtual ~cBase3DScene();

    virtual void UpdateTasks();
    virtual void vfunc_50();
    virtual void vfunc_58();

    void InitTextureHeaps(u32 count, const u32 *sizes, const u32 *blockCounts);
    void InitPaletteHeaps(u32 count, const u32 *sizes, const u32 *blockCounts);
    void SetTextureHeap(u32 index);
    GXRgb GetLightColor(u32 index) const;
    static cBase3DScene *GetCurrent();
    void ApplySettings(const Scene3DSettings *settings);
};
