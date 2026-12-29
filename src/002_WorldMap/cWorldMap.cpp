#include "002_WorldMap/WorldMapData.hpp"
#include "Character/cCharacterManager.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/Renderer.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Graphics/cModel.hpp"
#include "Graphics/cTexVrm.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Scene/cBase3DScene.hpp"
#include "Script/CFlag.hpp"
#include "Sound/SoundManager.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/Touch.hpp"
#include "System/cTaskID.hpp"
#include "System/cTaskManager.hpp"
#include "Text/CFontManager.hpp"

#include <nnsys/g2d/g2d_CellTransferManager.h>
#include <stdio.h>
#include <string.h>

extern u8 gMapCategories[];

class cWorldMap : public cBase3DScene {
public:
    enum State {
        Init,
        Idle,
        Scrolling,
        Scrolled,
        Returning,
        WaitToMove,
        Moving,
        WaitToPan,
        Panning
    };

    /* 01D8 */ u8 mUnk_1D8[0xF40];
    /* 1118 */ cModel *mModels;
    /* 111C */ cNtrBgScrVrmBlk mSubBg0;
    /* 1148 */ cNtrBgChrVrmBlk mSubChars;
    /* 116C */ cNtrPltRamBlk mSubPalette;
    /* 118C */ MenuOam mMainOam;
    /* 1794 */ MenuOam mSubOam;
    /* 1D9C */ cNtrObjChrVrmBlk mMainObjChars;
    /* 1DC0 */ cNtrObjChrVrmBlk mSubObjChars;
    /* 1DE4 */ cNtrPltRamBlk mMainObjPltt;
    /* 1E04 */ cNtrPltRamBlk mSubObjPltt;
    /* 1E24 */ MenuCells mMainCells;
    /* 1E3C */ MenuCells mSubCells;
    /* 1E54 */ MenuAnimations mMainAnim;
    /* 1E6C */ MenuAnimations mSubAnim;
    /* 1E84 */ cG2DCellAnim mSubPlayer;
    /* 1EF0 */ cG2DCellAnim mMainPlayer;
    /* 1F5C */ cG2DCellAnim mSubMarker;
    /* 1FC8 */ cG2DCellAnim mMainMarker;
    /* 2034 */ cMessage mMessage;
    /* 205C */ cBuffer mMessageBuffer;
    /* 2068 */ cNtrObjChrVrmBlk mTextChars;
    /* 208C */ cNtrPltRamBlk mTextPalette;
    /* 20AC */ u8 mText[9 * 8 * 32];
    /* 29AC */ State mState;
    /* 29B0 */ cVecFx32 mCamera;
    /* 29C0 */ s16 mUpper[32][2];
    /* 2A40 */ s16 mLower[33][2];
    /* 2AC4 */ s16 mUpperOrigin[2];
    /* 2AC8 */ s16 mUpperSize[2];
    /* 2ACC */ fx32 mLowerOrigin[2];
    /* 2AD4 */ fx32 mLowerSize[2];
    /* 2ADC */ MenuTouch mTouch;
    /* 2AE8 */ bool mTouchingPoint;
    /* 2AE9 */ bool mConfirm;
    /* 2AEC */ s32 mCurrent;
    /* 2AF0 */ s32 mDestination;
    /* 2AF4 */ s32 mHighlight;
    /* 2AF8 */ s32 mPanFrom;
    /* 2AFC */ cVecFx32 mPosition;
    /* 2B0C */ fx32 mDuration;
    /* 2B10 */ fx32 mElapsed;
    /* 2B14 */ s32 mFlag;
    /* 2B18 */

    cWorldMap();
    virtual ~cWorldMap();
    virtual void WaitVBlank(int count);
    virtual int vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual int vfunc_1C();
    virtual void SetVramBanks() {}
    virtual void SetGraphicsPower() {}
    virtual void vfunc_40() {}
    virtual void SetGraphicsMode() {}
    virtual void vfunc_48() {}
    virtual void InitGraphics();
    virtual void vfunc_50();
    virtual void vfunc_54();

    void LoadBackground();
    void LoadObjects();
    void LoadModels();
    void FreeModels();
    void func_ov002_0214ce4c();
    void HandleTouch();
    void UpdateMovement();
    void ProjectPoints();
    void DrawUpper();
    void DrawLower();
    void SetCamera(cVecFx32 position);
    void LoadPoints();
    int GetUpperSequence(int index);
    int GetLowerSequence(int index);
    void EnterField();
    void DrawMessage(void *tiles, u16 stride, cMessage *message, bool single, u16 x, u16 y, int font, u8 spacing);
    void DrawMessage(void *tiles, u16 stride, cMessage *message, u16 x, u16 y, int font, u8 spacing);
    u16 DrawString(void *tiles, u16 stride, const char *text, u16 x, u16 y, int font, u8 spacing);
};

