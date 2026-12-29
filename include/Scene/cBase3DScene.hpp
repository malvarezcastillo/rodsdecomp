#pragma once

#include "Scene/cBaseScene.hpp"

struct Scene3DSettings {
    struct Light {
        /* 00 */ VecFx16 mDirection;
        /* 06 */ GXRgb mColor;
        /* 08 */
    };

    /* 000 */ u32 mUnk_00[14];
    /* 038 */ Light mLights[4];
    /* 058 */ u8 mShininess[128];
    /* 0D8 */ GXShading mShading;
    /* 0DC */ GXRgb mToonTable[32];
    struct {
        /* 11C */ GXRgb mFogColor;
        /* 11E */ u8 mFogAlpha;
        /* 120 */ u16 mFogOffset;
        /* 124 */ GXFogSlope mFogSlope;
        /* 128 */ GXFogBlend mFogMode;
        /* 12C */ u32 mFogTable[8];
    };
    struct {
        /* 14C */ BOOL mAlphaTest;
        /* 150 */ u8 mAlphaRef;
        /* 154 */ BOOL mAlphaBlend;
        /* 158 */ u32 mUnk_158;
    };
    /* 15C */ BOOL mEdgeMarking;
    /* 160 */ GXRgb mEdgeColors[8];
    /* 170 */ BOOL mAntiAlias;
    /* 174 */ fx32 mDotDepth;
    struct {
        /* 178 */ GXRgb mClearColor;
        /* 17A */ u8 mClearAlpha;
        /* 17B */ u8 mClearPolygonId;
        /* 17C */ u16 mClearDepth;
        /* 180 */ BOOL mClearFog;
    };
    /* 184 */
};

extern const Scene3DSettings gScene3DSettings[2];

class cBase3DScene : public cBaseScene {
public:
    /* 1D0 */ GXRgb mLightColors[4];
    /* 1D8 */

    cBase3DScene();
    virtual ~cBase3DScene();

    virtual void UpdateTasks();
    virtual void InitScene();
    virtual void SwapBuffers();

    void InitTextureHeaps(u32 count, const u32 *sizes, const u32 *blockCounts);
    void InitPaletteHeaps(u32 count, const u32 *sizes, const u32 *blockCounts);
    void SetTextureHeap(u32 index);
    GXRgb GetLightColor(u32 index) const;
    static cBase3DScene *GetCurrent();
    void ApplySettings(const Scene3DSettings *settings);
};
