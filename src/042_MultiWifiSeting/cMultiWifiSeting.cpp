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
        virtual void vfunc_08();
        virtual void vfunc_0C();
        virtual void vfunc_10();
        virtual void vfunc_18();
        virtual void vfunc_1C();
        virtual void vfunc_20(s32 arg);
        virtual s32 vfunc_2C(fx32 step);
        virtual s32 vfunc_30();
        virtual s32 vfunc_5C(MenuTouch *touch, s32 result);
    };

    cMultiWifiSeting::cMultiWifiSeting() {
        mMenuId     = 58;
        mNextMenuId = 58;
        mState      = 0;
    }

    cMultiWifiSeting::~cMultiWifiSeting() {
        this->vfunc_1C();
    }

    void cMultiWifiSeting::vfunc_08() {}
    void cMultiWifiSeting::vfunc_0C() {}
    void cMultiWifiSeting::vfunc_10() {}

    s32 cMultiWifiSeting::vfunc_2C(fx32 step) {
        if (mState == 8) {
            return 60;
        }
        data_020ddbd8->StopBgm(0);
        data_020ddbd8->Shutdown();

        BOOL irq = OS_DisableIrq();
        DWC_SetAuthServer(DWC_CONNECTINET_AUTH_RELEASE);
        void *work         = Memory::AllocAligned(DWC_UTILITY_WORK_SIZE, 0, 32, NULL, 0);
        GameData *game     = data_020ddb30;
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
        data_020ddbd8->Init();
        data_020ddbd8->PlayBgm(8, false);

        DisableVramBanks();
        GX_SetBankForTex(GX_VRAM_TEX_01_AB);
        GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_0_F);
        GX_SetBankForBG(GX_VRAM_BG_128_D);
        GX_SetBankForOBJ(GX_VRAM_OBJ_16_G);
        GX_SetBankForSubBG(GX_VRAM_SUB_BG_128_C);
        GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_16_I);
        GX_SetBankForSubBGExtPltt(GX_VRAM_SUB_BGEXTPLTT_0123_H);
        MenuManager::GetInstance()->InitVram(GX_VRAM_BG_128_D, GX_VRAM_OBJ_16_G, GX_VRAM_SUB_BG_128_C, GX_VRAM_SUB_OBJ_16_I);

        data_020ddb08->func_02054b28(0, 0, true);
        data_020ddb08->func_02054b28(data_020ddb30->mPartyIds[1], 1, true);
        data_020ddb08->func_02054b28(data_020ddb30->mPartyIds[2], 2, true);
        data_020ddb08->func_0204ff1c();
        CMapScript::GetInstance()->func_02064d74();

        MenuManager::GetInstance()->mUnk_E9C                   = 0;
        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 51;
        MenuManager::GetInstance()->GetMainMenu()->mState      = 8;
        MenuManager::GetInstance()->GetSubMenu()->mState       = 8;
        return 58;
    }

    s32 cMultiWifiSeting::vfunc_5C(MenuTouch *touch, s32 result) {
        return result;
    }

    s32 cMultiWifiSeting::vfunc_30() {
        return 0;
    }

    void cMultiWifiSeting::vfunc_20(s32 arg) {}
    void cMultiWifiSeting::vfunc_1C() {}
    void cMultiWifiSeting::vfunc_18() {}
} // namespace MultiMenu
