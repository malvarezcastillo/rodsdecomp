#include "Scene/cBase3DScene.hpp"
#include "Graphics/Renderer.hpp"
#include "Graphics/cTexVrm.hpp"

#include <nnsys/g3d.h>

static const GXLightId sLights[] = {GX_LIGHTID_0, GX_LIGHTID_1, GX_LIGHTID_2, GX_LIGHTID_3};

void cBase3DScene::InitScene() {
    cBaseScene::InitScene();
    NNS_G3dInit();
    G2_SetBG0Priority(3);
    G3X_SetHOffset(0);
    NNS_G3dGlbSetViewPort(0, 0, 255, 191);
}

void cBase3DScene::UpdateTasks() {
    cBaseScene::UpdateTasks();
}

void cBase3DScene::SwapBuffers() {
    G3_SwapBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_Z);
}

// A zero-sized heap takes all remaining space in the current bank.
struct HeapBuilder {
    cTexVrmMngr *manager;

    void Add(u32 index, u32 size, u32 blockCount, u32 &available) {
        if (!size) {
            size = available;
        }
        manager->InitHeap(index, size, blockCount);
        available -= size;
    }
};

void cBase3DScene::InitTextureHeaps(u32 count, const u32 *sizes, const u32 *blockCounts) {
    u32 available       = GX_GetSizeOfTex();
    HeapBuilder builder = {cTexPixVrmMngr::GetInstance()};
    builder.manager->Init(available, count);
    for (u32 i = 0; i < count; ++i) {
        builder.Add(i, sizes[i], blockCounts[i], available);
    }
}

void cBase3DScene::InitPaletteHeaps(u32 count, const u32 *sizes, const u32 *blockCounts) {
    u32 available       = GX_GetSizeOfTexPltt();
    HeapBuilder builder = {cTexPltVrmMngr::GetInstance()};
    builder.manager->Init(available, count);
    for (u32 i = 0; i < count; ++i) {
        builder.Add(i, sizes[i], blockCounts[i], available);
    }
}

void cBase3DScene::SetTextureHeap(u32 index) {
    cTexPixVrmMngr::GetInstance()->SetCurrentHeap(index);
    cTexPltVrmMngr::GetInstance()->SetCurrentHeap(index);
}

void cBase3DScene::ApplySettings(const Scene3DSettings *settings) {
    Renderer *display = Renderer::GetInstance();
    display->SetProjection();
    VecFx32 origin = {0, 0, 0};
    display->LookAtScene(origin);
    for (int i = 0; i < 4; i++) {
        GXLightId id       = sLights[i];
        const VecFx16 &dir = settings->mLights[i].mDirection;
        NNS_G3dGlbLightVector(id, dir.x, dir.y, dir.z);
        NNS_G3dGlbLightColor(id, settings->mLights[i].mColor);
        mLightColors[i] = settings->mLights[i].mColor;
    }
    G3_Shininess((const u32 *) settings->mShininess);
    G3X_SetShading(settings->mShading);
    G3X_SetToonTable(settings->mToonTable);
    G3X_SetFog(TRUE, settings->mFogMode, settings->mFogSlope, settings->mFogOffset);
    G3X_SetFogColor(settings->mFogColor, settings->mFogAlpha);
    G3X_SetFogTable(settings->mFogTable);
    G3X_AlphaTest(settings->mAlphaTest, settings->mAlphaRef);
    G3X_AlphaBlend(settings->mAlphaBlend);
    G3X_EdgeMarking(settings->mEdgeMarking);
    G3X_SetEdgeColorTable(settings->mEdgeColors);
    G3X_AntiAlias(settings->mAntiAlias);
    G3X_SetDisp1DotDepth(settings->mDotDepth);
    G3X_SetClearColor(settings->mClearColor, settings->mClearAlpha, settings->mClearDepth, settings->mClearPolygonId,
                      settings->mClearFog);
}

GXRgb cBase3DScene::GetLightColor(u32 index) const {
    return mLightColors[index];
}

cBase3DScene::cBase3DScene() {
    for (int i = 0; i < 4; i++) {
        mLightColors[i] = GX_RGB(31, 31, 31);
    }
}

cBase3DScene::~cBase3DScene() {}

cBase3DScene *cBase3DScene::GetCurrent() {
    cBaseScene *scene = cBaseScene::GetCurrent();
    if (scene) {
        return dynamic_cast<cBase3DScene *>(scene);
    }
    return NULL;
}
