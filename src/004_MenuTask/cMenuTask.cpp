#include "Character/cCharacter.hpp"
#include "Character/cCharacterManager.hpp"
#include "Effect/EffectManager.hpp"
#include "Effect/cPartikun.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/Renderer.hpp"
#include "Map/FieldController.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Network/Network.hpp"
#include "Scene/cBase3DScene.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/cTaskID.hpp"
#include "System/cTaskManager.hpp"

#include <nnsys/g2d/g2d_CellTransferManager.h>

class cMenuTask : public cBase3DScene {
public:
    /* 1D8 */ fx16 mFraction;
    /* 1DC */

    cMenuTask();
    virtual ~cMenuTask();
    virtual void WaitVBlank(s32 arg);
    virtual s32 Init();
    virtual void Update();
    virtual void Draw();
    virtual s32 Exit();
    virtual void vfunc_20();
    virtual void InitScene();

    void UpdateMenus();
};

cMenuTask::cMenuTask() {
    GX_ResetBankForTex();
    GX_ResetBankForTexPltt();
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForSubBGExtPltt();
    if (data_020ddb30->mMode == 9 || MenuManager::GetInstance()->mKeepSubMenu) {
        GX_SetBankForTex(GX_VRAM_TEX_01_AB);
        GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_0_F);
        GX_SetBankForBG(GX_VRAM_BG_128_D);
        GX_SetBankForOBJ(GX_VRAM_OBJ_16_G);
        GX_SetBankForBGExtPltt(GX_VRAM_BGEXTPLTT_0123_E);
    } else {
        GX_ResetBankForSubBG();
        GX_ResetBankForSubOBJ();
        GX_SetBankForTex(GX_VRAM_TEX_01_AB);
        GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_0_F);
        GX_SetBankForBG(GX_VRAM_BG_128_D);
        GX_SetBankForOBJ(GX_VRAM_OBJ_16_G);
        GX_SetBankForSubBG(GX_VRAM_SUB_BG_128_C);
        GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_16_I);
        if (MenuManager::GetInstance()->GetMode() == 40) {
            GX_SetBankForBGExtPltt(GX_VRAM_BGEXTPLTT_0123_E);
        } else {
            GX_SetBankForSubBGExtPltt(GX_VRAM_SUB_BGEXTPLTT_0123_H);
        }
        MenuManager::GetInstance()->InitVram(GX_VRAM_BG_128_D, GX_VRAM_OBJ_16_G, GX_VRAM_SUB_BG_128_C, GX_VRAM_SUB_OBJ_16_I);
    }
    for (s32 i = 0; i < 3; ++i) {
        data_020ddb08->SaveUnit(i);
    }
    mFraction = 0;
}

cMenuTask::~cMenuTask() {
    if ((MenuManager::GetInstance()->GetSubMenu()->mMenuId == 5 && MenuManager::GetInstance()->GetMode() != 26 &&
         data_020ddb30->mMode != 12) ||
        MenuManager::GetInstance()->mKeepSubMenu) {
        MenuManager::GetInstance()->ReleaseMenus(false, true);
    } else {
        MenuManager::GetInstance()->ReleaseMenus(true, true);
        if (data_020ddb30->mMode == 12) {
            data_020ddb30->mMode = 7;
        }
    }
    GameData *game = data_020ddb30;
    if (game->mNameEntryType == 3) {
        game->mNameEntryType = 0;
    }
}

s32 cMenuTask::Init() {
    this->MakeCurrent();
    if ((data_020ddb30->mMode != 9 && !MenuManager::GetInstance()->mKeepSubMenu) ||
        MenuManager::GetInstance()->GetPreviousMode() == 26) {
        s32 next = MenuManager::GetInstance()->mSubMenu->mNextMenuId;
        MenuManager::GetInstance()->LoadMenu(true, next);
    }
    s32 next = MenuManager::GetInstance()->mMainMenu->mNextMenuId;
    MenuManager::GetInstance()->LoadMenu(false, next);
    MenuManager::GetInstance()->InitMenus();
    MenuManager::GetInstance()->mTransition = 6;
    this->InitScene();
    cTaskManager::GetInstance()->mHalfFrameRate = false;
    return 0;
}

void cMenuTask::InitScene() {
    Scene3DSettings settings = data_020b4580[0];
    settings.mClearAlpha     = 0;
    this->ApplySettings(&settings);
    u16 percent                              = MenuManager::GetInstance()->GetMainMenu()->mMenuId == 49 ? 100 : 136;
    fx32 distance                            = (fx32) (35712.0f * (percent / 100.0f));
    Renderer::GetInstance()->mCameraDistance = distance;
    const VecFx32 &target                    = data_020ddb30->mCamera.mTarget;
    Renderer *renderer                       = Renderer::GetInstance();
    renderer->LookAt(target);
}

