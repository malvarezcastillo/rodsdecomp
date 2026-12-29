#include "Character/cCharacter.hpp"
#include "Character/cCharacterManager.hpp"
#include "Effect/cEffectManager.hpp"
#include "Graphics/cFadeManager.hpp"
#include "Graphics/cRenderer.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Menu/cMenuManager.hpp"
#include "Network/Network.hpp"
#include "Scene/cBase3DScene.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/cTaskID.hpp"
#include "System/cTaskManager.hpp"

#include <nnsys/g2d/g2d_CellTransferManager.h>

extern "C" {
void func_02057e5c(s32 arg);
void func_0207895c(void *object, s32 arg, MenuTouch *touch);
extern void *data_020ddbbc;
}

class cMenuTask : public cBase3DScene {
public:
    /* 1D8 */ fx16 mFraction;
    /* 1DC */

    cMenuTask();
    virtual ~cMenuTask();
    virtual void WaitVBlank(s32 arg);
    virtual s32 vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual s32 vfunc_1C();
    virtual void vfunc_20();
    virtual void vfunc_50();

    void Update();
};

cMenuTask::cMenuTask() {
    GX_ResetBankForTex();
    GX_ResetBankForTexPltt();
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForSubBGExtPltt();
    if (data_020ddb30->mMode == 9 || cMenuManager::GetInstance()->mUnk_ED8) {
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
        if (cMenuManager::GetInstance()->GetMode() == 40) {
            GX_SetBankForBGExtPltt(GX_VRAM_BGEXTPLTT_0123_E);
        } else {
            GX_SetBankForSubBGExtPltt(GX_VRAM_SUB_BGEXTPLTT_0123_H);
        }
        cMenuManager::GetInstance()->InitVram(GX_VRAM_BG_128_D, GX_VRAM_OBJ_16_G, GX_VRAM_SUB_BG_128_C, GX_VRAM_SUB_OBJ_16_I);
    }
    for (s32 i = 0; i < 3; ++i) {
        data_020ddb08->func_020559c8(i);
    }
    mFraction = 0;
}

cMenuTask::~cMenuTask() {
    if ((cMenuManager::GetInstance()->GetSubMenu()->mMenuId == 5 && cMenuManager::GetInstance()->GetMode() != 26 &&
         data_020ddb30->mMode != 12) ||
        cMenuManager::GetInstance()->mUnk_ED8) {
        cMenuManager::GetInstance()->ReleaseMenus(false, true);
    } else {
        cMenuManager::GetInstance()->ReleaseMenus(true, true);
        if (data_020ddb30->mMode == 12) {
            data_020ddb30->mMode = 7;
        }
    }
    GameData *game = data_020ddb30;
    if (game->mUnk_1C70 == 3) {
        game->mUnk_1C70 = 0;
    }
}

s32 cMenuTask::vfunc_10() {
    this->MakeCurrent();
    if ((data_020ddb30->mMode != 9 && !cMenuManager::GetInstance()->mUnk_ED8) ||
        cMenuManager::GetInstance()->GetPreviousMode() == 26) {
        s32 next = cMenuManager::GetInstance()->mSubMenu->mNextMenuId;
        cMenuManager::GetInstance()->LoadMenu(true, next);
    }
    s32 next = cMenuManager::GetInstance()->mMainMenu->mNextMenuId;
    cMenuManager::GetInstance()->LoadMenu(false, next);
    cMenuManager::GetInstance()->func_02060a70();
    cMenuManager::GetInstance()->mUnk_E9C = 6;
    this->vfunc_50();
    cTaskManager::GetInstance()->mUnk_FA = false;
    return 0;
}

void cMenuTask::vfunc_50() {
    Scene3DSettings settings = data_020b4580;
    settings.mClearAlpha     = 0;
    this->ApplySettings(&settings);
    u16 percent                               = cMenuManager::GetInstance()->GetMainMenu()->mMenuId == 49 ? 100 : 136;
    fx32 distance                             = (fx32) (35712.0f * (percent / 100.0f));
    cRenderer::GetInstance()->mCameraDistance = distance;
    const VecFx32 &target                     = data_020ddb30->mCameraTarget;
    cRenderer *renderer                       = cRenderer::GetInstance();
    renderer->LookAt(target);
}

