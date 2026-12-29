#include "Scene/cBaseScene.hpp"
#include "Graphics/FadeManager.hpp"
#include "System/Random.hpp"

static cBaseScene *sCurrent;

void cBaseScene::SetVramBanks() {
    GX_SetBankForBG(GX_VRAM_BG_64_E);
    GX_SetBankForSubBG(GX_VRAM_SUB_BG_32_H);
    GX_SetBankForOBJ(GX_VRAM_OBJ_16_G);
    GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_16_I);
    GX_SetBankForTex(GX_VRAM_TEX_0123_ABCD);
    GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_0_F);
}

void cBaseScene::SetGraphicsPower() {
    GX_SetPower(GX_POWER_ALL);
}

void cBaseScene::vfunc_40() {
    GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);
}

void cBaseScene::SetGraphicsMode() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
    G2_SetBG0Priority(2);
    G2_BlendNone();
}

void cBaseScene::vfunc_48() {}

void cBaseScene::InitGraphics() {
    DisableVramBanks();
    this->SetVramBanks();
    this->SetGraphicsPower();
    GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
    this->SetGraphicsMode();
    this->vfunc_48();
}

void cBaseScene::vfunc_50() {}
void cBaseScene::vfunc_54() {}

int cBaseScene::vfunc_10() {
    this->MakeCurrent();
    this->InitGraphics();
    this->vfunc_50();
    this->vfunc_54();
    FadeManager::GetInstance()->FadeIn(true, true, 8);
    return 0;
}

int cBaseScene::vfunc_1C() {
    FadeManager::GetInstance()->FadeOut(true, true, false, 8);
    return 0;
}

void cBaseScene::UpdateTasks() {
    cNitroBase::UpdateTasks();
}

cBaseScene::cBaseScene() :
    mMainBgPalette(true),
    mSubBgPalette(false),
    mMainObjPalette(true),
    mSubObjPalette(false) {
    MATH_InitRand32(&mRandom, GetRandomSeed());
    mMainBgPalette.Init(0);
    mSubBgPalette.Init(0);
    mMainObjPalette.Init(1);
    mSubObjPalette.Init(1);
}

cBaseScene::~cBaseScene() {}

void cBaseScene::MakeCurrent() {
    sCurrent = this;
}

cBaseScene *cBaseScene::GetCurrent() {
    return sCurrent;
}