static const u32 sTextureSizes[]  = {0};
static const u32 sPaletteSizes[]  = {0};
static const u32 sPaletteBlocks[] = {64};
static const u32 sTextureBlocks[] = {64};
static int sUpperSequences[5][2]  = {{2, 7}, {0, 5}, {3, 8}, {4, 9}, {1, 6}};
static int sLowerSequences[5][2]  = {{4, 9}, {2, 7}, {5, 10}, {6, 11}, {3, 8}};
static int sMapMessages[31]       = {0,  1,  2,  3,  4,  5,  8,  10, 12, 14, 16, 19, 20, 21, 22, 23,
                                     27, 30, 31, 35, 49, 39, 38, 40, 41, 42, 43, 44, 45, 46, 47};

cWorldMap::cWorldMap() :
    mModels(NULL),
    mMessage(24 * GetGameData()->GetTextCapacityMultiplier()),
    mMessageBuffer(0),
    mText(),
    mState(Init),
    mUpper(),
    mLower(),
    mUpperOrigin(),
    mUpperSize(),
    mLowerOrigin(),
    mLowerSize(),
    mTouchingPoint(false),
    mConfirm(false),
    mCurrent(0),
    mDestination(0),
    mHighlight(0),
    mPanFrom(0),
    mDuration(0),
    mElapsed(0),
    mFlag(0) {}

cWorldMap::~cWorldMap() {}

int cWorldMap::vfunc_10() {
    MakeCurrent();
    InitGraphics();
    vfunc_50();
    vfunc_54();
    vfunc_18();
    G3_SwapBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_Z);
    FadeManager::GetInstance()->FadeIn(true, true, 8);
    return 0;
}

void cWorldMap::InitGraphics() {
    GX_SetPower(GX_POWER_ALL);
    DisableVramBanks();
    GX_SetBankForSubBG(GX_VRAM_SUB_BG_128_C);
    GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_16_I);
    GX_SetBankForBG(GX_VRAM_BG_NONE);
    GX_SetBankForOBJ(GX_VRAM_OBJ_16_G);
    GX_SetBankForTex(GX_VRAM_TEX_012_ABD);
    GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_01234_EF);
    GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
    GXS_SetGraphicsMode(GX_BGMODE_0);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    G2S_BlendNone();
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_256, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                      GX_BG_EXTPLTT_01);
    G2S_SetBG0Offset(0, 0);
    G2S_SetBG0Priority(3);
    G2S_BG0Mosaic(FALSE);
    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x2000, GX_BG_CHARBASE_0x10000);
    G2S_SetBG3Offset(0, 0);
    G2S_SetBG3Priority(0);
    G2S_BG3Mosaic(FALSE);

    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    G2_BlendNone();
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000);
    G2_SetBG3Offset(0, 0);
    G2_SetBG3Priority(0);
    G2_BG3Mosaic(FALSE);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
}

void cWorldMap::vfunc_50() {
    cBase3DScene::vfunc_50();
    Renderer::GetInstance();
    cTexPixVrmMngr::GetInstance();
    cTexPltVrmMngr::GetInstance();
    InitTextureHeaps(1, sTextureSizes, sTextureBlocks);
    InitPaletteHeaps(1, sPaletteSizes, sPaletteBlocks);
    SetTextureHeap(0);
    mMainBg.Init(GX_VRAM_BG_NONE, GX_BGMODE_0, true);
    mMainObj.Init(GX_VRAM_OBJ_16_G, GX_OBJVRAMMODE_CHAR_1D_32K);
    mSubBg.Init(GX_VRAM_SUB_BG_128_C, GX_BGMODE_0);
    mSubObj.Init(GX_VRAM_SUB_OBJ_16_I, GX_OBJVRAMMODE_CHAR_1D_32K);
    Renderer::GetInstance()->SetPolygonRange(2, 62);

    LoadPoints();
    mTouchingPoint = false;
    mConfirm       = false;
    mCurrent       = GetGameData()->mUnk_3C;
    mDestination   = mCurrent;
    mHighlight     = mCurrent;
    SetCamera(WorldMapData::GetInstance()->GetPosition(mCurrent));
    mPosition = WorldMapData::GetInstance()->GetPosition(mCurrent);
    mDuration = 0;
    mElapsed  = 0;
    u16 fov   = WorldMapData::GetInstance()->mVoxy;
    Renderer::GetInstance()->SetFieldOfView(fov);
    Renderer::GetInstance()->SetProjection();
    u16 pitch = WorldMapData::GetInstance()->mAngleX;
    Renderer::GetInstance()->SetPitch(pitch);
    fx32 distance = WorldMapData::GetInstance()->mDistance;
    Renderer::GetInstance()->SetDistance(distance);
    Renderer::GetInstance()->LookAtScene(mCamera);
    ProjectPoints();
    mState = Idle;
    for (u32 i = 0; i < 31; ++i) {
        if (GetGameData()->mFlags->Test(250 + i)) {
            mPanFrom     = i;
            mDestination = GetGameData()->mUnk_3C;
            SetCamera(WorldMapData::GetInstance()->GetPosition(mPanFrom));
            mState    = WaitToPan;
            mDuration = WorldMapData::GetInstance()->mWait;
            mElapsed  = 0;
            break;
        }
    }
}

