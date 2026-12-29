#include "Character/cCharacterManager.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/Renderer.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Graphics/cNtrPack.hpp"
#include "Map/FieldController.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/ShortcutManager.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Scene/cBase3DScene.hpp"
#include "Script/CFlag.hpp"
#include "Sound/SoundManager.hpp"
#include "System/Memory.hpp"
#include "System/Pad.hpp"
#include "System/SaveManager.hpp"
#include "System/Touch.hpp"
#include "System/cTaskID.hpp"
#include "System/cTaskManager.hpp"
#include "Text/CFontManager.hpp"

#include <nnsys/g2d/g2d_CellTransferManager.h>
#include <stdio.h>
#include <string.h>

extern "C" void HaltSystem();

class cTitle : public cBase3DScene {
public:
    struct Button {
        /* 00 */ u8 x;
        /* 01 */ u8 y;
        /* 02 */ u8 width;
        /* 03 */ u8 height;
        /* 04 */
    };
    /* 01D8 */ cNtrPack mBackgrounds;
    /* 020C */ cNtrPack mObjects;
    /* 0240 */ cNtrObjChrVrmBlk mMainObjChars;
    /* 0264 */ cNtrPltRamBlk mMainObjPalette;
    /* 0284 */ MenuCells mMainCells;
    /* 029C */ MenuAnimations mMainAnimations;
    /* 02B4 */ cNtrObjChrVrmBlk mSubObjChars;
    /* 02D8 */ cNtrPltRamBlk mSubObjPalette;
    /* 02F8 */ MenuCells mSubCells;
    /* 0310 */ MenuAnimations mSubAnimations;
    /* 0328 */ cG2DCellAnim mPrompt;
    /* 0394 */ cG2DCellAnim mLogo;
    /* 0400 */ cG2DCellAnim mButtons[3];
    /* 0544 */ cG2DCellAnim mIntro;
    /* 05B0 */ cG2DCellAnim mIntroOverlay;
    /* 061C */ cG2DCellAnim mSubAnimation;
    /* 0688 */ s32 mIntroState;
    /* 068C */ float mScale;
    /* 0690 */ float mAlphaTime;
    /* 0694 */ s32 mIntroIndex;
    /* 0698 */ s32 mSelection;
    /* 069C */ BOOL mSkip;
    /* 06A0 */ cNtrBgScrVrmBlk mMainBg1;
    /* 06CC */ cNtrBgScrVrmBlk mMainBg2;
    /* 06F8 */ cNtrBgScrVrmBlk mMainBg3;
    /* 0724 */ cNtrBgChrVrmBlk mMainChars;
    /* 0748 */ cNtrPltRamBlk mMainPalette;
    /* 0768 */ cNtrBgScrVrmBlk mSubBg0;
    /* 0794 */ cNtrBgScrVrmBlk mSubBg1;
    /* 07C0 */ cNtrBgScrVrmBlk mSubBg2;
    /* 07EC */ cNtrBgScrVrmBlk mSubBg3;
    /* 0818 */ cNtrBgChrVrmBlk mSubChars;
    /* 083C */ cNtrPltRamBlk mSubPalette;
    /* 085C */ s32 mState;
    /* 0860 */ fx32 mTimer;
    /* 0864 */ BOOL mCanContinue;
    /* 0868 */ BOOL mCanLoad;
    /* 086C */ float mScroll;
    /* 0870 */ cMessage mMessage;
    /* 0898 */ cBuffer mMessageBuffer;
    /* 08A4 */ cNtrPltRamBlk mTextPalette;
    /* 08C4 */ cNtrBgChrVrmBlk mTextChars;
    /* 08E8 */ u8 mText[32 * 24 * 32];
    /* 68E8 */

    cTitle();
    virtual ~cTitle();
    virtual void WaitVBlank(s32 count);
    virtual int Init();
    virtual void Update();
    virtual void Draw();
    virtual int Exit();

    int ShowCardError();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void DrawMessage(void *tiles, u16 stride, cMessage *message, u16 x, u16 y, int font);
    bool UpdateIntro(int index);
    bool HitTest(const MenuTouch *touch, const Button *button);
};

static s16 sMessageCount  = 4;
static char sJpNewGame[]  = "\xE3\x81\xAF\xE3\x81\x98\xE3\x82\x81\xE3\x81\x8B\xE3\x82\x89";
static char sJpLoadGame[] = "\xE3\x81\xA4\xE3\x81\xA5\xE3\x81\x8D\xE3\x81\x8B\xE3\x82\x89";
static char sJpContinue[] = "\xE3\x82\xB3\xE3\x83\xB3\xE3\x83\x86\xE3\x82\xA3\xE3\x83\x8B\xE3\x83\xA5\xE3\x83\xBC";
static char sJpCardError[] =
    "\xE3\x82\xAB\xE3\x83\xBC\xE3\x83\x89\xE3\x81\x8C\xE6\xAD\xA3\xE5\xB8\xB8\xE3\x81\xAB\xE5\xB7\xAE\xE3\x81\x95\xE3\x81\xA3"
    "\xE3\x81\xA6\xE3\x81\xAA\xE3\x81\x84\x0A\xE5\x8F\xAF\xE8\x83\xBD\xE6\x80\xA7\xE3\x81\x8C\xE3\x81\x82\xE3\x82\x8A\xE3\x81"
    "\xBE\xE3\x81\x99\xE3\x80\x82\x0A\xE9\x9B\xBB\xE6\xBA\x90\xE3\x82\x92\xE5\x88\x87\xE3\x81\xA3\xE3\x81\xA6\xE3\x82\xAB\xE3"
    "\x83\xBC\xE3\x83\x89\xE3\x82\x92\x0A\xE5\xB7\xAE\xE3\x81\x97\xE8\xBE\xBC\xE3\x81\xBF\xE7\x9B\xB4\xE3\x81\x97\xE3\x81\xA6"
    "\xE3\x81\x8F\xE3\x81\xA0\xE3\x81\x95\xE3\x81\x84\xE3\x80\x82";
static char sEnContinue[]  = "Continue";
static char sKrLoadGame[]  = "\xEA\xB7\x80\xEB\x8C\x81\xEB\x93\xB1";
static char sEnNewGame[]   = "New Game";
static char sEnCardError[] = "The save data could not\nbe accessed. Please\nturn the power off and\nreinsert the DS Card.";
static char sKrNewGame[]   = "\xEC\xB4\x88\xEB\xB6\x80\xED\x84\xB0";
static char sEnLoadGame[]  = "Load Game";
static char sKrContinue[]  = "\xEC\xBD\x98\xED\x8B\xB0\x20\xEB\x89\xB4";
static char sKrCardError[] =
    "\xE3\x82\xAB\xE3\x83\xBC\xE3\x83\x89\xE3\x81\x8C\xE6\xAD\xA3\xE5\xB8\xB8\xE3\x81\xAB\xE5\xB7\xAE\xE3\x81\x95\xE3\x81\xA3"
    "\xE3\x81\xA6\xE3\x81\xAA\xE3\x81\x84\x0A\xE5\x8F\xAF\xE8\x83\xBD\xE6\x80\xA7\xE3\x81\x8C\xE3\x81\x82\xE3\x82\x8A\xE3\x81"
    "\xBE\xE3\x81\x99\xE3\x80\x82\x0A\xE9\x9B\xBB\xE6\xBA\x90\xE3\x82\x92\xE5\x88\x87\xE3\x81\xA3\xE3\x81\xA6\xE3\x82\xAB\xE3"
    "\x83\xBC\xE3\x83\x89\xE3\x82\x92\x0A\xE5\xB7\xAE\xE3\x81\x97\xE8\xBE\xBC\xE3\x81\xBF\xE7\x9B\xB4\xE3\x81\x97\xE3\x81\xA6"
    "\xE3\x81\x8F\xE3\x81\xA0\xE3\x81\x95\xE3\x81\x84\xE3\x80\x82";
