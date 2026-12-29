#include "Graphics/cFadeManager.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/cFieldMenuMode.hpp"

namespace TownMenu {
    class cTownMenuSub : public cFieldMenuMode {
    public:
        /* 0020 */ cMessage mMessage;
        /* 0048 */ cBuffer mMessageBuffer;
        /* 0054 */ u8 mText[32 * 24 * 32];
        /* 6054 */ cNtrObjChrVrmBlk mObjChars;
        /* 6078 */ cNtrPltRamBlk mObjPalette;
        /* 6098 */ MenuCells mCells;
        /* 60B0 */ MenuAnimations mAnimations;
        /* 60C8 */ cNtrPltRamBlk mTextPalette;
        /* 60E8 */ cNtrBgChrVrmBlk mTextChars;
        /* 610C */ cNtrBgScrVrmBlk mBg1;
        /* 6138 */ cNtrBgChrVrmBlk mTownChars;
        /* 615C */ cNtrPltRamBlk mTownPalette;
        /* 617C */ cNtrBgScrVrmBlk mBg2;
        /* 61A8 */ cNtrPltRamMngr mExtPalette;
        /* 61D4 */ cNtrBgChrVrmBlk mBgChars;
        /* 61F8 */ cNtrPltRamBlk mBgPalette;
        /* 6218 */ cNtrBgScrVrmBlk mBg3;
        /* 6244 */

        cTownMenuSub();
        virtual ~cTownMenuSub();
        virtual void vfunc_08();
        virtual void vfunc_0C();
        virtual void vfunc_10();
        virtual void vfunc_18();
        virtual void vfunc_1C();
        virtual void vfunc_20(s32 arg);
        virtual s32 vfunc_2C(fx32 step);
        virtual s32 vfunc_30();
        virtual s32 vfunc_5C(MenuTouch *touch, s32 result);

        void InitGraphics();
        void func_ov060_0215b630();
        void func_ov060_0215b634();
        void ClearText();
        void LoadPalette(cNtrPltRamBlk *block, const char *path);
    };

    cTownMenuSub::cTownMenuSub() :
        mMessage(64 * data_020ddb30->GetTextCapacityMultiplier()),
        mMessageBuffer(0),
        mExtPalette(true) {
        mMenuId     = 8;
        mNextMenuId = 8;
        mState      = 0;
    }

    cTownMenuSub::~cTownMenuSub() {
        this->vfunc_1C();
    }

    void cTownMenuSub::vfunc_08() {
        if (mState != 0) {
            return;
        }
        GX_SetBankForSubBG(GX_VRAM_SUB_BG_128_C);
        GX_SetBankForSubBGExtPltt(GX_VRAM_SUB_BGEXTPLTT_0123_H);
        cMenuManager::GetInstance()->GetSubBg()->Init(GX_VRAM_SUB_BG_128_C, 0);
        this->InitGraphics();
        this->vfunc_0C();
        this->vfunc_10();
        mState  = 6;
        mRedraw = true;
    }

    void cTownMenuSub::InitGraphics() {
        mExtPalette.Init(4);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        GXS_SetVisibleWnd(GX_WNDMASK_NONE);
        GXS_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
        GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
        G2S_SetBG0Priority(0);
        G2S_SetBG1Priority(1);
        G2S_BG1Mosaic(FALSE);
        G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                          GX_BG_EXTPLTT_23);
        G2S_SetBG1Offset(0, 0);
        G2S_SetBG2Priority(3);
        G2S_BG2Mosaic(FALSE);
        G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_256, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x14000);
        G2S_SetBG2Offset(0, 0);
        G2S_SetBG3Priority(2);
        G2S_BG3Mosaic(FALSE);
        G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x10000);
        G2S_SetBG3Offset(0, 0);
        G2S_BlendNone();
    }

    void cTownMenuSub::vfunc_0C() {
        cMenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
        cMenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 1, 5, 2);
        cMenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 1);
        MI_CpuClearFast(mText, sizeof(mText));
    }

    // The original assumes that the current map belongs to one of these five towns.
