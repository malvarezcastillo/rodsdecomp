#include "Character/cCharacterManager.hpp"
#include "Graphics/Vram.hpp"
#include "Map/CMapScript.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Sound/SoundManager.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/Nitro.hpp"

#include <base/dwc_connectinet.h>

// The utility module still exports this SDK entry point by address.
#define DWC_StartUtility func_ov062_021839cc
#include <util/dwc_utility.h>

namespace MultiMenu {
    struct UtilityConfig {
        /* 00 */ int language;
        /* 04 */ int param;
        /* 08 */ int unk;
        /* 0C */
    };
    struct ConfigTable {
        /* 00 */ UtilityConfig entries[3];
        /* 24 */
    };
    static const ConfigTable sUtilityConfig = {{
        {DWC_LANGUAGE_JAPANESE, DWC_UTILITY_TOP_MENU_FOR_JPN, 0},
        {DWC_LANGUAGE_ENGLISH, DWC_UTILITY_TOP_MENU_FOR_USA, 0},
        {DWC_LANGUAGE_HANGUL, DWC_UTILITY_TOP_MENU_COMMON, 0},
    }};

    class cMultiWifiSeting : public cFieldMenuMode {
    public:
        /* 20 */

        cMultiWifiSeting();
        virtual ~cMultiWifiSeting();
        virtual void Init();
        virtual void AllocateScreens();
        virtual void LoadGraphics();
        virtual void FreeGraphics();
        virtual void Release();
        virtual void VBlank(s32 arg);
        virtual s32 Update(fx32 step);
        virtual s32 Draw();
        virtual u8 HandleTouch(MenuTouch *touch, u8 result);
    };

    cMultiWifiSeting::cMultiWifiSeting() {
        mMenuId     = 58;
        mNextMenuId = 58;
        mState      = 0;
    }

    cMultiWifiSeting::~cMultiWifiSeting() {
        this->Release();
    }

    void cMultiWifiSeting::Init() {}
    void cMultiWifiSeting::AllocateScreens() {}
    void cMultiWifiSeting::LoadGraphics() {}

    s32 cMultiWifiSeting::Update(fx32 step) {
        if (mState == 8) {
            return 60;
        }
        gSoundManager->StopBgm(0);
        gSoundManager->Shutdown();

        BOOL irq = OS_DisableIrq();
        DWC_SetAuthServer(DWC_CONNECTINET_AUTH_RELEASE);
        void *work         = Memory::AllocAligned(DWC_UTILITY_WORK_SIZE, 0, 32, NULL, 0);
        GameData *game     = gGameData;
        ConfigTable config = sUtilityConfig;
        DWC_StartUtility(work, config.entries[game->mLanguage].language, config.entries[game->mLanguage].param);
        if (work != NULL) {
            operator delete[](work);
        }
        OS_RestoreIrq(irq);

        if (PM_GetLCDPower() == PM_LCD_POWER_OFF) {
            while (!PM_SetLCDPower(PM_LCD_POWER_ON)) {
                OS_WaitVBlankIntr();
            }
        }
        gSoundManager->Init();
        gSoundManager->PlayBgm(8, false);

        DisableVramBanks();
        GX_SetBankForTex(GX_VRAM_TEX_01_AB);
        GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_0_F);
        GX_SetBankForBG(GX_VRAM_BG_128_D);
        GX_SetBankForOBJ(GX_VRAM_OBJ_16_G);
        GX_SetBankForSubBG(GX_VRAM_SUB_BG_128_C);
        GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_16_I);
        GX_SetBankForSubBGExtPltt(GX_VRAM_SUB_BGEXTPLTT_0123_H);
        MenuManager::GetInstance()->InitVram(GX_VRAM_BG_128_D, GX_VRAM_OBJ_16_G, GX_VRAM_SUB_BG_128_C, GX_VRAM_SUB_OBJ_16_I);

        gCharacterManager->AddPartyMember(0, 0, true);
        gCharacterManager->AddPartyMember(gGameData->mPartyIds[1], 1, true);
        gCharacterManager->AddPartyMember(gGameData->mPartyIds[2], 2, true);
        gCharacterManager->DeleteNpcs();
        CMapScript::GetInstance()->LoadNpcs();

        MenuManager::GetInstance()->mTransition                = 0;
        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 51;
        MenuManager::GetInstance()->GetMainMenu()->mState      = 8;
        MenuManager::GetInstance()->GetSubMenu()->mState       = 8;
        return 58;
    }

    u8 cMultiWifiSeting::HandleTouch(MenuTouch *touch, u8 result) {
        return result;
    }

    s32 cMultiWifiSeting::Draw() {
        return 0;
    }

    void cMultiWifiSeting::VBlank(s32 arg) {}
    void cMultiWifiSeting::Release() {}
    void cMultiWifiSeting::FreeGraphics() {}
} // namespace MultiMenu