static const char *sMessages[] = {sJpNewGame,   sJpLoadGame, sJpContinue, sJpCardError, sEnNewGame,   sEnLoadGame, sEnContinue,
                                  sEnCardError, sKrNewGame,  sKrLoadGame, sKrContinue,  sKrCardError, NULL};

void CreateTitle() {
    cTaskManager::GetInstance()->mNextTask = new(0, NULL, 0) cTitle();
}

cTitle::cTitle() :
    mMessage(128),
    mMessageBuffer(0) {}

cTitle::~cTitle() {
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mTextChars);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mTextPalette);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mMainPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mMainChars);
    MenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mSubPalette);
    MenuManager::GetInstance()->GetSubBg()->FreeChars(&mSubChars);
    MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mMainObjPalette);
    MenuManager::GetInstance()->GetMainObj()->FreeChars(&mMainObjChars);
    MenuManager::GetInstance()->GetSubObjPalette()->FreePalette(&mSubObjPalette);
    MenuManager::GetInstance()->GetSubObj()->FreeChars(&mSubObjChars);
    mBackgrounds.Free();
    mObjects.Free();
}

int cTitle::Init() {
    MakeCurrent();
    InitGraphics();
    InitScene();
    LoadData();
    MenuManager::GetInstance()->LoadStatusMenus();
    GX_SetPower(GX_POWER_ALL);
    DisableVramBanks();
    SaveManager::GetInstance()->Start(10);
    while (SaveManager::GetInstance()->mOperation != SaveManager::IDLE) {
        cTaskManager::GetInstance()->GetThread()->Sleep();
        SaveManager::GetInstance()->Update();
    }
    switch (SaveManager::GetInstance()->mResult) {
        case SaveManager::EMPTY:
            mCanContinue = FALSE;
            break;
        case SaveManager::NO_RESPONSE:
            ShowCardError();
            break;
        default:
            mCanContinue = TRUE;
            break;
    }
    mCanLoad = FALSE;
    SaveManager::GetInstance()->Start(8);
    while (SaveManager::GetInstance()->mOperation != SaveManager::IDLE) {
        cTaskManager::GetInstance()->GetThread()->Sleep();
        SaveManager::GetInstance()->Update();
    }
    switch (SaveManager::GetInstance()->mResult) {
        case SaveManager::EMPTY:
            break;
        case SaveManager::NO_RESPONSE:
            ShowCardError();
            break;
        default:
            mCanLoad = TRUE;
            break;
    }
    SaveManager::GetInstance()->Start(9);
    while (SaveManager::GetInstance()->mOperation != SaveManager::IDLE) {
        cTaskManager::GetInstance()->GetThread()->Sleep();
        SaveManager::GetInstance()->Update();
    }
    switch (SaveManager::GetInstance()->mResult) {
        case SaveManager::EMPTY:
            break;
        case SaveManager::NO_RESPONSE:
            ShowCardError();
            break;
        default:
            mCanLoad = TRUE;
            break;
    }
    GX_SetBankForSubBG(GX_VRAM_SUB_BG_128_C);
    GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_128_D);
    GX_SetBankForBG(GX_VRAM_BG_256_AB);
    GX_SetBankForOBJ(GX_VRAM_OBJ_96_EFG);
    MenuManager::GetInstance()->InitVram(GX_VRAM_BG_256_AB, GX_VRAM_OBJ_96_EFG, GX_VRAM_SUB_BG_128_C, GX_VRAM_SUB_OBJ_128_D);

    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_64K);
    G2_SetBG1Priority(1);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(2);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x00000);
    G2_SetBG2Offset(0, 0);
    G2_SetBG3Priority(3);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_256, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x08000);
    G2_SetBG3Offset(0, 0);
    G2_BlendNone();
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mMainBg1, 1, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mMainBg2, 2, 0, 24, 0, 0, 0, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mMainBg3, 3, 0, 32, 0, 1, 2, 2);

    GXS_SetGraphicsMode(GX_BGMODE_0);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2S_SetBG1Priority(1);
    G2S_BG1Mosaic(FALSE);
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x00000,
                      GX_BG_EXTPLTT_23);
    G2S_SetBG1Offset(0, 0);
    // The game sets BG1's priority twice.
    G2S_SetBG1Priority(2);
    G2S_BG2Mosaic(FALSE);
    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x00000);
    G2S_SetBG2Offset(0, 0);
    G2S_SetBG3Priority(3);
    G2S_BG3Mosaic(FALSE);
    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_256, GX_BG_SCRBASE_0x1800, GX_BG_CHARBASE_0x00000);
    G2S_SetBG3Offset(0, 0);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mSubBg1, 1, 0, 24, 0, 0, 0, 1);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mSubBg2, 2, 0, 24, 0, 0, 0, 2);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mSubBg3, 3, 0, 24, 0, 1, 0, 3);

    G2_SetBlendAlpha(0, 15, 4, 12);
    G2S_SetBlendAlpha(0, 15, 4, 12);
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MI_CpuClear8((void *) HW_DB_BG_PLTT, HW_DB_BG_PLTT_SIZE);
    MI_CpuClear8(G2S_GetBG1CharPtr(), 32 * 24 * 32);
    MI_CpuClear8(G2S_GetBG2CharPtr(), 32 * 24 * 32);
    MI_CpuClear8(G2S_GetBG3CharPtr(), 32 * 24 * 64);
    MI_CpuClear8(G2S_GetBG0ScrPtr(), 0x1800);
    MI_CpuClear8(G2_GetBG1CharPtr(), 32 * 24 * 32);
    MI_CpuClear8(G2_GetBG3CharPtr(), 32 * 32 * 64);
    MI_CpuClear8(G2_GetBG1ScrPtr(), 0x1000);
    MI_CpuClear8(G2_GetBG3ScrPtr(), 0x800);
    mBackgrounds.Load(data_020ddb30->Get2DPath("/title/bg/titlebg.ntrp"));
    mObjects.Load(data_020ddb30->Get2DPath("/title/obj/titleobj.ntrp"));
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
    MenuManager::GetInstance()->GetMainBgPalette()->Allocate(&mMainPalette, 480);
    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    if (!mMessageBuffer.mData) {
        mMessageBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_restart.msg", 0));
        mMessage.SetData(mMessageBuffer.mData);
        mMessage.SetMessage(0);
        mMessage.mLineSpacing = 4;
    }
    u16 *map = (u16 *) mMainBg1.GetAddress();
    u16 tile = mTextChars.GetTileOffset(1) | (mTextPalette.mFirstPalette << 12);
    for (u16 i = 0; i < 32 * 24; ++i) {
        map[i] = i + tile;
    }
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mMainPalette);
    memset(mText, 0, sizeof(mText));

    if (data_020ddb30->mFlags->Test(GameData::FLAG_SKIP_TITLE_INTRO)) {
        data_020ddb30->mFlags->Clear(GameData::FLAG_SKIP_TITLE_INTRO);
        {
            cNcl palette(mBackgrounds.GetColors(6));
            s32 size = palette.GetSize();
            MenuManager::GetInstance()->GetMainBgPalette()->Allocate(&mMainPalette, size);
            MI_CpuCopyFast(palette.GetColors(), mMainPalette.GetAddress(), size);
            cNcg chars(mBackgrounds.GetTiles(6));
            size = chars.GetSize();
            MenuManager::GetInstance()->GetMainBg()->AllocateChars(&mMainChars, 8, size);
            MI_CpuCopyFast(chars.GetTiles(), mMainChars.GetAddress(), size);
            cNsc map(mBackgrounds.GetScreen(6));
            CopyBgScreen(map, mMainBg3, mMainChars, mMainPalette, 3);
            MenuCharacters objChars;
            MenuPalette objPalette;
            objChars.LoadData(mObjects.GetCharacters(0));
            objPalette.LoadData(mObjects.GetPalette(0));
            NNSG2dCharacterData *data = objChars.mData;
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mMainObjChars, data);
            NNSG2dPaletteData *colors = objPalette.mData;
            void *file                = objPalette.mBuffer.mData;
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mMainObjPalette, file, colors);
            mMainCells.LoadData(mObjects.GetCells(0));
            mMainAnimations.LoadData(mObjects.GetAnimations(0));
            mPrompt.Init(mMainCells.mData, mMainAnimations.mData, NULL);
            mPrompt.SetSequence(0, true);
            mLogo.Init(mMainCells.mData, mMainAnimations.mData, NULL);
            mLogo.SetSequence(1, true);
            mButtons[0].Init(mMainCells.mData, mMainAnimations.mData, NULL);
            mButtons[0].SetSequence(2, true);
            mButtons[1].Init(mMainCells.mData, mMainAnimations.mData, NULL);
            mButtons[1].SetSequence(3, true);
            mButtons[2].Init(mMainCells.mData, mMainAnimations.mData, NULL);
            mButtons[2].SetSequence(4, true);
        }
        {
            cNcl palette(mBackgrounds.GetColors(5));
            s32 size = palette.GetSize();
            MenuManager::GetInstance()->GetSubBgPalette()->Allocate(&mSubPalette, size);
            MI_CpuCopyFast(palette.GetColors(), mSubPalette.GetAddress(), size);
            cNcg chars(mBackgrounds.GetTiles(5));
            size = chars.GetSize();
            MenuManager::GetInstance()->GetSubBg()->AllocateChars(&mSubChars, 8, size);
            MI_CpuCopyFast(chars.GetTiles(), mSubChars.GetAddress(), size);
            cNsc map(mBackgrounds.GetScreen(5));
            CopyBgScreen(map, mSubBg3, mSubChars, mSubPalette, 3);
            MenuCharacters objChars;
            MenuPalette objPalette;
            objChars.LoadData(mObjects.GetCharacters(6));
            objPalette.LoadData(mObjects.GetPalette(6));
            NNSG2dCharacterData *data = objChars.mData;
            LoadObjChars(MenuManager::GetInstance()->GetSubObj(), &mSubObjChars, data);
            NNSG2dPaletteData *colors = objPalette.mData;
            void *file                = objPalette.mBuffer.mData;
            LoadObjPalette(MenuManager::GetInstance()->GetSubObjPalette(), &mSubObjPalette, file, colors);
            mSubCells.LoadData(mObjects.GetCells(6));
            mSubAnimations.LoadData(mObjects.GetAnimations(6));
            mSubAnimation.Init(mSubCells.mData, mSubAnimations.mData, NULL);
            mSubAnimation.SetSequence(1, true);
        }
        FadeManager::GetInstance()->FadeIn(true, true, 15);
        mState = 0x100;
    } else {
        if (data_020ddb30->mLanguage == 1) {
            mState = 0xF0;
        } else {
            mState = 0;
        }
    }
    mTimer                                      = 0;
    mIntroState                                 = 0;
    mIntroIndex                                 = 0;
    mScale                                      = 1.0f;
    mAlphaTime                                  = 0;
    mSelection                                  = -1;
    mSkip                                       = FALSE;
    mScroll                                     = 0;
    cTaskManager::GetInstance()->mHalfFrameRate = false;
    return 0;
}