#define TOWN_BG_PATH(path, ext)                                                   \
    switch (cMenuManager::GetInstance()->GetTownIndex(data_020ddb30->mMapType)) { \
        case 0:                                                                   \
            path = data_020ddb30->Get2DPath("/town_menu/bg/sis1924_" ext ".bin"); \
            break;                                                                \
        case 1:                                                                   \
            path = data_020ddb30->Get2DPath("/town_menu/bg/sis1922_" ext ".bin"); \
            break;                                                                \
        case 2:                                                                   \
            path = data_020ddb30->Get2DPath("/town_menu/bg/sis1920_" ext ".bin"); \
            break;                                                                \
        case 3:                                                                   \
            path = data_020ddb30->Get2DPath("/town_menu/bg/sis1926_" ext ".bin"); \
            break;                                                                \
        case 4:                                                                   \
            path = data_020ddb30->Get2DPath("/town_menu/bg/sis1928_" ext ".bin"); \
            break;                                                                \
    }

    void cTownMenuSub::vfunc_10() {
        MI_CpuClear8((void *) HW_DB_BG_PLTT, HW_DB_BG_PLTT_SIZE);
        cMenuManager::GetInstance()->GetSubBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
        cMenuManager::GetInstance()->GetSubOam()->Clear();
        MI_CpuCopyFast(cMenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
        {
            MenuCharacters chars;
            chars.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis152e_fld_obj.NCGR"));
            LoadObjChars(cMenuManager::GetInstance()->GetSubObj(), &mObjChars, &chars);
        }
        {
            MenuPalette palette;
            palette.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis152e_fld_obj.NCLR"));
            LoadObjPalette(cMenuManager::GetInstance()->GetSubObjPalette(), &mObjPalette, &palette);
        }
        mCells.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis152e_fld_obj.NCER"));
        mAnimations.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis152e_fld_obj.NANR"));

        cBuffer buffer(0);
        {
            buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1500_menu_bg_ncl.bin"));
            cNcl palette(buffer.mData);
            u32 size = palette.GetSize();
            cMenuManager::GetInstance()->GetSubBgPalette()->Allocate(&mBgPalette, size);
            MI_CpuCopyFast(palette.GetColors(), mBgPalette.GetAddress(), size);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1500_menu_bg_ncg.bin"));
            cNcg chars(buffer.mData);
            u32 size = chars.GetSize();
            cMenuManager::GetInstance()->GetSubBg()->AllocateChars(&mBgChars, 8, size);
            MI_CpuCopyFast(chars.GetTiles(), mBgChars.GetAddress(), size);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1960_text_bg1_nsc.bin"));
            cNsc map(buffer.mData);
            CopyBgScreen(map, mBg3, mBgChars, mBgPalette, 3);
        }

        {
            const char *path;
            TOWN_BG_PATH(path, "ncl");
            buffer.Load(path);
            cNcl palette(buffer.mData);
            u32 size = palette.GetSize();
            mExtPalette.AllocatePalettes(&mTownPalette, 1);
            DC_FlushRange(palette.GetColors(), size);
            GXS_BeginLoadBGExtPltt();
            GXS_LoadBGExtPltt(palette.GetColors(), (u32) mTownPalette.GetAddress(), size);
            GXS_EndLoadBGExtPltt();
        }
        {
            const char *path;
            TOWN_BG_PATH(path, "ncg");
            buffer.Load(path);
            cNcg chars(buffer.mData);
            u32 size = chars.GetSize();
            cMenuManager::GetInstance()->GetSubBg()->AllocateChars(&mTownChars, 4, size);
            MI_CpuCopyFast(chars.GetTiles(), mTownChars.GetAddress(), size);
        }
        {
            const char *path;
            TOWN_BG_PATH(path, "nsc");
            buffer.Load(path);
            u16 tile   = mTownChars.GetTileOffset(2);
            u8 palette = mTownPalette.mFirstPalette;
            cNsc map(buffer.mData);
            map.CopyRect(mBg2.GetAddress(), 0, 0, mBg2.mWidth, 0, 0, map.mData->mWidth, map.mData->mHeight, tile, palette);
        }

        this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
        u16 *map = (u16 *) mBg1.GetAddress();
        u16 tile = mTextChars.GetTileOffset(1) | (mTextPalette.mFirstPalette << 12);
        for (u16 i = 0; i < 32 * 24; ++i) {
            map[i] = i + tile;
        }

        if (mMessageBuffer.mData == NULL) {
            mMessageBuffer.func_02040528(data_020ddb30->GetLocalizedPath("msg_multiPlay.msg", 0));
            mMessage.SetData(mMessageBuffer.mData);
            mMessage.SetMessage(0);
            mMessage.mLineSpacing = 4;
        }
    }

#undef TOWN_BG_PATH

    s32 cTownMenuSub::vfunc_2C(fx32 step) {
        switch (mState) {
            case 0:
                this->vfunc_08();
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 9:
            case 10:
                break;
            case 7:
                mState = 8;
                break;
            case 8:
                return 60;
        }
        return 8;
    }

    s32 cTownMenuSub::vfunc_5C(MenuTouch *touch, s32 result) {
        if (cFadeManager::GetInstance()->mFading) {
            result = 0;
        }
        return result;
    }

    s32 cTownMenuSub::vfunc_30() {
        switch (mState) {
            case 8:
                return 1;
            case 4:
            case 5:
            case 6:
                if (mRedraw) {
                    this->ClearText();
                    this->func_ov060_0215b630();
                    mRedraw = false;
                }
                this->func_ov060_0215b634();
                break;
            case 9:
            case 10:
                break;
        }
        return 0;
    }

    void cTownMenuSub::func_ov060_0215b630() {}
    void cTownMenuSub::func_ov060_0215b634() {}

    void cTownMenuSub::vfunc_20(s32 arg) {
        if (mState == 5 || mState == 6 || mState == 10) {
            MI_CpuCopyFast(cMenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
            cMenuManager::GetInstance()->GetSubOam()->Clear();
            MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        }
    }

    void cTownMenuSub::vfunc_1C() {
        this->vfunc_18();
    }

    void cTownMenuSub::vfunc_18() {
        if (mObjChars.IsAllocated()) {
            this->ClearText();
            MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
            mMessageBuffer.Free();
            cMenuManager::GetInstance()->GetSubOam()->Clear();
            MI_CpuCopyFast(cMenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
            mCells.Free();
            mAnimations.Free();
            cMenuManager::GetInstance()->GetSubObj()->FreeChars(&mObjChars);
            cMenuManager::GetInstance()->GetSubObjPalette()->FreePalette(&mObjPalette);
            mExtPalette.Clear();
            cMenuManager::GetInstance()->GetSubBg()->FreeChars(&mTextChars);
            cMenuManager::GetInstance()->GetSubBg()->FreeChars(&mTownChars);
            cMenuManager::GetInstance()->GetSubBg()->FreeChars(&mBgChars);
            cMenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mTextPalette);
            cMenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mTownPalette);
            cMenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mBgPalette);
            cMenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg1);
            cMenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg2);
            cMenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg3);
            GXS_SetVisiblePlane(GX_PLANEMASK_NONE);
        }
        if (mNextMenuId == 0) {
            GX_DisableBankForSubBGExtPltt();
            GX_SetBankForSubBG(GX_VRAM_SUB_BG_32_H);
            cMenuManager::GetInstance()->GetSubBg()->Init(GX_VRAM_SUB_BG_32_H, 0);
        }
    }

    void cTownMenuSub::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    void cTownMenuSub::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadSubPalette(block, path);
    }
} // namespace TownMenu
