#pragma once

#include "Character/cCharacterManager.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/cFieldMenuMode.hpp"

namespace MultiMenu {
    inline void InitMainGraphics(int bg3Priority = 3) {
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
        GX_SetVisibleWnd(GX_WNDMASK_NONE);
        GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
        GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
        G2_SetBG0Priority(0);
        G2_SetBG1Priority(1);
        G2_BG1Mosaic(FALSE);
        G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                         GX_BG_EXTPLTT_23);
        G2_SetBG1Offset(0, 0);
        G2_SetBG2Priority(2);
        G2_BG2Mosaic(FALSE);
        G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x10000);
        G2_SetBG3Priority(bg3Priority);
        G2_BG3Mosaic(FALSE);
        G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x18000);
        G2_BlendNone();
    }

    template <class T> inline void AllocateMainScreens(T &menu) {
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&menu.mBg1, 1, 0, 24, 0, 0, 0, 0);
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&menu.mBg2, 2, 0, 24, 0, 0, 4, 1);
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&menu.mBg3, 3, 0, 24, 0, 0, 6, 2);
        MI_CpuClearFast(menu.mText, sizeof(menu.mText));
    }

    template <class T> inline void CopyMainGraphics(T &menu) {
        if (menu.mState == 5 || menu.mState == 6 || menu.mState == 10) {
            MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
            MenuManager::GetInstance()->GetMainOam()->Clear();
            MI_CpuCopyFast(menu.mText, menu.mTextChars.GetAddress(), sizeof(menu.mText));
        }
    }

    inline void DeleteCharacters() {
        for (s32 i = 0; i < 3; ++i) {
            if (gCharacterManager->GetCharacter(i + 29)) {
                gCharacterManager->DeleteCharacter(i + 29);
            }
        }
    }

    template <class T> inline void ReleaseMainTiles(T &menu) {
        MenuManager::GetInstance()->GetMainOam()->Clear();
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        menu.mCells.Free();
        menu.mAnimations.Free();
        MenuManager::GetInstance()->GetMainObj()->FreeChars(&menu.mObjChars);
        MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&menu.mObjPalette);
        MenuManager::GetInstance()->GetMainBg()->FreeChars(&menu.mTextChars);
        MenuManager::GetInstance()->GetMainBg()->FreeChars(&menu.mBg2Chars);
        MenuManager::GetInstance()->GetMainBg()->FreeChars(&menu.mBg3Chars);
        MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&menu.mTextPalette);
        MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&menu.mBgPalette);
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&menu.mBg1);
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&menu.mBg2);
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&menu.mBg3);
    }

    template <class T> inline void ReleaseMainResources(T &menu) {
        menu.ClearText();
        MI_CpuCopyFast(menu.mText, menu.mTextChars.GetAddress(), sizeof(menu.mText));
        menu.mMessageBuffer.Free();
        ReleaseMainTiles(menu);
    }

    template <class T> inline void FreeMainGraphics(T &menu) {
        if (menu.mObjChars.IsAllocated()) {
            ReleaseMainResources(menu);
            GX_SetVisiblePlane(GX_PLANEMASK_NONE);
        }
    }

} // namespace MultiMenu