int cTitle::ShowCardError() {
    GX_SetBankForSubBG(GX_VRAM_SUB_BG_128_C);
    GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_128_D);
    GX_SetBankForBG(GX_VRAM_BG_256_AB);
    GX_SetBankForOBJ(GX_VRAM_OBJ_16_F);
    MenuManager::GetInstance()->InitVram(GX_VRAM_BG_256_AB, GX_VRAM_OBJ_16_F, GX_VRAM_SUB_BG_128_C, GX_VRAM_SUB_OBJ_128_D);

    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG1);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG1Priority(1);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(2);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x00000);
    G2_SetBG2Offset(0, 0);
    G2_SetBG3Priority(3);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_256, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x08000);
    G2_SetBG3Offset(0, 0);
    G2_BlendNone();
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mMainBg1, 1, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mMainBg2, 2, 0, 24, 0, 0, 0, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mMainBg3, 3, 0, 32, 0, 1, 2, 2);

    GXS_SetGraphicsMode(GX_BGMODE_0);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG1);
    GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2S_SetBG1Priority(1);
    G2S_BG1Mosaic(FALSE);
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x00000,
                      GX_BG_EXTPLTT_23);
    G2S_SetBG1Offset(0, 0);
    // The game sets BG1's priority twice.
    G2S_SetBG1Priority(2);
    G2S_BG2Mosaic(FALSE);
    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x00000);
    G2S_SetBG2Offset(0, 0);
    G2S_SetBG3Priority(3);
    G2S_BG3Mosaic(FALSE);
    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_256, GX_BG_SCRBASE_0x1800, GX_BG_CHARBASE_0x00000);
    G2S_SetBG3Offset(0, 0);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mSubBg1, 1, 0, 24, 0, 0, 0, 1);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mSubBg2, 2, 0, 24, 0, 0, 0, 2);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mSubBg3, 3, 0, 24, 0, 1, 0, 3);

    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MI_CpuClear8((void *) HW_DB_BG_PLTT, HW_DB_BG_PLTT_SIZE);
    MI_CpuClear8(G2_GetBG1CharPtr(), 32 * 24 * 32);
    MI_CpuClear8(G2_GetBG2CharPtr(), 32 * 24 * 32);
    MI_CpuClear8(G2_GetBG3CharPtr(), 32 * 24 * 64);
    MI_CpuClear8(G2_GetBG1ScrPtr(), 0x2000);
    MI_CpuClear8(G2S_GetBG1CharPtr(), 32 * 24 * 32);
    MI_CpuClear8(G2S_GetBG2CharPtr(), 32 * 24 * 32);
    MI_CpuClear8(G2S_GetBG3CharPtr(), 32 * 24 * 64);
    MI_CpuClear8(G2S_GetBG1ScrPtr(), 0x2000);

    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    if (!mMessageBuffer.mData) {
        mMessageBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_restart.msg", 0));
        mMessage.SetData(mMessageBuffer.mData);
        mMessage.SetMessage(0);
        mMessage.mLineSpacing = 4;
    }
    InitTextMap(mMainBg1, mTextChars, mTextPalette, 1);
    memset(mText, 0, sizeof(mText));
    mMessage.Format((sMessages + 3)[sMessageCount * data_020ddb30->mLanguage]);
    DrawMessage(mText, 32, &mMessage, 24, 64, 0);
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    MI_CpuClear8((void *) HW_BG_PLTT, 2);
    MI_CpuClear8((void *) HW_DB_BG_PLTT, 2);
    FadeManager::GetInstance()->FadeIn(true, true, 20);
    for (int i = 0; i < 25; ++i) {
        cTaskManager::GetInstance()->GetThread()->Sleep();
    }
    HaltSystem();
    return 0;
}

