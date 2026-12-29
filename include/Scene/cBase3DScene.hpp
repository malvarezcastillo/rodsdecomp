#pragma once

#include "Scene/cBaseScene.hpp"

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
};