void cMenuTask::Update() {
    if (!FadeManager::GetInstance()->mFading) {
        switch (data_020ddb30->mMode) {
            case 7:
                cTaskID::GetInstance()->mNext = 2;
                mRunning                      = 0;
                break;
            case 8:
                cTaskID::GetInstance()->mNext = 5;
                mRunning                      = 0;
                break;
            case 2:
            case 6:
            case 9:
            case 10:
            case 11:
            case 13:
                MenuManager::GetInstance()->UpdateTransition();
                this->UpdateMenus();
                break;
            case 0:
                data_020ddb08->RemovePartyMember(0);
                cTaskID::GetInstance()->mNext = 1;
                mRunning                      = 0;
                break;
            case 1:
                data_020ddb08->RemovePartyMember(0);
                if (MenuManager::GetInstance()->GetMainMenu()->mNextMenuId == 10) {
                    cTaskID::GetInstance()->mNext = 6;
                    mRunning                      = 0;
                } else if (MenuManager::GetInstance()->GetMainMenu()->mNextMenuId == 12) {
                    data_020ddb30->mNameEntryType = 1;
                    data_020ddb30->mMode          = 2;
                    cTaskID::GetInstance()->mNext = 5;
                    mRunning                      = 0;
                }
                break;
            case 12:
                cTaskID::GetInstance()->mNext = 2;
                mRunning                      = 0;
                break;
        }
    }
    cTaskManager::GetInstance()->mUnk_D8 = 1;
}

void cMenuTask::UpdateMenus() {
    fx32 step = mFraction + FX32_ONE;
    mFraction = FX_Modf(step, &step);
    if (MenuManager::GetInstance()->mShowCharacters) {
        for (s32 i = 0; i < 3; ++i) {
            cCharacter *character = data_020ddb08->GetCharacter(i + 29);
            if (character != NULL) {
                character->Update(FX32_ONE);
                u8 effect = character->mEffectId;
                if (effect != 0xFF) {
                    EffectManager::GetInstance()->UpdateEffect(effect, FX32_ONE);
                }
            }
        }
        for (s32 i = 0; i < 4; ++i) {
            EffectManager::GetInstance()->UpdateEffect(i + 60, FX32_ONE);
        }
    }
    MenuManager::GetInstance()->Update(FX32_ONE);
    MenuTouch touch;
    GetTouch(&touch);
    data_020ddbbc->HandleTouch(0, &touch);
}

void cMenuTask::Draw() {
    if (MenuManager::GetInstance()->mShowCharacters) {
        for (s32 i = 0; i < 3; ++i) {
            cCharacter *character = data_020ddb08->GetCharacter(i + 29);
            if (character != NULL) {
                character->Draw();
                u8 effect = character->mEffectId;
                if (effect != 0xFF) {
                    EffectManager::GetInstance()->GetEffect(effect)->Draw();
                }
            }
        }
        for (s32 i = 0; i < 4; ++i) {
            cBase3DObject *effect = EffectManager::GetInstance()->GetEffect(i + 60);
            if (effect != NULL) {
                effect->Draw();
            }
        }
        Renderer::GetInstance()->Draw();
    }
    MenuManager::GetInstance()->Draw();
}

void cMenuTask::WaitVBlank(s32 arg) {
    if (MenuManager::GetInstance()->mShowCharacters) {
        NNS_G2dUpdateCellTransferStateManager();
        cTaskManager::GetInstance()->SwapBuffersAndWaitVBlank();
        Network::GetInstance()->FillSendBuffer();
        if (Multiplayer::GetInstance() != NULL) {
            Multiplayer::GetInstance()->StepSharing();
        }
        NNS_GfdDoVramTransfer();
        GX_BeginLoadTex();
        GX_BeginLoadTexPltt();
        data_020ddb08->UploadTextures(0);
        EffectManager::GetInstance()->UploadTextures(0);
        cPartikun::UploadTextures(false);
        GX_EndLoadTex();
        GX_EndLoadTexPltt();
        if (Multiplayer::GetInstance() != NULL) {
            Multiplayer::GetInstance()->SendWifi();
        }
    } else {
        cTaskManager::GetInstance()->WaitVBlank();
        Network::GetInstance()->FillSendBuffer();
        if (Multiplayer::GetInstance() != NULL) {
            Multiplayer::GetInstance()->StepSharing();
        }
        if (Multiplayer::GetInstance() != NULL) {
            Multiplayer::GetInstance()->SendWifi();
        }
    }
    MenuManager::GetInstance()->VBlank(arg);
}

s32 cMenuTask::Exit() {
    if ((MenuManager::GetInstance()->GetSubMenu()->mMenuId == 5 && MenuManager::GetInstance()->GetMode() != 26 &&
         MenuManager::GetInstance()->GetMainMenu()->mMenuId != 29 && data_020ddb30->mMode != 12) ||
        MenuManager::GetInstance()->mKeepSubMenu) {
        FadeManager::GetInstance()->FadeOut(true, false, false, 8);
    } else {
        FadeManager::GetInstance()->FadeOut(true, true, false, 8);
    }
    return 0;
}

void cMenuTask::vfunc_20() {}

void CreateMenuTask() {
    cTaskManager::GetInstance()->mNextTask = new(0, NULL, 0) cMenuTask();
}