void cTitle::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cTitle::DrawMessage(void *tiles, u16 stride, cMessage *message, u16 x, u16 y, s32 font) {
    s32 i;
    Font *face = &CFontManager::GetInstance()->mFonts[font];
    u16 start  = x;
    message->SetPosition(0);
    for (i = 0; i < message->mLength; ++i) {
        u16 c = message->GetChar(true);
        if (c == 0) {
            return;
        }
        if (c == '\n' || x >= 256) {
            x = start;
            y += message->mLineSpacing + 12;
            if (y >= 192) {
                return;
            }
            if (c == '\n') {
                continue;
            }
        }
        x += face->DrawChar(tiles, stride, c, x, y, 1);
    }
}

int cTitle::Exit() {
    FadeManager::GetInstance()->FadeOut(true, true, 0, 30);
    return 0;
}

void cTitle::Update() {
    MenuTouch touch;
    GetTouch(&touch);
    switch (mState) {
        case 0xf0:
            MI_CpuClear8((void *) HW_DB_BG_PLTT, HW_DB_BG_PLTT_SIZE);
            MI_CpuClear8(G2S_GetBG3CharPtr(), 32 * 24 * 64);
            MI_CpuClear8(G2_GetBG3CharPtr(), 32 * 32 * 64);
            *(u16 *) HW_BG_PLTT = GX_RGB(31, 31, 31);
            {
                cNcl palette(mBackgrounds.GetColors(2));
                s32 size = palette.GetSize();
                MenuManager::GetInstance()->GetMainBgPalette()->Allocate(&mMainPalette, size);
                MI_CpuCopyFast(palette.GetColors(), mMainPalette.GetAddress(), size);
                cNcg chars(mBackgrounds.GetTiles(2));
                size = chars.GetSize();
                MenuManager::GetInstance()->GetMainBg()->AllocateChars(&mMainChars, 8, size);
                MI_CpuCopyFast(chars.GetTiles(), mMainChars.GetAddress(), size);
                cNsc map(mBackgrounds.GetScreen(2));
                CopyBgScreen(map, mMainBg3, mMainChars, mMainPalette, 3);
            }
            {
                cNcl palette(mBackgrounds.GetColors(3));
                s32 size = palette.GetSize();
                MenuManager::GetInstance()->GetSubBgPalette()->Allocate(&mSubPalette, size);
                MI_CpuCopyFast(palette.GetColors(), mSubPalette.GetAddress(), size);
                cNcg chars(mBackgrounds.GetTiles(3));
                size = chars.GetSize();
                MenuManager::GetInstance()->GetSubBg()->AllocateChars(&mSubChars, 8, size);
                MI_CpuCopyFast(chars.GetTiles(), mSubChars.GetAddress(), size);
                cNsc map(mBackgrounds.GetScreen(3));
                CopyBgScreen(map, mSubBg3, mSubChars, mSubPalette, 3);
            }
            G2_SetBG3Offset(0, 0);
            FadeManager::GetInstance()->FadeIn(true, true, 30);
            ++mState;
            break;
        case 0xf1:
            if (!FadeManager::GetInstance()->mFading) {
                mTimer = 3 * FX32_ONE;
                ++mState;
            }
            break;
        case 0xf2:
            mTimer -= FX32_ONE / 60;
            if (mTimer <= 0 || (mTimer <= FX32_ONE * 3 / 2 &&
                                ((gPadPressed & (PAD_BUTTON_A | PAD_BUTTON_START)) || touch.flags == MenuTouch::Down))) {
                FadeManager::GetInstance()->FadeOut(true, true, 1, 30);
                ++mState;
            }
            break;
        case 0xf3:
            if (!FadeManager::GetInstance()->mFading) {
                MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mMainPalette);
                MenuManager::GetInstance()->GetMainBg()->FreeChars(&mMainChars);
                MenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mSubPalette);
                MenuManager::GetInstance()->GetSubBg()->FreeChars(&mSubChars);
                MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mMainObjPalette);
                MenuManager::GetInstance()->GetMainObj()->FreeChars(&mMainObjChars);
                MenuManager::GetInstance()->GetSubObjPalette()->FreePalette(&mSubObjPalette);
                MenuManager::GetInstance()->GetSubObj()->FreeChars(&mSubObjChars);
                mState = 0x0;
            }
            break;
        case 0x0: {
            cNcl palette(mBackgrounds.GetColors(1));
            s32 size = palette.GetSize();
            MenuManager::GetInstance()->GetMainBgPalette()->Allocate(&mMainPalette, size);
            MI_CpuCopyFast(palette.GetColors(), mMainPalette.GetAddress(), size);
            cNcg chars(mBackgrounds.GetTiles(1));
            size = chars.GetSize();
            MenuManager::GetInstance()->GetMainBg()->AllocateChars(&mMainChars, 8, size);
            MI_CpuCopyFast(chars.GetTiles(), mMainChars.GetAddress(), size);
            cNsc map(mBackgrounds.GetScreen(1));
            CopyBgScreen(map, mMainBg3, mMainChars, mMainPalette, 3);
        }
            {
                cNcl palette(mBackgrounds.GetColors(0));
                s32 size = palette.GetSize();
                MenuManager::GetInstance()->GetSubBgPalette()->Allocate(&mSubPalette, size);
                MI_CpuCopyFast(palette.GetColors(), mSubPalette.GetAddress(), size);
                cNcg chars(mBackgrounds.GetTiles(0));
                size = chars.GetSize();
                MenuManager::GetInstance()->GetSubBg()->AllocateChars(&mSubChars, 8, size);
                MI_CpuCopyFast(chars.GetTiles(), mSubChars.GetAddress(), size);
                cNsc map(mBackgrounds.GetScreen(0));
                CopyBgScreen(map, mSubBg3, mSubChars, mSubPalette, 3);
            }
            G2_SetBG3Offset(0, 0);
            FadeManager::GetInstance()->FadeIn(true, true, 30);
            ++mState;
            break;
        case 0x1:
            if (!FadeManager::GetInstance()->mFading) {
                mTimer = 3 * FX32_ONE;
                ++mState;
            }
            break;
        case 0x2:
            mTimer -= FX32_ONE / 60;
            if (mTimer <= 0 || (((gPadPressed & (PAD_BUTTON_A | PAD_BUTTON_START)) || touch.flags == MenuTouch::Down))) {
                FadeManager::GetInstance()->FadeOut(true, true, 1, 30);
                ++mState;
            }
            break;
        case 0x3:
            if (!FadeManager::GetInstance()->mFading) {
                MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mMainPalette);
                MenuManager::GetInstance()->GetMainBg()->FreeChars(&mMainChars);
                MenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mSubPalette);
                MenuManager::GetInstance()->GetSubBg()->FreeChars(&mSubChars);
                MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mMainObjPalette);
                MenuManager::GetInstance()->GetMainObj()->FreeChars(&mMainObjChars);
                MenuManager::GetInstance()->GetSubObjPalette()->FreePalette(&mSubObjPalette);
                MenuManager::GetInstance()->GetSubObj()->FreeChars(&mSubObjChars);
                mState = 0x10;
            }
            break;
        case 0x10:
            if (!data_020ddbd8->IsBgmPlaying() || data_020ddbd8->GetBgmId(0) != 1) {
                data_020ddbd8->SetBgmVolume(0, 0);
                data_020ddbd8->PlayBgm(1, false);
                data_020ddbd8->SetBgmVolume(127, 60);
            }
            {
                cNcl palette(mBackgrounds.GetColors(4));
                s32 size = palette.GetSize();
                MenuManager::GetInstance()->GetMainBgPalette()->Allocate(&mMainPalette, size);
                MI_CpuCopyFast(palette.GetColors(), mMainPalette.GetAddress(), size);
                cNcg chars(mBackgrounds.GetTiles(4));
                size = chars.GetSize();
                MenuManager::GetInstance()->GetMainBg()->AllocateChars(&mMainChars, 8, size);
                MI_CpuCopyFast(chars.GetTiles(), mMainChars.GetAddress(), size);
                cNsc map(mBackgrounds.GetScreen(4));
                CopyBgScreen(map, mMainBg3, mMainChars, mMainPalette, 3);
            }
            if (data_020ddb30->mLanguage == 1) {
                MI_CpuClear8((void *) HW_DB_BG_PLTT, HW_DB_BG_PLTT_SIZE);
                MI_CpuClear8(G2S_GetBG3CharPtr(), 32 * 24 * 64);
                *(u16 *) HW_DB_BG_PLTT = GX_RGB(31, 31, 31);
                G2_SetBlendAlpha(0, 15, 0, 15);
            } else {
                cNcl palette(mBackgrounds.GetColors(7));
                s32 size = palette.GetSize();
                MenuManager::GetInstance()->GetSubBgPalette()->Allocate(&mSubPalette, size);
                MI_CpuCopyFast(palette.GetColors(), mSubPalette.GetAddress(), size);
                cNcg chars(mBackgrounds.GetTiles(7));
                size = chars.GetSize();
                MenuManager::GetInstance()->GetSubBg()->AllocateChars(&mSubChars, 8, size);
                MI_CpuCopyFast(chars.GetTiles(), mSubChars.GetAddress(), size);
                cNsc map(mBackgrounds.GetScreen(7));
                CopyBgScreen(map, mSubBg3, mSubChars, mSubPalette, 3);
            }
            GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_64K);
            mIntroState = 0;
            mIntroIndex = 0;
            mSkip       = FALSE;
            mScroll     = 0;
            FadeManager::GetInstance()->FadeIn(true, true, 30);
            G2_SetBG3Offset(0, 0);
            ++mState;
            break;
        case 0x11:
            mScroll += 0.2f;
            G2_SetBG3Offset(0, (int) mScroll);
            if (!FadeManager::GetInstance()->mFading) {
                ++mState;
            }
            break;
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
            mScroll += 0.2f;
            G2_SetBG3Offset(0, (int) mScroll);
            if (UpdateIntro(mIntroIndex)) {
                if (mState != 0x16) {
                    if (mSkip) {
                        mState = 0x20;
                    } else {
                        ++mIntroIndex;
                        ++mState;
                    }
                } else {
                    mState = 0x20;
                }
            }
            break;
        case 0x20: {
            cNcl palette(mBackgrounds.GetColors(6));
            s32 size = palette.GetSize();
            MenuManager::GetInstance()->GetMainBgPalette()->Allocate(&mMainPalette, size);
            MI_CpuCopyFast(palette.GetColors(), mMainPalette.GetAddress(), size);
            cNcg chars(mBackgrounds.GetTiles(6));
            size = chars.GetSize();
            MenuManager::GetInstance()->GetMainBg()->AllocateChars(&mMainChars, 8, size);
            MI_CpuCopyFast(chars.GetTiles(), mMainChars.GetAddress(), size);
            cNsc map(mBackgrounds.GetScreen(6));
            CopyBgScreen(map, mMainBg3, mMainChars, mMainPalette, 3);
            MenuCharacters objChars;
            MenuPalette objPalette;
            objChars.LoadData(mObjects.GetCharacters(0));
            objPalette.LoadData(mObjects.GetPalette(0));
            NNSG2dCharacterData *data = objChars.mData;
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mMainObjChars, data);
            NNSG2dPaletteData *colors = objPalette.mData;
            void *file                = objPalette.mBuffer.mData;
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mMainObjPalette, file, colors);
            mMainCells.LoadData(mObjects.GetCells(0));
            mMainAnimations.LoadData(mObjects.GetAnimations(0));
            mPrompt.Init(mMainCells.mData, mMainAnimations.mData, NULL);
            mPrompt.SetSequence(0, true);
            mLogo.Init(mMainCells.mData, mMainAnimations.mData, NULL);
            mLogo.SetSequence(1, true);
            mButtons[0].Init(mMainCells.mData, mMainAnimations.mData, NULL);
            mButtons[0].SetSequence(2, true);
            mButtons[1].Init(mMainCells.mData, mMainAnimations.mData, NULL);
            mButtons[1].SetSequence(3, true);
            mButtons[2].Init(mMainCells.mData, mMainAnimations.mData, NULL);
            mButtons[2].SetSequence(4, true);
        }
            if (data_020ddb30->mLanguage != 1) {
                MenuCharacters objChars;
                MenuPalette objPalette;
                objChars.LoadData(mObjects.GetCharacters(6));
                objPalette.LoadData(mObjects.GetPalette(6));
                NNSG2dCharacterData *data = objChars.mData;
                LoadObjChars(MenuManager::GetInstance()->GetSubObj(), &mSubObjChars, data);
                NNSG2dPaletteData *colors = objPalette.mData;
                void *file                = objPalette.mBuffer.mData;
                LoadObjPalette(MenuManager::GetInstance()->GetSubObjPalette(), &mSubObjPalette, file, colors);
                mSubCells.LoadData(mObjects.GetCells(6));
                mSubAnimations.LoadData(mObjects.GetAnimations(6));
                mSubAnimation.Init(mSubCells.mData, mSubAnimations.mData, NULL);
                mSubAnimation.SetSequence(0, true);
                ++mState;
                FadeManager::GetInstance()->FadeIn(true, false, 15);
            }
            GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
            G2_SetBlendAlpha(0, 15, 0, 15);
            G2_SetBG3Offset(0, 0);
            ++mState;
            break;
        case 0x21:
            if (!FadeManager::GetInstance()->mFading) {
                if (data_020ddb30->mLanguage == 1) {
                    mTimer = FX32_CONST(1.2f);
                    {
                        MenuCharacters objChars;
                        MenuPalette objPalette;
                        objChars.LoadData(mObjects.GetCharacters(6));
                        objPalette.LoadData(mObjects.GetPalette(6));
                        NNSG2dCharacterData *data = objChars.mData;
                        LoadObjChars(MenuManager::GetInstance()->GetSubObj(), &mSubObjChars, data);
                        NNSG2dPaletteData *colors = objPalette.mData;
                        void *file                = objPalette.mBuffer.mData;
                        LoadObjPalette(MenuManager::GetInstance()->GetSubObjPalette(), &mSubObjPalette, file, colors);
                        mSubCells.LoadData(mObjects.GetCells(6));
                        mSubAnimations.LoadData(mObjects.GetAnimations(6));
                        mSubAnimation.Init(mSubCells.mData, mSubAnimations.mData, NULL);
                        mSubAnimation.SetSequence(1, true);
                    }
                    {
                        cNcl palette(mBackgrounds.GetColors(5));
                        s32 size = palette.GetSize();
                        MenuManager::GetInstance()->GetSubBgPalette()->Allocate(&mSubPalette, size);
                        MI_CpuCopyFast(palette.GetColors(), mSubPalette.GetAddress(), size);
                        cNcg chars(mBackgrounds.GetTiles(5));
                        size = chars.GetSize();
                        MenuManager::GetInstance()->GetSubBg()->AllocateChars(&mSubChars, 8, size);
                        MI_CpuCopyFast(chars.GetTiles(), mSubChars.GetAddress(), size);
                        cNsc map(mBackgrounds.GetScreen(5));
                        CopyBgScreen(map, mSubBg3, mSubChars, mSubPalette, 3);
                    }
                    G2S_SetBlendAlpha(0, 15, 0, 15);
                    FadeManager::GetInstance()->FadeIn(true, true, 15);
                } else {
                    mTimer = 30;
                    mSubAnimation.SetSequence(0, true);
                }
                ++mState;
            }
            break;
        case 0x22:
            if (data_020ddb30->mLanguage == 1) {
                if (!FadeManager::GetInstance()->mFading) {
                    if (mTimer <= FX32_ONE) {
                        int alpha = 15 - (int) (15.0f * (mTimer / (float) FX32_ONE));
                        G2S_SetBlendAlpha(0, 15, alpha, 15 - alpha);
                    }
                    mTimer -= FX32_ONE / 60;
                    if (mTimer <= 0.0f) {
                        G2S_BlendNone();
                        G2S_SetBlendAlpha(0, 15, 15, 0);
                        ++mState;
                    }
                }
            } else {
                mTimer -= 1.0f;
                mSubAnimation.Tick(FX32_ONE);
                if (mTimer <= 0.0f) {
                    FadeManager::GetInstance()->FadeOut(false, true, 1, 15);
                    ++mState;
                }
            }
            break;
        case 0x23:
            mTimer -= 1.0f;
            mSubAnimation.Tick(FX32_ONE);
            if (!FadeManager::GetInstance()->mFading) {
                if (data_020ddb30->mLanguage != 1) {
                    cNcl palette(mBackgrounds.GetColors(5));
                    s32 size = palette.GetSize();
                    MenuManager::GetInstance()->GetSubBgPalette()->Allocate(&mSubPalette, size);
                    MI_CpuCopyFast(palette.GetColors(), mSubPalette.GetAddress(), size);
                    cNcg chars(mBackgrounds.GetTiles(5));
                    size = chars.GetSize();
                    MenuManager::GetInstance()->GetSubBg()->AllocateChars(&mSubChars, 8, size);
                    MI_CpuCopyFast(chars.GetTiles(), mSubChars.GetAddress(), size);
                    cNsc map(mBackgrounds.GetScreen(5));
                    CopyBgScreen(map, mSubBg3, mSubChars, mSubPalette, 3);
                    FadeManager::GetInstance()->FadeIn(false, true, 15);
                }
                mSubAnimation.SetSequence(1, true);
                ++mState;
            }
            break;
        case 0x24:
            mSubAnimation.Tick(FX32_ONE);
            if (!FadeManager::GetInstance()->mFading) {
                mState = 0x100;
            }
            break;
        case 0x100:
            if (data_020ddb30->mLanguage == 1) {
                G2S_BlendNone();
                G2S_SetBlendAlpha(0, 15, 15, 0);
            }
            GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
            mTimer = FX32_ONE / 2;
            ++mState;
            break;
        case 0x101: {
            mTimer -= FX32_ONE / 60;
            int alpha = 15 - (int) (15.0f * (mTimer / (float) (FX32_ONE / 2)));
            G2_SetBlendAlpha(0, 15, alpha, 15 - alpha);
            if (mTimer <= 0) {
                G2_SetBlendAlpha(0, 15, 15, 0);
                mTimer = 30 * FX32_ONE;
                if (!data_020ddbd8->IsBgmPlaying() || data_020ddbd8->GetBgmId(0) != 1) {
                    data_020ddbd8->SetBgmVolume(0, 0);
                    data_020ddbd8->PlayBgm(1, false);
                    data_020ddbd8->SetBgmVolume(127, 60);
                }
                mState = 0x110;
            }
            break;
        }
        case 0x110:
            mTimer -= FX32_ONE / 60;
            if (mTimer <= 0) {
                data_020ddbd8->StopBgm(30);
                FadeManager::GetInstance()->FadeOut(true, true, 0, 30);
                ++mState;
            } else if ((gPadPressed & (PAD_BUTTON_A | PAD_BUTTON_START)) || touch.flags == MenuTouch::Down) {
                data_020ddbd8->PlaySound(0);
                mSelection = -1;
                mButtons[0].SetSequence(2, true);
                mButtons[1].SetSequence(3, true);
                mButtons[2].SetSequence(4, true);
                mState = 0x120;
            }
            break;
        case 0x111:
            if (!FadeManager::GetInstance()->mFading) {
                MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mMainPalette);
                MenuManager::GetInstance()->GetMainBg()->FreeChars(&mMainChars);
                MenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mSubPalette);
                MenuManager::GetInstance()->GetSubBg()->FreeChars(&mSubChars);
                MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mMainObjPalette);
                MenuManager::GetInstance()->GetMainObj()->FreeChars(&mMainObjChars);
                MenuManager::GetInstance()->GetSubObjPalette()->FreePalette(&mSubObjPalette);
                MenuManager::GetInstance()->GetSubObj()->FreeChars(&mSubObjChars);
                if (data_020ddb30->mLanguage == 1) {
                    mState = 0xF0;
                } else {
                    mState = 0;
                }
            }
            break;
        case 0x120:
            ++mState;
            break;
        case 0x121: {
            int count     = mCanContinue + 2;
            bool selected = false;
            if (touch.flags == MenuTouch::Down) {
                Button buttons[] = {{96, 88, 64, 16}, {96, 112, 64, 16}, {80, 136, 96, 16}};
                if (HitTest(&touch, &buttons[0])) {
                    if (mSelection == 0) {
                        selected = true;
                    } else {
                        mSelection = 0;
                        mButtons[0].SetSequence(8, true);
                        mButtons[1].SetSequence(3, true);
                        mButtons[2].SetSequence(4, true);
                        data_020ddbd8->PlaySound(3);
                    }
                } else if (mCanLoad && HitTest(&touch, &buttons[1])) {
                    if (mSelection == 1) {
                        selected = true;
                    } else {
                        mSelection = 1;
                        mButtons[0].SetSequence(2, true);
                        mButtons[1].SetSequence(9, true);
                        mButtons[2].SetSequence(4, true);
                        data_020ddbd8->PlaySound(3);
                    }
                } else if (mCanContinue && HitTest(&touch, &buttons[2])) {
                    if (mSelection == 2) {
                        selected = true;
                    } else {
                        mSelection = 2;
                        mButtons[0].SetSequence(2, true);
                        mButtons[1].SetSequence(3, true);
                        mButtons[2].SetSequence(10, true);
                        data_020ddbd8->PlaySound(3);
                    }
                }
            } else if (gPadRepeat & (PAD_KEY_UP | PAD_KEY_LEFT)) {
                s32 old = mSelection;
                if (mSelection == -1) {
                    mSelection = 0;
                } else {
                    if (mSelection > 0) {
                        --mSelection;
                    }
                    if (mSelection == 1 && !mCanLoad) {
                        mSelection = 0;
                    }
                }
                if (old != mSelection) {
                    for (int i = 0; i < 3; ++i) {
                        mButtons[i].SetSequence(mSelection == i ? i + 8 : i + 2, true);
                    }
                    data_020ddbd8->PlaySound(3);
                }
            } else if (gPadRepeat & (PAD_KEY_DOWN | PAD_KEY_RIGHT)) {
                s32 old = mSelection;
                if (mSelection == -1) {
                    mSelection = 0;
                } else {
                    if (mSelection < count - 1) {
                        ++mSelection;
                    }
                    if (mSelection == 1 && !mCanLoad) {
                        mSelection = mCanContinue ? 2 : 0;
                    }
                }
                if (old != mSelection) {
                    for (int i = 0; i < 3; ++i) {
                        mButtons[i].SetSequence(mSelection == i ? i + 8 : i + 2, true);
                    }
                    data_020ddbd8->PlaySound(3);
                }
            } else if ((gPadPressed & PAD_BUTTON_A) && mSelection != -1) {
                selected = true;
            }
            if (selected) {
                if (mSelection == 0) {
                    data_020ddb30->InitUnits();
                    ShortcutManager::GetInstance()->ClearType(3);
                    ShortcutManager::GetInstance()->Set(0, 0, 0, 183, 0, 0, 1);
                    data_020ddb30->mNameEntryType = 1;
                    data_020ddb30->mMode          = 2;
                    cTaskID::GetInstance()->mNext = 5;
                    mButtons[0].SetSequence(5, true);
                    data_020ddbd8->PlaySound(0);
                    mTimer = FX32_CONST(0.3f);
                    data_020ddb30->InitWifiUser();
                    ++mState;
                } else if (mSelection == 1) {
                    mButtons[1].SetSequence(6, true);
                    MenuManager::GetInstance()->mTransition            = 8;
                    MenuManager::GetInstance()->mMainMenu->mNextMenuId = 34;
                    MenuManager::GetInstance()->mMainMenu->mState      = 7;
                    MenuManager::GetInstance()->mSubMenu->mNextMenuId  = 1;
                    MenuManager::GetInstance()->mSubMenu->mState       = 7;
                    data_020ddbbc->SetMode(FieldController::MODE_MENU);
                    data_020ddb30->mMode          = 6;
                    cTaskID::GetInstance()->mNext = 3;
                    data_020ddbd8->PlaySound(0);
                    mTimer = FX32_CONST(0.3f);
                    ++mState;
                } else if (mSelection == 2) {
                    mButtons[2].SetSequence(7, true);
                    MenuManager::GetInstance()->mTransition            = 8;
                    MenuManager::GetInstance()->mMainMenu->mNextMenuId = 33;
                    MenuManager::GetInstance()->mMainMenu->mState      = 7;
                    MenuManager::GetInstance()->mSubMenu->mNextMenuId  = 1;
                    MenuManager::GetInstance()->mSubMenu->mState       = 7;
                    data_020ddbbc->SetMode(FieldController::MODE_MENU);
                    data_020ddb30->mMode          = 6;
                    cTaskID::GetInstance()->mNext = 3;
                    data_020ddbd8->PlaySound(0);
                    mTimer = FX32_CONST(0.3f);
                    ++mState;
                }
            }
            break;
        }
        case 0x122:
            mTimer -= FX32_ONE / 60;
            if (mTimer <= 0) {
                mRunning = 0;
            }
            break;
    }

    if (mState > 0x100) {
        mPrompt.Tick(FX32_ONE);
        mLogo.Tick(FX32_ONE);
        mButtons[0].Tick(FX32_ONE);
        mButtons[1].Tick(FX32_ONE);
        mButtons[2].Tick(FX32_ONE);
    }
}