void cWorldMap::vfunc_54() {
    LoadBackground();
    LoadObjects();
    LoadModels();
    func_ov002_0214ce4c();
}

int cWorldMap::vfunc_1C() {
    FreeModels();
    WorldMapData::GetInstance()->Unload();
    WorldMapData::GetInstance()->Destroy();
    mMessageBuffer.Free();
    mMainCells.Free();
    mSubCells.Free();
    mMainAnim.Free();
    mSubAnim.Free();
    mMainObj.FreeChars(&mMainObjChars);
    mSubObj.FreeChars(&mSubObjChars);
    mMainObj.FreeChars(&mTextChars);
    mMainObjPalette.FreePalette(&mMainObjPltt);
    mSubObjPalette.FreePalette(&mSubObjPltt);
    // The text palette was allocated through mMainObjPalette.
    mSubObjPalette.FreePalette(&mTextPalette);
    mMainOam.Clear();
    mSubOam.Clear();
    MI_CpuCopyFast(mMainOam.mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    MI_CpuCopyFast(mSubOam.mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
    mSubBgPalette.FreePalette(&mSubPalette);
    mSubBg.FreeScreen(&mSubBg0);
    mSubBg.FreeChars(&mSubChars);
    cTexPixVrmMngr::GetInstance()->DestroyInstance();
    cTexPltVrmMngr::GetInstance()->DestroyInstance();
    Renderer::GetInstance()->DestroyInstance();
    return 0;
}

void cWorldMap::vfunc_14() {
    HandleTouch();
    UpdateMovement();
    ProjectPoints();
    cTaskManager::GetInstance()->mUnk_D8 = 1;
    mSubPlayer.Tick(FX32_ONE);
    mMainPlayer.Tick(FX32_ONE);
    mSubMarker.Tick(FX32_ONE);
    mMainMarker.Tick(FX32_ONE);
}

void cWorldMap::vfunc_18() {
    if (mModels) {
        Renderer *renderer = Renderer::GetInstance();
        renderer->Add(mModels);
    }
    data_020ddb08->func_020506a0();
    Renderer::GetInstance()->Draw();
    DrawUpper();
    DrawLower();
}

void cWorldMap::WaitVBlank(int count) {
    NNS_G2dUpdateCellTransferStateManager();
    cTaskManager::GetInstance()->SwapBuffersAndWaitVBlank();
    NNS_GfdDoVramTransfer();
    GX_BeginLoadTex();
    GX_BeginLoadTexPltt();
    data_020ddb08->func_02057260(0);
    GX_EndLoadTex();
    GX_EndLoadTexPltt();
    MI_CpuCopyFast(mMainOam.mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    MI_CpuCopyFast(mSubOam.mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
    mMainOam.Clear();
    mSubOam.Clear();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    MI_CpuClearFast(mText, sizeof(mText));
}

void cWorldMap::LoadBackground() {
    cBuffer file(0);
    mSubBg.AllocateScreen(&mSubBg0, 0, 0, 24, 0, 1, 0, 0);
    file.Load(GetGameData()->Get2DPath("/worldmap/bg/wmp_5000_ncl.bin"));
    {
        cNcl palette(file.mData);
        s32 size = palette.GetSize();
        mSubBgPalette.Allocate(&mSubPalette, size);
        MI_CpuCopyFast(palette.GetColors(), mSubPalette.GetAddress(), size);
    }
    file.Load(GetGameData()->Get2DPath("/worldmap/bg/wmp_5000_ncg.bin"));
    {
        cNcg chars(file.mData);
        s32 size = chars.GetSize();
        mSubBg.AllocateChars(&mSubChars, 1, size);
        MI_CpuCopyFast(chars.GetTiles(), mSubChars.GetAddress(), size);
    }
    file.Load(GetGameData()->Get2DPath("/worldmap/bg/wmp_5000_nsc.bin"));
    {
        cNsc screen(file.mData);
        CopyBgScreen(screen, mSubBg0, mSubChars, mSubPalette, 0);
    }
}

void cWorldMap::LoadObjects() {
    MenuCharacters chars;
    MenuPalette palette;
    mMainOam.Clear();
    mSubOam.Clear();
    chars.Load(GetGameData()->Get2DPath("/worldmap/obj/wmp_5001.NCGR"));
    LoadObjChars(&mSubObj, &mSubObjChars, &chars);
    palette.Load(GetGameData()->Get2DPath("/worldmap/obj/wmp_5001.NCLR"));
    LoadObjPalette(&mSubObjPalette, &mSubObjPltt, &palette);
    mSubCells.Load(GetGameData()->Get2DPath("/worldmap/obj/wmp_5001.NCER"));
    mSubAnim.Load(GetGameData()->Get2DPath("/worldmap/obj/wmp_5001.NANR"));

    chars.Load(GetGameData()->Get2DPath("/worldmap/obj/wmp_5002.NCGR"));
    LoadObjChars(&mMainObj, &mMainObjChars, &chars);
    palette.Load(GetGameData()->Get2DPath("/worldmap/obj/wmp_5002.NCLR"));
    LoadObjPalette(&mMainObjPalette, &mMainObjPltt, &palette);
    mMainCells.Load(GetGameData()->Get2DPath("/worldmap/obj/wmp_5002.NCER"));
    mMainAnim.Load(GetGameData()->Get2DPath("/worldmap/obj/wmp_5002.NANR"));

    mSubPlayer.Init(mSubCells.mData, mSubAnim.mData, NULL);
    mSubPlayer.SetSequence(11, true);
    mSubMarker.Init(mSubCells.mData, mSubAnim.mData, NULL);
    mSubMarker.SetSequence(12, true);
    mMainPlayer.Init(mMainCells.mData, mMainAnim.mData, NULL);
    mMainPlayer.SetSequence(12, true);
    mMainMarker.Init(mMainCells.mData, mMainAnim.mData, NULL);
    mMainMarker.SetSequence(0, true);
    palette.Load(GetGameData()->GetLocalizedPath("font.NCLR", 0));
    LoadObjPalette(&mMainObjPalette, &mTextPalette, &palette);
    mMainObj.AllocateCharBytes(&mTextChars, sizeof(mText), 0);
    if (!mMessageBuffer.mData) {
        mMessageBuffer.func_02040528(GetGameData()->GetLocalizedPath("msg_map.msg", 0));
        mMessage.SetData(mMessageBuffer.mData);
        mMessage.SetMessage(0);
        mMessage.mLineSpacing = 4;
    }
}

void cWorldMap::LoadModels() {
    cModelResourceManager *manager = cModelResourceManager::Create(77);
    const cModelResource *resource = dynamic_cast<cModelResource *>(manager->Acquire(0));
    manager->UploadTextures(true);
    manager->ClearPending(true);
    u32 count     = resource->mModel.GetModelSet()->dict.numEntry;
    cModel *model = mModels = new(0, NULL, 0) cModel[count];
    for (u32 i = 0; i < count; ++i) {
        model->Init(77, 0, i);
        model->SetMotion(0);
        model->mLoop = true;
        model->SetPosition(cVecFx32(0, 0, 0));
        model->Play();
        ++model;
    }
}

void cWorldMap::FreeModels() {
    u32 type = mModels->mTypeIndex;
    u8 index = mModels->mResourceIndex;
    mModels->Reset();
    cModelResourceManager *manager = cModelResourceManager::Get(type);
    if (manager) {
        manager->Release(index);
        if (!manager->CountLoaded()) {
            cModelResourceManager::Delete(type);
        }
    }
    if (mModels) {
        delete[] mModels;
        mModels = NULL;
    }
}

void cWorldMap::func_ov002_0214ce4c() {}

void cWorldMap::HandleTouch() {
    u32 point, i;
    cVecFx32 nearPoint, delta, ground;
    cVecFx32 camera(*NNS_G3dGlbGetCameraPos());
    u32 hit = 31;
    if (mState != Scrolling && mState != Scrolled && mState != Idle) {
        return;
    }

    GetTouch(&mTouch);
    if (mTouch.flags) {
        NNS_G3dScrPosToWorldLine(mTouch.x, mTouch.y, &nearPoint, NULL);
        delta.Set(nearPoint - camera);
        VEC_Normalize(&delta, &delta);
        ground.Set(camera + (delta *= FX_Div(-camera.y, delta.y)));
        fx32 range = WorldMapData::GetInstance()->mPointRange;
        for (i = 0; i < 31; ++i) {
            if (WorldMapData::GetInstance()->HasPoint(i)) {
                point = i + 2;
                cVecFx32 touch(FX32_CONST(mTouch.x), FX32_CONST(mTouch.y), 0);
                cVecFx32 pos(FX32_CONST(mLower[point][0]), FX32_CONST(mLower[point][1]), 0);
                delta.Set(pos - touch);
                if (VEC_Mag(&delta) < range) {
                    hit = i;
                    break;
                }
            }
        }
    } else {
        if (mState == Scrolling) {
            mState = Scrolled;
        }
        mTouchingPoint = false;
        mConfirm       = false;
    }

    if (hit != 31) {
        if (mTouch.flags == MenuTouch::Down) {
            mTouchingPoint = true;
            if (hit == mHighlight) {
                mConfirm = true;
            } else {
                data_020ddbd8->PlaySound(3);
            }
        } else if (mTouch.flags == MenuTouch::Released && mConfirm == true) {
            data_020ddbd8->PlaySound(0);
            if (hit == mHighlight && hit != mCurrent) {
                mDestination = hit;
                if (mState == Scrolled) {
                    mState = Returning;
                    delta.Set(WorldMapData::GetInstance()->GetPosition(mCurrent) - mCamera);
                    WorldMapData *data = WorldMapData::GetInstance();
                    fx32 frames        = FX_Div(VEC_Mag(&delta), data->mBackSpeed);
                    mDuration          = frames & ~FX32_DEC_MASK;
                    mElapsed           = 0;
                } else {
                    mState = Moving;
                    delta.Set(WorldMapData::GetInstance()->GetPosition(mDestination) -
                              WorldMapData::GetInstance()->GetPosition(mCurrent));
                    WorldMapData *data = WorldMapData::GetInstance();
                    fx32 frames        = FX_Div(VEC_Mag(&delta), data->mMoveSpeed);
                    mDuration          = frames & ~FX32_DEC_MASK;
                    mElapsed           = 0;
                }
            } else if (hit == mHighlight && hit == mCurrent) {
                EnterField();
                return;
            }
        }
        mHighlight = hit;
    } else {
        mTouchingPoint = false;
        mConfirm       = false;
    }
    if (mTouch.flags && !mTouchingPoint) {
        delta.Set(ground - mCamera);
        fx32 distance = VEC_Mag(&delta);
        if (WorldMapData::GetInstance()->mMinRange < distance) {
            mState = Scrolling;
            VEC_Normalize(&delta, &delta);
            delta *= WorldMapData::GetInstance()->mScrollSpeed;
            mCamera.Add(delta);
            if (mCamera.x < WorldMapData::GetInstance()->mScrollRect[2]) {
                mCamera.x = WorldMapData::GetInstance()->mScrollRect[2];
            } else if (WorldMapData::GetInstance()->mScrollRect[3] < mCamera.x) {
                mCamera.x = WorldMapData::GetInstance()->mScrollRect[3];
            }
            if (mCamera.z < WorldMapData::GetInstance()->mScrollRect[0]) {
                mCamera.z = WorldMapData::GetInstance()->mScrollRect[0];
            } else if (WorldMapData::GetInstance()->mScrollRect[1] < mCamera.z) {
                mCamera.z = WorldMapData::GetInstance()->mScrollRect[1];
            }
            mPosition = mCamera;
        }
    }
}

void cWorldMap::UpdateMovement() {
    cVecFx32 delta;
    switch (mState) {
        case Init:
        case Idle:
        case Scrolling:
        case Scrolled:
            break;
        case Returning:
            if (mElapsed == mDuration) {
                mState = WaitToMove;
                SetCamera(WorldMapData::GetInstance()->GetPosition(mCurrent));
                mDuration = WorldMapData::GetInstance()->mWait;
                mElapsed  = 0;
            } else {
                delta.Set(WorldMapData::GetInstance()->GetPosition(mCurrent) - mPosition);
                delta *= mElapsed;
                delta /= mDuration;
                SetCamera(mPosition + delta);
                mElapsed += FX32_ONE;
            }
            break;
        case WaitToMove:
            if (mElapsed == mDuration) {
                mState = Moving;
                delta.Set(WorldMapData::GetInstance()->GetPosition(mDestination) -
                          WorldMapData::GetInstance()->GetPosition(mCurrent));
                WorldMapData *data = WorldMapData::GetInstance();
                mDuration          = FX_Div(VEC_Mag(&delta), data->mMoveSpeed) & ~FX32_DEC_MASK;
                mElapsed           = 0;
            } else {
                mElapsed += FX32_ONE;
            }
            break;
        case Moving:
            if (mElapsed == mDuration) {
                mCurrent   = mDestination;
                mHighlight = mDestination;
                SetCamera(WorldMapData::GetInstance()->GetPosition(mDestination));
                mDuration = 0;
                mElapsed  = 0;
                mState    = Idle;
                EnterField();
            } else {
                delta.Set(WorldMapData::GetInstance()->GetPosition(mDestination) -
                          WorldMapData::GetInstance()->GetPosition(mCurrent));
                delta *= mElapsed;
                delta /= mDuration;
                mPosition.Set(WorldMapData::GetInstance()->GetPosition(mCurrent) + delta);
                SetCamera(mPosition);
                mElapsed += FX32_ONE;
            }
            break;
        case WaitToPan:
            if (mElapsed == mDuration) {
                mState = Panning;
                delta.Set(WorldMapData::GetInstance()->GetPosition(mDestination) -
                          WorldMapData::GetInstance()->GetPosition(mPanFrom));
                WorldMapData *data = WorldMapData::GetInstance();
                mDuration          = FX_Div(VEC_Mag(&delta), data->mMoveSpeed) & ~FX32_DEC_MASK;
                mElapsed           = 0;
            } else {
                mElapsed += FX32_ONE;
            }
            break;
        case Panning:
            if (mElapsed == mDuration) {
                SetCamera(WorldMapData::GetInstance()->GetPosition(mDestination));
                mDuration = 0;
                mElapsed  = 0;
                mState    = Idle;
                if (GetGameData()->mFlags->Test(250 + mPanFrom)) {
                    GetGameData()->mFlags->Clear(250 + mPanFrom);
                }
            } else {
                delta.Set(WorldMapData::GetInstance()->GetPosition(mDestination) -
                          WorldMapData::GetInstance()->GetPosition(mPanFrom));
                delta *= mElapsed;
                delta /= mDuration;
                mPosition.Set(WorldMapData::GetInstance()->GetPosition(mPanFrom) + delta);
                SetCamera(mPosition);
                mElapsed += FX32_ONE;
            }
            break;
    }
}

void cWorldMap::ProjectPoints() {
    Renderer::GetInstance()->LookAtScene(mCamera);
    if (mLowerSize[0]) {
        fx32 x = mCamera.x;
        x -= mLowerOrigin[0];
        mUpper[0][0] = mUpperOrigin[0] + RoundCoordinate(FX_Div(FX_MulInline(x, mUpperSize[0] << FX32_SHIFT), mLowerSize[0]));
        fx32 z       = mCamera.z;
        z -= mLowerOrigin[1];
        mUpper[0][1] = mUpperOrigin[1] + RoundCoordinate(FX_Div(FX_MulInline(z, mUpperSize[1] << FX32_SHIFT), mLowerSize[1]));
    }
    int x, y;
    u32 point;
    for (u32 i = 0; i < 31; ++i) {
        point = i + 2;
        if (WorldMapData::GetInstance()->HasPoint(i)) {
            cVecFx32 pos = WorldMapData::GetInstance()->GetPosition(i);
            NNS_G3dWorldPosToScrPos(&pos, &x, &y);
            mLower[point][0] = x;
            mLower[point][1] = y;
        } else {
            mLower[point][0] = 0;
            mLower[point][1] = 0;
        }
    }
    switch (mState) {
        case Init:
        case Idle:
        case Scrolling:
        case Scrolled:
        case Returning:
        case WaitToMove:
        case WaitToPan:
        case Panning: {
            u32 index    = mCurrent + 2;
            mLower[1][0] = mLower[index][0];
            mLower[1][1] = mLower[index][1];
        } break;
        case Moving:
            NNS_G3dWorldPosToScrPos(&mPosition, &x, &y);
            mLower[1][0] = x;
            mLower[1][1] = y;
            break;
    }
}

void cWorldMap::DrawUpper() {
    mSubOam.DrawCell(&mSubCells, &mSubAnim, mUpper[0][0] - 40, mUpper[0][1] - 32, mSubObjChars.mTileOffset,
                     mSubObjPltt.mFirstPalette, 0, 10, 0);
    for (u32 i = 0; i < 31; ++i) {
        if (GetGameData()->mFlags->Test(200 + i) || GetGameData()->mFlags->Test(250 + i)) {
            u8 palette         = mSubObjPltt.mFirstPalette;
            u16 tile           = mSubObjChars.mTileOffset;
            WorldMapData *data = WorldMapData::GetInstance();
            s16 x              = WorldMapData::GetInstance()->GetScreenX(i);
            s16 y              = data->GetScreenY(i);
            mSubOam.DrawAnimation(&mSubMarker, x - 4, y - 4, tile, palette, 0);
            break;
        }
    }
    {
        u8 palette         = mSubObjPltt.mFirstPalette;
        u16 tile           = mSubObjChars.mTileOffset;
        WorldMapData *data = WorldMapData::GetInstance();
        s16 x              = WorldMapData::GetInstance()->GetScreenX(mCurrent);
        s16 y              = data->GetScreenY(mCurrent);
        mSubOam.DrawAnimation(&mSubPlayer, x - 4, y - 4, tile, palette, 0);
    }
    for (u32 i = 0; i < 31; ++i) {
        if (WorldMapData::GetInstance()->HasPoint(i)) {
            u8 palette         = mSubObjPltt.mFirstPalette;
            u16 tile           = mSubObjChars.mTileOffset;
            WorldMapData *data = WorldMapData::GetInstance();
            s16 x              = WorldMapData::GetInstance()->GetScreenX(i);
            s16 y              = data->GetScreenY(i);
            mSubOam.DrawCell(&mSubCells, &mSubAnim, x - 4, y - 4, tile, palette, 0, GetUpperSequence(i), 0);
        }
    }
}

static const GXOamAttr sTextObjects[9] = {
    {GX_OAM_SHAPE_32x16 | (10 << GX_OAM_ATTR01_X_SHIFT) | 2, 0, 0},
    {GX_OAM_SHAPE_32x16 | (34 << GX_OAM_ATTR01_X_SHIFT) | 2, 8, 0},
    {GX_OAM_SHAPE_32x16 | (58 << GX_OAM_ATTR01_X_SHIFT) | 2, 16, 0},
    {GX_OAM_SHAPE_32x16 | (82 << GX_OAM_ATTR01_X_SHIFT) | 2, 24, 0},
    {GX_OAM_SHAPE_32x16 | (106 << GX_OAM_ATTR01_X_SHIFT) | 2, 32, 0},
    {GX_OAM_SHAPE_32x16 | (130 << GX_OAM_ATTR01_X_SHIFT) | 2, 40, 0},
    {GX_OAM_SHAPE_32x16 | (154 << GX_OAM_ATTR01_X_SHIFT) | 2, 48, 0},
    {GX_OAM_SHAPE_32x16 | (178 << GX_OAM_ATTR01_X_SHIFT) | 2, 56, 0},
    {GX_OAM_SHAPE_32x16 | (202 << GX_OAM_ATTR01_X_SHIFT) | 2, 64, 0},
};

void cWorldMap::DrawLower() {
    MenuOam::Params params;
    params.x           = 32;
    params.y           = 8;
    params.affineIndex = 0;
    params.palette     = mTextPalette.mFirstPalette;
    params.tile        = mTextChars.mTileOffset;
    params.flags       = 0;
    mMainOam.AddOam(&params, sTextObjects, 9);
    u8 *tiles   = mText;
    s32 message = sMapMessages[mHighlight];
    if (mHighlight == 5 && GetGameData()->mProgress < 105) {
        message = 48;
    }
    mMessage.SetMessage(message);
    int spacing = 12;
    if (data_020ddb30->mLanguage == 1) {
        spacing = 6;
    }
    DrawMessage(tiles, 4, &mMessage, 0, 0, 0, spacing);

    char flag[16];
    memset(flag, 0, sizeof(flag));
    sprintf(flag, "%4d", mFlag);
    DrawString(tiles, 4, flag, 264, 0, 1, 6);
    char value[16];
    memset(value, 0, sizeof(value));
    sprintf(value, "-%1d", data_020ddb30->mFlags->Test(mFlag));
    DrawString(tiles, 4, value, 330, 0, 1, 6);
    char progress[16];
    memset(progress, 0, sizeof(progress));
    sprintf(progress, "%4d", GetGameData()->mProgress);
    DrawString(tiles, 4, progress, 392, 0, 1, 6);

    mMainOam.DrawCell(&mMainCells, &mMainAnim, 32, 8, mMainObjChars.mTileOffset, mMainObjPltt.mFirstPalette, 0, 1, 0);
    u32 point;
    for (u32 i = 0; i < 31; ++i) {
        point = i + 2;
        if (data_020ddb30->mFlags->Test(200 + i) || data_020ddb30->mFlags->Test(250 + i)) {
            if (mLower[point][0] >= -16 && mLower[point][0] <= 256 && mLower[point][1] >= -16 && mLower[point][1] <= 192) {
                mMainOam.DrawAnimation(&mMainMarker, mLower[point][0] - 8, mLower[point][1] - 8, mMainObjChars.mTileOffset,
                                       mMainObjPltt.mFirstPalette, 0);
            }
            break;
        }
    }
    if (mLower[1][0] >= -8 && mLower[1][0] <= 264 && mLower[1][1] >= -8 && mLower[1][1] <= 200) {
        mMainOam.DrawAnimation(&mMainPlayer, mLower[1][0] - 8, mLower[1][1] - 8, mMainObjChars.mTileOffset,
                               mMainObjPltt.mFirstPalette, 0);
    }
    for (u32 i = 0; i < 31; ++i) {
        u32 point = i + 2;
        if (WorldMapData::GetInstance()->HasPoint(i) && mLower[point][0] >= -8 && mLower[point][0] <= 264 &&
            mLower[point][1] >= -8 && mLower[point][1] <= 200) {
            u8 palette = mMainObjPltt.mFirstPalette;
            u16 tile   = mMainObjChars.mTileOffset;

            mMainOam.DrawCell(&mMainCells, &mMainAnim, mLower[point][0] - 8, mLower[point][1] - 8, tile, palette, 0,
                              GetLowerSequence(i), 0);
        }
    }
}

void cWorldMap::SetCamera(cVecFx32 position) {
    mCamera = position;
    if (mCamera.x < WorldMapData::GetInstance()->mScrollRect[2]) {
        mCamera.x = WorldMapData::GetInstance()->mScrollRect[2];
    } else if (WorldMapData::GetInstance()->mScrollRect[3] < mCamera.x) {
        mCamera.x = WorldMapData::GetInstance()->mScrollRect[3];
    }
    if (mCamera.z < WorldMapData::GetInstance()->mScrollRect[0]) {
        mCamera.z = WorldMapData::GetInstance()->mScrollRect[0];
    } else if (WorldMapData::GetInstance()->mScrollRect[1] < mCamera.z) {
        mCamera.z = WorldMapData::GetInstance()->mScrollRect[1];
    }
}

void cWorldMap::LoadPoints() {
    // The game clears four words on the stack before loading the script and never reads them.
    fx32 rect[4] = {0};
    WorldMapData::Create();
    WorldMapData::GetInstance()->Load("/script/worldmap/dat_worldmap.lbn");
    mUpperOrigin[0] = WorldMapData::GetInstance()->mUpperRect[2];
    mUpperOrigin[1] = WorldMapData::GetInstance()->mUpperRect[0];
    s16 left        = WorldMapData::GetInstance()->mUpperRect[2];
    mUpperSize[0]   = WorldMapData::GetInstance()->mUpperRect[3] - left;
    s16 top         = WorldMapData::GetInstance()->mUpperRect[0];
    mUpperSize[1]   = WorldMapData::GetInstance()->mUpperRect[1] - top;
    mLowerOrigin[0] = WorldMapData::GetInstance()->mLowerRect[2];
    mLowerOrigin[1] = WorldMapData::GetInstance()->mLowerRect[0];
    fx32 minX       = WorldMapData::GetInstance()->mLowerRect[2];
    mLowerSize[0]   = WorldMapData::GetInstance()->mLowerRect[3] - minX;
    fx32 minZ       = WorldMapData::GetInstance()->mLowerRect[0];
    mLowerSize[1]   = WorldMapData::GetInstance()->mLowerRect[1] - minZ;
    fx32 x, z;
    u32 point;
    for (u32 i = 0; i < 31; ++i) {
        x     = WorldMapData::GetInstance()->GetX(i);
        z     = WorldMapData::GetInstance()->GetZ(i);
        point = i + 1;
        x -= mLowerOrigin[0];
        mUpper[point][0] =
            mUpperOrigin[0] + RoundCoordinate(FX_Div(FX_MulInline(x, mUpperSize[0] << FX32_SHIFT), mLowerSize[0]));
        z -= mLowerOrigin[1];
        mUpper[point][1] =
            mUpperOrigin[1] + RoundCoordinate(FX_Div(FX_MulInline(z, mUpperSize[1] << FX32_SHIFT), mLowerSize[1]));
    }
}

int cWorldMap::GetUpperSequence(int index) {
    WorldMapData::GetInstance()->CallPoint(index);
    WorldMapData *data = WorldMapData::GetInstance();
    bool highlighted   = mHighlight == index;
    u8 type            = data->mMapType;
    return sUpperSequences[gMapCategories[type]][highlighted];
}

int cWorldMap::GetLowerSequence(int index) {
    WorldMapData::GetInstance()->CallPoint(index);
    WorldMapData *data = WorldMapData::GetInstance();
    bool highlighted   = mHighlight == index;
    u8 type            = data->mMapType;
    return sLowerSequences[gMapCategories[type]][highlighted];
}

void cWorldMap::EnterField() {
    WorldMapData::GetInstance()->CallPoint(mDestination);
    data_020ddb30->mMapType = WorldMapData::GetInstance()->mMapType;
    data_020ddb30->mMapNo   = WorldMapData::GetInstance()->mMapNo;
    data_020ddb30->mUnk_3A  = 0;
    GetGameData()->mFlags->Clear(250 + mDestination);
    cTaskID::GetInstance()->mNext = 2;
    FadeManager::GetInstance()->FadeOut(true, true, 0, 8);
    mUnk_08 = 0;
}

void cWorldMap::DrawMessage(void *tiles, u16 stride, cMessage *message, bool single, u16 x, u16 y, int font, u8 spacing) {
    u16 previousWidth;
    u16 lineWidth;
    u16 offset;
    s32 i;
    Font *face    = &CFontManager::GetInstance()->mFonts[font];
    previousWidth = 0;
    lineWidth     = 0;
    u8 count      = single ? 1 : 20;
    message->SetPosition(0);
    for (i = 0; i < count; ++i) {
        u16 c = message->GetChar(true);
        if (!c) {
            return;
        }
        u16 width = face->GetWidth(c);
        offset    = 0;
        if (spacing == 0) {
            lineWidth += width;
        } else {
            if (width < spacing) {
                offset = (spacing - width) / 2;
                x += offset;
            }
            lineWidth += spacing;
        }
        if (lineWidth > 24) {
            x += 64 - previousWidth;
            if (spacing == 0) {
                lineWidth = width;
            } else {
                lineWidth = spacing;
            }
        }
        width = face->DrawChar(tiles, stride, c, x, y, 0);
        if (spacing == 0) {
            x += width;
        } else {
            x += spacing - offset;
        }
        previousWidth = lineWidth;
    }
}

void cWorldMap::DrawMessage(void *tiles, u16 stride, cMessage *message, u16 x, u16 y, int font, u8 spacing) {
    DrawMessage(tiles, stride, message, false, x, y, font, spacing);
}

u16 cWorldMap::DrawString(void *tiles, u16 stride, const char *text, u16 x, u16 y, int font, u8 spacing) {
    while (s8 c = *text++) {
        u8 advance = CFontManager::GetInstance()->mFonts[font].DrawChar(tiles, stride, c, x, y, 0);
        if (!spacing) {
            x += advance;
        } else {
            x += spacing;
        }
    }
    return x;
}

void CreateWorldMap() {
    cTaskManager::GetInstance()->mNextTask = new(0, NULL, 0) cWorldMap();
}