void cMenuTask::vfunc_14() {
    if (!cFadeManager::GetInstance()->mFading) {
        switch (data_020ddb30->mMode) {
            case 7:
                cTaskID::GetInstance()->mNext = 2;
                mUnk_08                       = 0;
                break;
            case 8:
                cTaskID::GetInstance()->mNext = 5;
                mUnk_08                       = 0;
                break;
            case 2:
            case 6:
            case 9:
            case 10:
            case 11:
            case 13:
                cMenuManager::GetInstance()->func_02061d60();
                this->Update();
                break;
            case 0:
                data_020ddb08->RemovePartyMember(0);
                cTaskID::GetInstance()->mNext = 1;
                mUnk_08                       = 0;
                break;
            case 1:
                data_020ddb08->RemovePartyMember(0);
                if (cMenuManager::GetInstance()->GetMainMenu()->mNextMenuId == 10) {
                    cTaskID::GetInstance()->mNext = 6;
                    mUnk_08                       = 0;
                } else if (cMenuManager::GetInstance()->GetMainMenu()->mNextMenuId == 12) {
                    data_020ddb30->mUnk_1C70      = 1;
                    data_020ddb30->mMode          = 2;
                    cTaskID::GetInstance()->mNext = 5;
                    mUnk_08                       = 0;
                }
                break;
            case 12:
                cTaskID::GetInstance()->mNext = 2;
                mUnk_08                       = 0;
                break;
        }
    }
    cTaskManager::GetInstance()->mUnk_D8 = 1;
}

void cMenuTask::Update() {
    fx32 step = mFraction + FX32_ONE;
    mFraction = FX_Modf(step, &step);
    if (cMenuManager::GetInstance()->mShowCharacters) {
        for (s32 i = 0; i < 3; ++i) {
            cCharacter *character = data_020ddb08->GetCharacter(i + 29);
            if (character != NULL) {
                character->Update(FX32_ONE);
                u8 effect = character->mEffectId;
                if (effect != 0xFF) {
                    cEffectManager::GetInstance()->UpdateEffect(effect, FX32_ONE);
                }
            }
        }
        for (s32 i = 0; i < 4; ++i) {
            cEffectManager::GetInstance()->UpdateEffect(i + 60, FX32_ONE);
        }
    }
    cMenuManager::GetInstance()->Update(FX32_ONE);
    MenuTouch touch;
    GetTouch(&touch);
    func_0207895c(data_020ddbbc, 0, &touch);
}

void cMenuTask::vfunc_18() {
    if (cMenuManager::GetInstance()->mShowCharacters) {
        for (s32 i = 0; i < 3; ++i) {
            cCharacter *character = data_020ddb08->GetCharacter(i + 29);
            if (character != NULL) {
                character->vfunc_30();
                u8 effect = character->mEffectId;
                if (effect != 0xFF) {
                    cEffectManager::GetInstance()->GetEffect(effect)->vfunc_30();
                }
            }
        }
        for (s32 i = 0; i < 4; ++i) {
            cBase3DObject *effect = cEffectManager::GetInstance()->GetEffect(i + 60);
            if (effect != NULL) {
                effect->vfunc_30();
            }
        }
        cRenderer::GetInstance()->Draw();
    }
    cMenuManager::GetInstance()->Draw();
}

void cMenuTask::WaitVBlank(s32 arg) {
    if (cMenuManager::GetInstance()->mShowCharacters) {
        NNS_G2dUpdateCellTransferStateManager();
        cTaskManager::GetInstance()->SwapBuffersAndWaitVBlank();
        cNetwork::GetInstance()->func_0207c958();
        if (cMultiplayer::GetInstance() != NULL) {
            cMultiplayer::GetInstance()->func_02080698();
        }
        NNS_GfdDoVramTransfer();
        GX_BeginLoadTex();
        GX_BeginLoadTexPltt();
        data_020ddb08->func_02057260(0);
        cEffectManager::GetInstance()->func_0205bd10(0);
        func_02057e5c(0);
        GX_EndLoadTex();
        GX_EndLoadTexPltt();
        if (cMultiplayer::GetInstance() != NULL) {
            cMultiplayer::GetInstance()->func_020806c0();
        }
    } else {
        cTaskManager::GetInstance()->WaitVBlank();
        cNetwork::GetInstance()->func_0207c958();
        if (cMultiplayer::GetInstance() != NULL) {
            cMultiplayer::GetInstance()->func_02080698();
        }
        if (cMultiplayer::GetInstance() != NULL) {
            cMultiplayer::GetInstance()->func_020806c0();
        }
    }
    cMenuManager::GetInstance()->func_02061684(arg);
}

s32 cMenuTask::vfunc_1C() {
    if ((cMenuManager::GetInstance()->GetSubMenu()->mMenuId == 5 && cMenuManager::GetInstance()->GetMode() != 26 &&
         cMenuManager::GetInstance()->GetMainMenu()->mMenuId != 29 && data_020ddb30->mMode != 12) ||
        cMenuManager::GetInstance()->mUnk_ED8) {
        cFadeManager::GetInstance()->FadeOut(true, false, false, 8);
    } else {
        cFadeManager::GetInstance()->FadeOut(true, true, false, 8);
    }
    return 0;
}

void cMenuTask::vfunc_20() {}

void CreateMenuTask() {
    cTaskManager::GetInstance()->mNextTask = new(0, NULL, 0) cMenuTask();
}