bool cTitle::UpdateIntro(int index) {
    MenuTouch touch;
    GetTouch(&touch);
    bool finished = false;
    switch (mIntroState) {
        case 0: {
            MenuCharacters objChars;
            MenuPalette objPalette;
            objChars.LoadData(mObjects.GetCharacters(index + 1));
            objPalette.LoadData(mObjects.GetPalette(index + 1));
            NNSG2dCharacterData *data = objChars.mData;
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mMainObjChars, data);
            NNSG2dPaletteData *colors = objPalette.mData;
            void *file                = objPalette.mBuffer.mData;
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mMainObjPalette, file, colors);
            mMainCells.LoadData(mObjects.GetCells(index + 1));
            mMainAnimations.LoadData(mObjects.GetAnimations(index + 1));
            mIntro.Init(mMainCells.mData, mMainAnimations.mData, NULL);
            mIntro.SetSequence(0, true);
            mIntroOverlay.Init(mMainCells.mData, mMainAnimations.mData, NULL);
            mIntroOverlay.SetSequence(1, true);
        }
            mAlphaTime  = 0;
            mScale      = 1.0f;
            mIntroState = 0x10;
            G2_SetBlendAlpha(0, 15, 0, 15);
            data_020ddbd8->PlaySound(34);
            break;
        case 0x10: {
            mIntro.Tick(FX32_ONE);
            mIntroOverlay.Tick(FX32_ONE);
            mAlphaTime += 1.0f;
            int alpha;
            if (mAlphaTime >= 4.0f) {
                alpha = 15;
            } else {
                alpha = (int) (15.0f * (mAlphaTime / 4.0f));
            }
            G2_SetBlendAlpha(0, 15, alpha, 15 - alpha);
            if (!mIntro.IsActive()) {
                if (index == 4) {
                    if (data_020ddb30->mLanguage == 1) {
                        FadeManager::GetInstance()->FadeOut(true, true, 1, 15);
                    } else {
                        FadeManager::GetInstance()->FadeOut(true, false, 1, 15);
                    }
                    ++mIntroState;
                } else {
                    mIntroState = 0x20;
                }
            }
            break;
        }
        case 0x11:
            if (!FadeManager::GetInstance()->mFading) {
                mIntroState = 0x20;
            }
            break;
        case 0x20:
            MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mMainPalette);
            MenuManager::GetInstance()->GetMainBg()->FreeChars(&mMainChars);
            MenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mSubPalette);
            MenuManager::GetInstance()->GetSubBg()->FreeChars(&mSubChars);
            MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mMainObjPalette);
            MenuManager::GetInstance()->GetMainObj()->FreeChars(&mMainObjChars);
            MenuManager::GetInstance()->GetSubObjPalette()->FreePalette(&mSubObjPalette);
            MenuManager::GetInstance()->GetSubObj()->FreeChars(&mSubObjChars);
            mIntroState = 0;
            finished    = true;
            break;
    }
    if ((gPadPressed & (PAD_BUTTON_A | PAD_BUTTON_START)) || touch.flags == MenuTouch::Down) {
        mSkip = TRUE;
    }
    if (mSkip == TRUE && mIntroState == 0x10) {
        if (data_020ddb30->mLanguage == 1) {
            FadeManager::GetInstance()->FadeOut(true, true, 1, 15);
        } else {
            FadeManager::GetInstance()->FadeOut(true, false, 1, 15);
        }
        mIntroState = 0x11;
    }
    return finished;
}

void cTitle::Draw() {
    MI_CpuClearFast(mText, sizeof(mText));
    if (mIntroState >= 0x10 && mIntroState < 0x20 && mScale > 0.0f) {
        MtxFx22 matrix, inverse;
        matrix._00 = FX_MulInline(FX_Div(FX32_ONE, FX32_CONST(mScale)), FX_CosIdx(0));
        matrix._01 = FX_MulInline(FX_MulInline(FX_Div(FX32_ONE, FX32_CONST(mScale)), FX_SinIdx(0)), -FX32_ONE);
        matrix._10 = FX_MulInline(FX_Div(FX32_ONE, FX32_CONST(mScale)), FX_SinIdx(0));
        matrix._11 = FX_MulInline(FX_Div(FX32_ONE, FX32_CONST(mScale)), FX_CosIdx(0));
        MTX_Inverse22(&matrix, &inverse);
        MenuManager::GetInstance()->GetMainOam()->SetAffine(&matrix, &inverse, 0, 1);
        DrawMainAnimation(mIntro, 128, 96, mMainObjChars, mMainObjPalette, 0x5C2);
        DrawMainAnimation(mIntroOverlay, 128, 96, mMainObjChars, mMainObjPalette, 0x5C1);
    }
    if (data_020ddb30->mLanguage == 1) {
        if (mState > 0x21 && (mState < 0xF0 || mState > 0xFF)) {
            u8 palette = mSubObjPalette.mFirstPalette;
            u16 tile   = mSubObjChars.mTileOffset;
            MenuManager::GetInstance()->GetSubOam()->DrawAnimation(&mSubAnimation, 128, 96, tile, palette, 0x406);
        }
    } else {
        if (mState > 0x20 && (mState < 0xF0 || mState > 0xFF)) {
            MtxFx22 matrix, inverse;
            matrix._00 = FX32_ONE;
            matrix._01 = 0;
            matrix._10 = 0;
            matrix._11 = FX32_ONE;
            MTX_Inverse22(&matrix, &inverse);
            MenuManager::GetInstance()->GetSubOam()->SetAffine(&matrix, &inverse, 0, 1);
            u8 palette = mSubObjPalette.mFirstPalette;
            u16 tile   = mSubObjChars.mTileOffset;
            MenuManager::GetInstance()->GetSubOam()->DrawAnimation(&mSubAnimation, 128, 96, tile, palette, 6);
        }
    }
    if (mState == 0x110) {
        DrawMainAnimation(mPrompt, 128, 96, mMainObjChars, mMainObjPalette, 2);
    }
    if (mState > 0x100) {
        DrawMainAnimation(mLogo, 128, 96, mMainObjChars, mMainObjPalette, 0x402);
    }
    if (mState >= 0x120) {
        int offset = 0;
        if (data_020ddb30->mLanguage == 1) {
            offset = 6;
        }
        DrawMainAnimation(mButtons[0], 128, 96, mMainObjChars, mMainObjPalette, 2);
        mMessage.Format(sMessages[sMessageCount * data_020ddb30->mLanguage]);
        DrawMessage(mText, 32, &mMessage, 98 + offset, 90, 0);
        offset = 0;
        if (data_020ddb30->mLanguage == 1) {
            offset = 2;
        }
        if (mCanLoad) {
            DrawMainAnimation(mButtons[1], 128, 96, mMainObjChars, mMainObjPalette, 2);
            mMessage.Format((sMessages + 1)[sMessageCount * data_020ddb30->mLanguage]);
            DrawMessage(mText, 32, &mMessage, 98 + offset, 114, 0);
        }
        if (mCanContinue) {
            int x = 86;
            if (data_020ddb30->mLanguage == 1) {
                x = 106;
            }
            DrawMainAnimation(mButtons[2], 128, 96, mMainObjChars, mMainObjPalette, 2);
            mMessage.Format((sMessages + 2)[sMessageCount * data_020ddb30->mLanguage]);
            DrawMessage(mText, 32, &mMessage, x, 138, 0);
        }
    }
}

void cTitle::WaitVBlank(s32 count) {
    NNS_G2dUpdateCellTransferStateManager();
    cTaskManager::GetInstance()->SwapBuffersAndWaitVBlank();
    NNS_GfdDoVramTransfer();
    GX_BeginLoadTex();
    GX_BeginLoadTexPltt();
    data_020ddb08->UploadTextures(0);
    GX_EndLoadTex();
    GX_EndLoadTexPltt();
    MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    MI_CpuCopyFast(MenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    MenuManager::GetInstance()->GetMainOam()->Clear();
    MenuManager::GetInstance()->GetSubOam()->Clear();
}

bool cTitle::HitTest(const MenuTouch *touch, const Button *button) {
    if (button->x <= touch->x && button->x + button->width >= touch->x && button->y <= touch->y &&
        button->y + button->height >= touch->y) {
        return true;
    }
    return false;
}
