#include "008_MainEffect/cMainEffect.hpp"
#include "054_FieldMenuMap/cFieldMenuMap.hpp"
#include "Character/cAction.hpp"
#include "Character/cCharacterManager.hpp"
#include "Character/cEnemyData.hpp"
#include "Effect/EffectManager.hpp"
#include "Graphics/FadeManager.hpp"
#include "Guild/cGuildManager.hpp"
#include "Item/Inventory.hpp"
#include "Item/cItemDatabase.hpp"
#include "Map/FieldCursor.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/ShortcutManager.hpp"
#include "Network/Network.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CAdvMessage.hpp"
#include "Script/CAdvScript.hpp"
#include "Script/CFlag.hpp"
#include "Skill/SkillManager.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "Skill/cSkillObject.hpp"
#include "Sound/SoundManager.hpp"
#include "System/Pad.hpp"
#include "System/cFile.hpp"
#include "System/cTaskManager.hpp"

#include <nnsys/g3d.h>
#include <stdio.h>
#include <string.h>

#pragma thumb on

extern u8 gMapCategories[];
extern u16 gMapNameMessages[];
extern u16 gSkillIcons[];
extern u16 gConsumptionIcons[];

static const s32 sShortcutFrames[][2] = {{5, 23}, {26, 27}, {28, 29}};

struct MessageLines {
    /* 00 */ s32 lines[17];
    /* 44 */
};

static const MessageLines sMessageLines = {{2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}};

static const MenuRect sButtons[] = {{223, 176, 255, 192}, {0, 176, 31, 192},   {143, 0, 167, 25},    {168, 0, 192, 25},
                                    {193, 0, 217, 25},    {218, 0, 242, 25},   {124, 0, 140, 23},    {224, 0, 239, 23},
                                    {240, 0, 255, 21},    {240, 0, 255, 21},   {16, 0, 39, 23},      {40, 0, 63, 23},
                                    {0, 0, 15, 23},       {0, 0, 15, 23},      {0, 24, 71, 39},      {0, 40, 71, 55},
                                    {0, 56, 71, 71},      {0, 72, 71, 87},     {200, 77, 255, 100},  {200, 102, 255, 125},
                                    {200, 127, 255, 150}, {12, 72, 243, 95},   {12, 104, 243, 127},  {68, 40, 187, 63},
                                    {68, 72, 187, 95},    {68, 104, 187, 127}, {68, 56, 187, 79},    {68, 88, 187, 111},
                                    {48, 36, 207, 59},    {48, 68, 207, 91},   {223, 176, 255, 192}, {28, 40, 227, 63},
                                    {28, 72, 227, 95},    {28, 104, 227, 127}, {28, 56, 227, 79},    {28, 88, 227, 111}};

static s32 sTactics[][4] = {{8, 1, 4, 6},   {11, 2, 4, 6}, {9, 2, 4, 6},  {7, 2, 4, 6}, {10, 2, 4, 6}, {12, 13, 4, 6},
                            {11, 2, 4, 6},  {8, 1, 4, 6},  {11, 2, 4, 6}, {9, 2, 4, 6}, {7, 2, 4, 6},  {10, 2, 4, 6},
                            {12, 13, 4, 6}, {11, 2, 4, 6}, {7, 2, 4, 6},  {12, 2, 4, 6}};

struct DamageDigits {
    /* 00 */ u8 cells[10][5];
    /* 32 */
};
static const DamageDigits sDigits = {{{0, 24, 14, 34, 44},
                                      {1, 25, 15, 35, 45},
                                      {2, 26, 16, 36, 46},
                                      {3, 27, 17, 37, 47},
                                      {4, 28, 18, 38, 48},
                                      {5, 29, 19, 39, 49},
                                      {6, 30, 20, 40, 50},
                                      {7, 31, 21, 41, 51},
                                      {8, 32, 22, 42, 52},
                                      {9, 33, 23, 43, 53}}};

static s16 sSmithyCount    = 2;
static s16 sTreasureCount  = 2;
static char sEmotion37[]   = "emo4025_uhihi";
static char sTreasureJa0[] = "\n%s\xe3\x82\x92%d\xe5\x80\x8b\n\xe6\x89\x8b\xe3\x81\xab\xe5\x85\xa5\xe3\x82\x8c\xe3\x81\x9f";
static char sTreasureJa1[] =
    "\n\xe3\x81\x93\xe3\x82\x8c\xe4\xbb\xa5\xe4\xb8\x8a\xe3\x82\x82\xe3\x81\xa6\xe3\x81\xaa\xe3\x81\x84";
static char sTreasureEn0[] = "\n%s\xe3\x82\x92%d\xe5\x80\x8b\n\xe6\x89\x8b\xe3\x81\xab\xe5\x85\xa5\xe3\x82\x8c\xe3\x81\x9f";
static char sTreasureEn1[] =
    "\n\xe3\x81\x93\xe3\x82\x8c\xe4\xbb\xa5\xe4\xb8\x8a\xe3\x82\x82\xe3\x81\xa6\xe3\x81\xaa\xe3\x81\x84";
static char sTreasureKo0[] = "\n%s\xe3\x82\x92%d\xe5\x80\x8b\n\xe6\x89\x8b\xe3\x81\xab\xe5\x85\xa5\xe3\x82\x8c\xe3\x81\x9f";
static char sTreasureKo1[] =
    "\n\xe3\x81\x93\xe3\x82\x8c\xe4\xbb\xa5\xe4\xb8\x8a\xe3\x82\x82\xe3\x81\xa6\xe3\x81\xaa\xe3\x81\x84";
static char sSmithyJa0[] =
    "\n%s\xe3\x81\x8c\n\xe3\x80\x8c\xef\xbc\x8b%d\xe3\x80\x8d\xe3\x81\xab\xe3\x81\xaa\xe3\x81\xa3\xe3\x81\x9f\xef\xbc\x81";
static char sSmithyJa1[] =
    "\n%s\xe3\x81\x8c\n\xe5\xa3\x8a\xe3\x82\x8c\xe3\x81\xa6\xe3\x81\x97\xe3\x81\xbe\xe3\x81\xa3\xe3\x81\x9f\xe3\x80\x82";
static char sSmithyEn0[] = "\n%s became\n\xe3\x80\x8c\xef\xbc\x8b%d\xe3\x80\x8d!";
static char sEmotion12[] = "emo400c_regret";
static char sSmithyKo0[] =
    "\n%s\xe3\x81\x8c\n\xe3\x80\x8c\xef\xbc\x8b%d\xe3\x80\x8d\xe3\x81\xab\xe3\x81\xaa\xe3\x81\xa3\xe3\x81\x9f\xef\xbc\x81";
static char sSmithyKo1[] =
    "\n%s\xe3\x81\x8c\n\xe5\xa3\x8a\xe3\x82\x8c\xe3\x81\xa6\xe3\x81\x97\xe3\x81\xbe\xe3\x81\xa3\xe3\x81\x9f\xe3\x80\x82";
static char sEmotion13[]   = "emo400d_blink";
static char sEmotion22[]   = "emo4016_karakara";
static char sEmotion02[]   = "emo4002_glad";
static char sEmotion17[]   = "emo4011_great";
static char sEmotion04[]   = "emo4004_b_heart";
static char sEmotion18[]   = "emo4012_kyoro";
static char sEmotion03[]   = "emo4003_heart";
static char sEmotion19[]   = "emo4013_shock";
static char sEmotion08[]   = "emo4008_go";
static char sEmotion21[]   = "emo4015_batsu";
static char sEmotion10[]   = "emo400a_ten";
static char sEmotion11[]   = "emo400b_gakkuri";
static char sEmotion34[]   = "emo4022_iyaiya";
static char sEmotion05[]   = "emo4005_sweat";
static char sEmotion00[]   = "emo4000_excla";
static char sEmotion33[]   = "emo4021_berobero";
static char sEmotion16[]   = "emo4010_ano";
static s16 sBranchLabels[] = {134, 135, 334, 333, 137, 368, 369};
// Equal resource names share an entry. Each language keeps its own message strings.
static char sEmotion32[] = "emo4020_dokin";
static char sEmotion06[] = "emo4006_ahaha";
static char sEmotion20[] = "emo4014_maru";
static char sEmotion09[] = "emo4009_money";
static char sEmotion41[] = "emo4029_guruguru";
static char sEmotion38[] = "emo4026_comeon";
static char sEmotion26[] = "emo401a_chu";
static char sEmotion15[] = "emo400f_perspire";
static char sEmotion28[] = "emo401c_hun";
static char sEmotion27[] = "emo401b_chuchu";
static char sEmotion24[] = "emo4018_cry";
static char sEmotion29[] = "emo401d_unun";
static char sEmotion25[] = "emo4019_kusukusu";
static char sEmotion31[] = "emo401f_jyururi";
static char sEmotion07[] = "emo4007_anger";
static char sEmotion01[] = "emo4001_question";
static char sSmithyEn1[] = "\n%s\nshattered!";
static char sEmotion35[] = "emo4023_suisui";
static char sEmotion36[] = "emo4024_ha";
static char sEmotion39[] = "emo4027_akubi";
static char sEmotion23[] = "emo4017_kyupin";
static char sEmotion14[] = "emo400e_smile";
static char sEmotion30[] = "emo401e_okottazo";

static const char *sTreasureNames[] = {sTreasureJa0, sTreasureJa1, sTreasureEn0, sTreasureEn1,
                                       sTreasureKo0, sTreasureKo1, NULL};
static const char *sSmithyNames[]   = {sSmithyJa0, sSmithyJa1, sSmithyEn0, sSmithyEn1, sSmithyKo0, sSmithyKo1, NULL};
static const char *sEmotionNames[]  = {sEmotion00, sEmotion01, sEmotion02, sEmotion03, sEmotion04, sEmotion05, sEmotion06,
                                       sEmotion07, sEmotion08, sEmotion09, sEmotion10, sEmotion11, sEmotion12, sEmotion13,
                                       sEmotion14, sEmotion15, sEmotion16, sEmotion17, sEmotion18, sEmotion19, sEmotion20,
                                       sEmotion21, sEmotion22, sEmotion23, sEmotion24, sEmotion25, sEmotion26, sEmotion27,
                                       sEmotion28, sEmotion29, sEmotion30, sEmotion31, sEmotion32, sEmotion33, sEmotion34,
                                       sEmotion35, sEmotion36, sEmotion37, sEmotion38, sEmotion39, sEmotion10, sEmotion41};

cMainEffect::cMainEffect() :
    mMessage(64 * gGameData->GetTextCapacityMultiplier()),
    mMessageBuffer(0) {
    mSelf                                       = this;
    mWasHidden                                  = false;
    mDrawStrokes                                = 0;
    mMenuId                                     = 10;
    mNextMenuId                                 = 10;
    mState                                      = 0;
    mPage                                       = 0;
    MenuManager::GetInstance()->mShowCharacters = false;
    MenuManager::GetInstance()->SetCharacterSlot(0);
    MenuManager *menu   = MenuManager::GetInstance();
    menu->mShortcutPage = 0;
    menu->mShortcutSlot = 0;
    mReloadIcons        = false;
    mTacticsWindow      = false;
    mGameOver           = false;
    mShowHud            = true;
    mShowMoney          = false;
    mShortcutDrawn      = false;
    for (s32 i = 0; i < 3; i++) {
        mBranchButtons[i] = false;
    }
    mShowBranches      = 0;
    mBranch            = -1;
    mBranchResult      = -1;
    mBranchPage        = 0;
    mSpeakerId         = -1;
    mEffectId          = -1;
    mAlpha             = 0;
    mWarpTimer         = 0;
    mMessageId         = 0;
    mShortcutDrawn     = false;
    mShowTargetMessage = true;
    mInfoTimer         = 0;
}

cMainEffect::~cMainEffect() {
    this->Release();
}

void cMainEffect::InitGraphics() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(0);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(2);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x00000);
    G2_SetBG3Priority(1);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x08000);
    G2_BlendNone();
    G2_SetBlendAlpha(0, GX_PLANEMASK_BG0, 6, 6);
}

void cMainEffect::AllocateScreens() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 0, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 2, 2);
    MI_CpuClearFast(mMessageText, sizeof(mMessageText));
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = false;
}

void cMainEffect::LoadGraphics() {
    MenuManager *menu = MenuManager::GetInstance();
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    menu->GetMainBg()->AllocateTiles(&mMessageChars, 2, 32 * 8);
    menu->GetMainBg()->AllocateTiles(&mTextChars, 8, 32 * 24);

    FS_ChangeDir(gGameData->Get2DPath("/down_menu/cursor/"));
    {
        MenuCharacters file;
        file.Load("sis1504_cursor.NCGR");
        LoadObjChars(menu->GetMainObj(), &mCursorChars, &file);
    }
    {
        MenuPalette file;
        file.Load("sis1504_cursor.NCLR");
        LoadObjPalette(menu->GetMainObjPalette(), &mCursorPalette, &file);
    }
    mCursorCells.Load("sis1504_cursor.NCER");
    mCursorAnimations.Load("sis1504_cursor.NANR");
    FieldCursor::GetInstance()->InitAnimation(&mCursorCells, &mCursorAnimations);

    FS_ChangeDir(gGameData->Get2DPath("/down_menu/effect/"));
    {
        MenuCharacters file;
        file.Load("sis1503_count.NCGR");
        LoadObjChars(menu->GetMainObj(), &mDigitChars, &file);
    }
    {
        MenuPalette file;
        file.Load("sis1503_count.NCLR");
        LoadObjPalette(menu->GetMainObjPalette(), &mDigitPalette, &file);
    }
    mDigitCells.Load("sis1503_count.NCER");
    mDigitAnimations.Load("sis1503_count.NANR");

    FS_ChangeDir(gGameData->Get2DPath("/down_menu/cell/"));
    {
        MenuCharacters file;
        file.Load("sis1590_fi_icon.NCGR");
        LoadObjChars(menu->GetMainObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load("sis1590_fi_icon.NCLR");
        LoadObjPalette(menu->GetMainObjPalette(), &mObjPalette, &file);
    }
    mCells.Load("sis1590_fi_icon.NCER");
    mAnimations.Load("sis1590_fi_icon.NANR");

    mNext.Init(mCells.mData, mAnimations.mData, NULL);
    mNext.SetSequence(17, true);
    mFaceCursor.Init(mCells.mData, mAnimations.mData, NULL);
    mFaceCursor.SetSequence(16, true);
    for (s32 i = 0; i < 4; i++) {
        menu->GetMainObj()->AllocateTiles(&mIconVram[i].mChars, 16, 0);
    }
    this->LoadIcons();
    this->ReloadIcons();
    mShortcutCursor.Init(mCells.mData, mAnimations.mData, NULL);
    mShortcutCursor.SetSequence(18, true);
    this->LoadFaces();
    cBuffer buffer(0);
    FS_ChangeDir(gGameData->Get2DPath("/down_menu/bg/"));
    {
        buffer.Load("sis1580_meswin_ncl.bin");
        cNcl file(buffer.mData);
        menu->GetMainBgPalette()->Allocate(&mBgPalette, file.GetSize());
        MI_CpuCopyFast(file.GetColors(), mBgPalette.GetAddress(), file.GetSize());
    }
    {
        buffer.Load("sis1580_meswin_ncg.bin");
        cNcg file(buffer.mData);
        menu->GetMainBg()->AllocateChars(&mBgChars, 4, file.GetSize());
        MI_CpuCopyFast(file.GetTiles(), mBgChars.GetAddress(), file.GetSize());
    }
    {
        buffer.Load("sis1580_meswin_l_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2, false);
    }
    this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));
    this->LoadMessage(gGameData->GetLocalizedPath("msg_option.msg", 0));
    this->ResetMessage();
    if (!mBlank.IsAllocated()) {
        menu->GetMainBg()->AllocateTiles(&mBlank, 2, 1);
    }
    MI_CpuClearFast(mBlank.GetAddress(), mBlank.GetSize());
    MI_CpuFill16(mBg1.GetAddress(), mBlank.GetTileOffset(1), mBg1.GetSize());
    {
        u16 *map = (u16 *) mBg1.GetAddress();
        u16 tile = mMessageChars.GetTileOffset(1);
        u16 i    = 0;
        tile |= mTextPalette.mFirstPalette << 12;
        for (; i < 32 * 8; ++i) {
            map[i + 32 * 16] = tile + i;
        }
    }
    MI_CpuFill16(mBg3.GetAddress(), mBlank.GetTileOffset(1), mBg3.GetSize());
    InitTextMap(mBg3, mTextChars, mTextPalette, 3);
    MI_CpuClear8((void *) HW_BG_PLTT, 2);
    menu->GetMainObj()->AllocateTiles(&mEmotions[0].mChars, 29, 0);
    menu->GetMainObj()->AllocateTiles(&mEmotions[1].mChars, 29, 0);
}

void cMainEffect::Init() {
    if (mState == 0) {
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        mState = 6;
        this->ClearMessage();
        this->ClearText();
        this->ClearEmotions();
    }
}

s32 cMainEffect::Update(fx32 step) {
    switch (mState) {
        case 0:
            this->Init();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            return 60;
        case 5:
            this->UpdateEffect();
            this->UpdateWarp();
            break;
    }
    mMotion.Update(FX32_ONE);
    return 10;
}

s32 cMainEffect::Draw() {
    switch (mState) {
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            if (mPrinting) {
                if (mRedraw) {
                    this->ClearMessage();
                    this->DrawMessage(mMessageText, 32, 1, &mMessage, true, 5, 13, 0, 0);
                }
                mRedraw = this->AdvanceText(&mMessage, true);
            }
            this->DrawMoney();
            if (!CAdvManager::GetInstance()->mScript->IsRunning() && mShowHud) {
                if (mWasHidden) {
                    mWasHidden = false;
                    this->ReloadIcons();
                }
                this->DrawControls();
                this->DrawShortcuts();
                this->DrawFaces();
                this->DrawShortcutInfo();
                if (!MenuManager::GetInstance()->mTownIcons) {
                    this->DrawGauges();
                }
                this->DrawCursor();
            } else {
                mWasHidden = true;
                if (gGameData->mFlags->Test(GameData::FLAG_SHOW_CONTROLS)) {
                    this->DrawControls();
                    this->DrawShortcuts();
                    this->DrawFaces();
                }
                s32 speaker = CAdvManager::GetInstance()->mMessage->mSpeakerId;
                if (speaker != -1) {
                    cCharacter *character = gCharacterManager->GetCharacter(CAdvManager::GetInstance()->mMessage->mSpeakerId);
                    if (speaker != mSpeakerId) {
                        u8 unit             = character->GetId();
                        FieldCursor *cursor = FieldCursor::GetInstance();
                        cursor->SetUnit(unit, 5, true);
                    }
                    mSpeakerId = speaker;
                    if (FieldCursor::GetInstance()->mSequence != -1) {
                        if (character->mEffectId == 0xff) {
                            this->DrawSpeakerCursor();
                        }
                        NNS_G2dTickCellAnimation(&FieldCursor::GetInstance()->mAnimation.mAnimation, FX32_ONE);
                    }
                } else if (gGameData->mFlags->Test(GameData::FLAG_SCRIPT_CURSOR)) {
                    this->DrawCursor();
                } else {
                    FieldCursor::GetInstance()->Reset();
                }
                mSpeakerId = speaker;
                this->DrawEmotions();
                this->DrawBranches();
                this->DrawGameOver();
            }
            if (MenuManager::GetInstance()->IsButtonEnabled(37)) {
                DrawMainAnimation(mNext, 240, 172, mObjChars, mObjPalette, 0);
                mNext.Tick(FX32_ONE);
            }
            if (!CAdvManager::GetInstance()->mScript->IsRunning() && !MenuManager::GetInstance()->mWarpState) {
                this->DrawDamageNumbers();
            }
            break;
    }
    return 0;
}

enum DamageEffectId {
    DAMAGE_EFFECT_CRITICAL = 25
};

void cMainEffect::DrawDamageNumbers() {
    for (s32 i = 0; i < 32; i++) {
        cCharacter *character = gCharacterManager->GetCharacter(i);
        if (!character) {
            continue;
        }
        for (s32 j = 9; j >= 0; j--) {
            u16 sequence = 0;
            bool label   = false;
            bool large   = false;
            s32 style    = 0;
            bool digits  = true;
            if (!character->mDamageNumbers[j].mActive) {
                continue;
            }
            int x, y;
            if (character->mDamageNumbers[j].mTime >= 0 &&
                NNS_G3dWorldPosToScrPos(&character->mDamageNumbers[j].mPosition, &x, &y) != -1) {
                switch (character->mDamageNumbers[j].mType) {
                    case 0:
                        style = 0;
                        break;
                    case 1:
                        style = 1;
                        break;
                    case 2:
                        style = 3;
                        break;
                    case 3:
                        style = 4;
                        break;
                    case 6:
                        digits   = false;
                        label    = true;
                        sequence = 10;
                        break;
                    case 4:
                        style = 2;
                        large = true;
                        break;
                    case 5:
                        style = 1;
                        large = true;
                        break;
                    case 7:
                        digits   = false;
                        label    = true;
                        sequence = 12;
                        break;
                    case 8:
                        digits   = false;
                        label    = true;
                        sequence = 11;
                        break;
                }
                if ((character->mDamageNumbers[j].mType == 4 || character->mDamageNumbers[j].mType == 5) &&
                    character->mDamageNumbers[j].mEffectId == 0xff) {
                    // Fake match: with the constant 25, the compiler does not keep the ID on the stack during the loop.
                    DamageEffectId effect = DAMAGE_EFFECT_CRITICAL;
                    EffectParams params;
                    params.Init();
                    params.mType        = EffectParams::Particle;
                    params.mId          = effect;
                    params.mDepthOffset = FX32_CONST(0.6);
                    character->mDamageNumbers[j].mEffectId =
                        EffectManager::GetInstance()->CreateEffect(&params, character->mDamageNumbers[j].mPosition, false);
                }
                if (digits) {
                    this->DrawNumber(character->mDamageNumbers[j].mAmount, x, y, style, large);
                }
                if (label) {
                    u8 palette = mDigitPalette.mFirstPalette;
                    u16 tile   = mDigitChars.mTileOffset;
                    MenuManager::GetInstance()->GetMainOam()->DrawCell(&mDigitCells, &mDigitAnimations, x, y, tile, palette, 6,
                                                                       sequence, 0);
                    if (character->mDamageNumbers[j].mType == 8) {
                        u8 palette = mDigitPalette.mFirstPalette;
                        u16 tile   = mDigitChars.mTileOffset;
                        MenuManager::GetInstance()->GetMainOam()->DrawCell(&mDigitCells, &mDigitAnimations, x, y, tile,
                                                                           palette, 6, 13, 0);
                    }
                }
            }
            if (character->mDamageNumbers[j].mTime >= 0 && character->mDamageNumbers[j].mType != 8) {
                character->mDamageNumbers[j].mPosition.y += 30;
                if ((character->mDamageNumbers[j].mType == 4 || character->mDamageNumbers[j].mType == 5) &&
                    character->mDamageNumbers[j].mEffectId != 0xff) {
                    EffectManager *effects = EffectManager::GetInstance();
                    if (effects->GetEffect(character->mDamageNumbers[j].mEffectId)) {
                        EffectManager::GetInstance()
                            ->GetEffect(character->mDamageNumbers[j].mEffectId)
                            ->MoveTo(character->mDamageNumbers[j].mPosition);
                    }
                }
            }
            if (++character->mDamageNumbers[j].mTime >= 25) {
                character->mDamageNumbers[j].mActive = false;
                if ((character->mDamageNumbers[j].mType == 4 || character->mDamageNumbers[j].mType == 5) &&
                    character->mDamageNumbers[j].mEffectId != 0xff) {
                    EffectManager *effects = EffectManager::GetInstance();
                    effects->RemoveEffect(character->mDamageNumbers[j].mEffectId);
                    character->mDamageNumbers[j].mEffectId = 0xff;
                }
            }
        }
    }
}

void cMainEffect::DrawCursor() {
    switch (FieldCursor::GetInstance()->mSequence) {
        case 0:
            this->DrawPositionCursor();
            break;
        case 2:
            this->DrawEnemyCursor();
            break;
        case 3:
            this->DrawUnitCursor();
            break;
        case 5:
            this->DrawSpeakerCursor();
            break;
        case 4:
        case 6:
        case 7:
            this->DrawTouchCursor();
            break;
        default:
            return;
    }
    NNS_G2dTickCellAnimation(&FieldCursor::GetInstance()->mAnimation.mAnimation, FX32_ONE);
}

void cMainEffect::DrawPositionCursor() {
    FieldCursor *cursor = FieldCursor::GetInstance();
    int x, y;
    NNS_G3dWorldPosToScrPos(&cursor->mPosition, &x, &y);
    cG2DCellAnim animation = cursor->GetAnimation();
    u8 palette             = mCursorPalette.mFirstPalette;
    u16 tile               = mCursorChars.mTileOffset;
    MenuManager::GetInstance()->GetMainOam()->DrawAnimation(&animation, x, y, tile, palette, 1);
}

cG2DCellAnim FieldCursor::GetAnimation() {
    return mAnimation;
}

void cMainEffect::DrawEnemyCursor() {
    FieldCursor *cursor   = FieldCursor::GetInstance();
    cCharacter *character = gCharacterManager->GetCharacter(cursor->mUnit);
    if (!character) {
        cursor->Reset();
        return;
    }

    s32 id                  = character->GetAppearance().mJob;
    cEnemyData::Enemy enemy = cEnemyData::GetInstance()->mEnemies[id];

    cVecFx32 position = character->GetPosition();
    int x, y;

    position.y += enemy.mUnk_F0 / 256;
    NNS_G3dWorldPosToScrPos(&position, &x, &y);
    cG2DCellAnim animation = cursor->GetAnimation();
    u8 palette             = mCursorPalette.mFirstPalette;
    u16 tile               = mCursorChars.mTileOffset;
    MenuManager::GetInstance()->GetMainOam()->DrawAnimation(&animation, x, y, tile, palette, 1);
}

void cMainEffect::DrawUnitCursor() {
    FieldCursor *cursor   = FieldCursor::GetInstance();
    cCharacter *character = gCharacterManager->GetCharacter(cursor->mUnit);
    if (!character) {
        cursor->Reset();
        return;
    }

    cVecFx32 position = character->GetPosition();
    int x, y;

    position.y += 0x5a0;
    NNS_G3dWorldPosToScrPos(&position, &x, &y);
    cG2DCellAnim animation = cursor->GetAnimation();
    u8 palette             = mCursorPalette.mFirstPalette;
    u16 tile               = mCursorChars.mTileOffset;
    MenuManager::GetInstance()->GetMainOam()->DrawAnimation(&animation, x, y, tile, palette, 1);
}

void cMainEffect::DrawSpeakerCursor() {
    FieldCursor *cursor   = FieldCursor::GetInstance();
    cCharacter *character = gCharacterManager->GetCharacter(cursor->mUnit);
    if (!character) {
        cursor->Reset();
        return;
    }

    cVecFx32 position = character->GetPosition();
    int x, y;

    position.y += CAdvManager::GetInstance()->mMessage->mOffsetY / 256;
    position.x += CAdvManager::GetInstance()->mMessage->mOffsetX / 4096;
    if (NNS_G3dWorldPosToScrPos(&position, &x, &y) != -1) {
        s32 priority           = mEffectId == 0 ? 2 : 3;
        cG2DCellAnim animation = cursor->GetAnimation();
        u8 palette             = mCursorPalette.mFirstPalette;
        u16 tile               = mCursorChars.mTileOffset;
        MenuManager::GetInstance()->GetMainOam()->DrawAnimation(&animation, x, y, tile, palette, priority);
    }
}

void cMainEffect::DrawTouchCursor() {
    FieldCursor *cursor    = FieldCursor::GetInstance();
    u8 x                   = cursor->mX;
    u8 y                   = cursor->mY;
    cG2DCellAnim animation = cursor->GetAnimation();
    DrawMainAnimation(animation, x, y, mCursorChars, mCursorPalette, 0);
}

s32 cMainEffect::DrawNumber(u16 number, s32 x, s32 y, s32 style, bool large) {
    MenuManager *menu   = MenuManager::GetInstance();
    u8 count            = 0;
    u16 value           = number;
    DamageDigits digits = sDigits;
    while (value) {
        value /= 10;
        count++;
    }
    if (!number) {
        count = 1;
    }
    s32 priority;
    if (style != 2) {
        x -= (count - 1) * 8 / 2;
        priority = 2;
    } else {
        x -= (count - 1) * 10 / 2;
        priority = 0x3c2;
    }
    while (true) {
        if (!large) {
            menu->GetMainOam()->DrawCell(&mDigitCells, &mDigitAnimations, x + (count - 1) * 8, y, mDigitChars.mTileOffset,
                                         mDigitPalette.mFirstPalette, priority, digits.cells[number % 10][style], 0);
        } else {
            MtxFx22 matrix;
            matrix._00 = FX32_CONST(0.9);
            matrix._01 = 0;
            matrix._10 = 0;
            matrix._11 = FX32_CONST(0.9);
            menu->GetMainOam()->DrawCell(&mDigitCells, &mDigitAnimations, x + (count - 1) * 10, y, mDigitChars.mTileOffset,
                                         mDigitPalette.mFirstPalette, priority, digits.cells[number % 10][style], 0);
            menu->GetMainOam()->SetAffine(&matrix, 0, 1);
        }
        if (--count == 0) {
            break;
        }
        number /= 10;
    }
    return 0;
}

void cMainEffect::DrawControls() {
    u32 count;
    MenuManager *menu          = MenuManager::GetInstance();
    GameData *game             = gGameData;
    ShortcutManager *shortcuts = ShortcutManager::GetInstance();
    if (!game->mFlags->Test(GameData::FLAG_NO_MENU_BUTTON) &&
        (game->mMapType < GameData::MAP_TOWER_LOW || game->mMapType > GameData::MAP_TOWER_HIGH) &&
        game->mMapType != GameData::MAP_TOWER_CHAT && menu->IsButtonEnabled(0)) {
        u16 sequence = menu->GetButtonState(0);
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 224, 176, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 0,
                                     sequence, 0);
    }
    if (menu->IsButtonEnabled(30) && gGameData->mMapType == GameData::MAP_TOWER_CHAT) {
        s32 sequence = MenuManager::GetInstance()->GetButtonState(30) ? 39 : 38;
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 0, sequence, 0);
    }
    if (menu->IsButtonEnabled(1)) {
        u8 local                 = Multiplayer::GetLocalPlayerId();
        cCharacterManager *chars = gCharacterManager;
        cCharacter *character    = chars->GetCharacter(local);
        u16 sequence;
        if (character->mStats.mConditions.mActive[cCondition::BLIND]) {
            sequence = 42;
        } else {
            sequence = menu->GetButtonState(1) ? 3 : 2;
        }
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 0, 176, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 0,
                                     sequence, 0);
    }
    if (menu->mTownIcons) {
        return;
    }
    if (!game->mFlags->Test(GameData::FLAG_SHORTCUTS_HIDDEN)) {
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 128, -4, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 0x401,
                                     4, 0);

        s32 page = shortcuts->GetCurrentPage();
        if (page < 3) {
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 128, 96, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 1,
                                         sShortcutFrames[page][0], 0);
        }
        ShortcutManager *manager = ShortcutManager::GetInstance();
        u8 palette               = mObjPalette.mFirstPalette;
        u16 tile                 = mObjChars.mTileOffset;
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 137, -1, tile, palette, 0, manager->GetCurrentPage() + 6, 0);
        u16 sequence = menu->GetButtonState(6) ? 11 : 10;
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 129, 4, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 0,
                                     sequence, 0);

        sequence = menu->GetButtonState(8) ? 13 : 12;
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 242, -5, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 0,
                                     sequence, 0);

        for (s32 i = 0; i < 4; i++) {
            if (shortcuts->GetType(i) == 1) {
                count = shortcuts->GetCount(i);
                if (count / 10) {
                    menu->GetMainOam()->DrawCell(&mDigitCells, &mDigitAnimations, 157 + i * 24, 18, mDigitChars.mTileOffset,
                                                 mDigitPalette.mFirstPalette, 0, count / 10, 0);
                }
                menu->GetMainOam()->DrawCell(&mDigitCells, &mDigitAnimations, 164 + i * 24, 18, mDigitChars.mTileOffset,
                                             mDigitPalette.mFirstPalette, 0, count % 10, 0);
            }
        }
    } else {
        s32 page = shortcuts->GetCurrentPage();
        if (page < 3) {
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 128, 96, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 1,
                                         sShortcutFrames[page][1], 0);
        }
        u16 sequence = menu->GetButtonState(9) ? 15 : 14;
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 238, -5, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 0,
                                     sequence, 0);
    }
    if (!game->mMultiplayerMode) {
        if (menu->IsButtonEnabled(12) || menu->IsButtonEnabled(13)) {
            u16 sequence = game->mFlags->Test(GameData::FLAG_FACES_HIDDEN) ? 40 : 19;
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 128, 96, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 1,
                                         sequence, 0);
        }
        if (!game->mFlags->Test(GameData::FLAG_FACES_HIDDEN)) {
            if (menu->IsButtonEnabled(12)) {
                u16 sequence = menu->GetButtonState(12) ? 15 : 14;
                menu->GetMainOam()->DrawCell(&mCells, &mAnimations, -2, -5, mObjChars.mTileOffset, mObjPalette.mFirstPalette,
                                             0, sequence, 0);
            }
        } else if (menu->IsButtonEnabled(13)) {
            u16 sequence = menu->GetButtonState(13) ? 13 : 12;
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 2, -5, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 0,
                                         sequence, 0);
        }
    }
    if (!game->mMultiplayerMode && mTacticsWindow) {
        for (s32 i = 0; i < 4; i++) {
            u16 sequence = menu->GetButtonState(i + 14) ? 21 : 20;
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 0, 24 + i * 16, mObjChars.mTileOffset,
                                         mObjPalette.mFirstPalette, 2, sequence, 0);
        }
    }
}

void cMainEffect::DrawBranches() {
    MenuManager *menu = MenuManager::GetInstance();
    if (!mShowBranches) {
        return;
    }
    switch (mBranch) {
        case 2:
            for (s32 i = 0; i < 2; i++) {
                if (mBranchButtons[i]) {
                    u16 sequence = menu->GetButtonState(21 + i) ? 33 : 32;
                    menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 12, 72 + i * 32, mObjChars.mTileOffset,
                                                 mObjPalette.mFirstPalette, 2, sequence, 0);
                }
            }
            break;
        case 3:
            if (mBranchPage == 2) {
                menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 28, 40 + mMotion.mSlots[0].y, mObjChars.mTileOffset,
                                             mObjPalette.mFirstPalette, 2, 36, 0);
                menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 28, 40 + mMotion.mSlots[1].y, mObjChars.mTileOffset,
                                             mObjPalette.mFirstPalette, 2, 37, 0);
            }
            if (mBranchPage == 0) {
                for (s32 i = 0; i < 2; i++) {
                    u16 sequence = menu->GetButtonState(i + 34) ? 46 : 45;
                    menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 28, 40 + mMotion.mSlots[(s16) i].y,
                                                 mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2, sequence, 0);

                    if (mMotion.mSlots[(s16) i].type == 1) {
                        menu->SetMenuMessage(401 + i);
                        this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 32, 62 + i * 32, 0, 0);
                    }
                }

            } else {
                for (s32 i = 0; i < 3; i++) {
                    u16 sequence = menu->GetButtonState(i + 31) ? 46 : 45;
                    menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 28, 40 + mMotion.mSlots[(s16) i].y,
                                                 mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2, sequence, 0);

                    if (mMotion.mSlots[(s16) i].type == 1) {
                        s32 message;
                        if (mBranchPage == 1) {
                            message = 403 + i;
                        } else {
                            message = 406 + i;
                        }
                        menu->SetMenuMessage(message);
                        this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 32, 46 + i * 32, 0, 0);
                    }
                }
            }
            break;
        case 4:

            for (s32 i = 0; i < 3; i++) {
                u16 sequence = menu->GetButtonState(i + 23) ? 35 : 34;
                menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 68, 40 + mMotion.mSlots[(s16) i].y, mObjChars.mTileOffset,
                                             mObjPalette.mFirstPalette, 2, sequence, 0);

                if (mMotion.mSlots[(s16) i].type == 1) {
                    menu->SetMenuMessage(409 + i);
                    this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 72, 46 + i * 32, 0, 0);
                }
            }
            break;
        default:
            for (s32 i = 0; i < 3; i++) {
                if (mBranchButtons[i]) {
                    u16 sequence = menu->GetButtonState(i + 18) ? 25 : 24;
                    menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 200, 77 + i * 25, mObjChars.mTileOffset,
                                                 mObjPalette.mFirstPalette, 2, sequence, 0);
                }
            }
            break;
    }
}

void cMainEffect::ShowMoneyWindow() {
    mShowMoney = true;
    mMotion.MoveX(4, 128, -8, 0, 3, false);
}

void cMainEffect::HideMoneyWindow() {
    mShowMoney = false;
    mMotion.MoveX(4, 0, 8, 128, 3, true);
}

void cMainEffect::DrawMoney() {
    MenuManager *menu = MenuManager::GetInstance();
    s32 zeny          = Inventory::GetInstance()->mZeny;
    char text[12];
    if (mShowMoney || mMotion.mSlots[3].type == 4) {
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 160 + mMotion.mSlots[3].x, 0, mObjChars.mTileOffset,
                                     mObjPalette.mFirstPalette, 2, 41, 0);

        if (mShowMoney && mMotion.mSlots[3].type == 1) {
            sprintf(text, "%10dz", zeny);
            this->DrawString(mText, 32, 0, text, 166, 3, 0, 8);
        } else if (!mShowMoney) {
            MI_CpuClear8(mText, 0x800);
        }
    }
}

void cMainEffect::DrawGameOver() {
    s16 y;
    if (mGameOver) {
        MenuManager *menu = MenuManager::GetInstance();
        for (s32 i = 0; i < 2; i++) {
            s16 x = mMotion.mSlots[(s16) (i + 4)].x + 48;
            y     = 36 + i * 32;
            if (x < 256) {
                s16 sequence = menu->GetButtonState(i + 28) ? 31 : 30;
                menu->GetMainOam()->DrawCell(&mCells, &mAnimations, x, y, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2,
                                             sequence, 0);
            }
        }
    }
}

void cMainEffect::DrawShortcuts() {
    s32 i;
    MenuManager *menu = MenuManager::GetInstance();
    if (menu->mTownIcons || gGameData->mFlags->Test(GameData::FLAG_SHORTCUTS_HIDDEN)) {
        return;
    }
    u8 page = ShortcutManager::GetInstance()->GetCurrentPage();
    if (mReloadIcons) {
        this->ReloadIcons();
        return;
    }
    s32 x = 256;
    switch (menu->mShortcutSlot) {
        case 0:
            x = 140;
            break;
        case 1:
            x = 164;
            break;
        case 2:
            x = 188;
            break;
        case 3:
            x = 212;
            break;
        default:
            menu->SetButtonState(36, 0, 0);
            break;
    }
    if (menu->IsButtonEnabled(36)) {
        menu->GetMainOam()->DrawAnimation(&mShortcutCursor, x, -4, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 0);

        mShortcutCursor.Tick(FX32_ONE);
    }
    for (i = 0; i < 4; i++) {
        if (mIcons[page * 4 + i].mLoaded) {
            s32 flags = ShortcutManager::GetInstance()->IsUsable(i) ? 0 : 0x400;
            menu->GetMainOam()->DrawCell(&mIcons[page * 4 + i].mCells, &mIcons[page * 4 + i].mAnimations, 140 + i * 24, -4,
                                         mIconVram[i].mChars.mTileOffset, mIconVram[i].mPalette.mFirstPalette, flags, 0, 0);
        }
    }
}

void cMainEffect::DrawShortcutInfo() {
    char text[12];
    MenuManager *menu = MenuManager::GetInstance();
    if (menu->mShowSkill || menu->mShowItem) {
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 32, 176, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 1, 22,
                                     0);

        if (mShortcutDrawn) {
            return;
        }
        mShortcutDrawn = true;
        this->ClearMessage();
        s32 type = ShortcutManager::GetInstance()->GetType();
        if (type == 0) {
            s32 id = menu->mSkillId;
            if (id == 0xff) {
                return;
            }
            mMessage.Format(cSkillDatabase::GetInstance()->GetSkill(id)->GetName());
            this->DrawMessage(mMessageText, 32, 0, &mMessage, false, 36, 51, 0, 0);
        } else {
            if (type != 1) {
                return;
            }
            s32 id = ShortcutManager::GetInstance()->GetId();
            mMessage.Format(cItemDatabase::GetInstance()->GetItem(ITEM_CONSUMPTION, id)->GetName());
            this->DrawMessage(mMessageText, 32, 0, &mMessage, false, 36, 51, 0, 0);
        }
    } else {
        this->ClearMessage();
        u8 slot               = FieldCursor::GetInstance()->mUnit;
        cCharacter *character = gCharacterManager->GetCharacter(slot);
        if (!character) {
            return;
        }
        if (character->GetAppearance().mUnitId == 20 ||
            character->GetAppearance().mKind == CharacterAppearance::KIND_HUMAN_NPC) {
            return;
        }
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 32, 176, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2, 22,
                                     0);

        mMessage.Format(character->mName);
        this->DrawMessage(mMessageText, 32, 0, &mMessage, false, 36, 51, 0, 0);
        if (character->mStats.mSettings.mBits.mAnalyzed) {
            if (mShowTargetMessage) {
                s32 id                = character->mStats.mSettings.mCelestialType;
                MenuManager *messages = MenuManager::GetInstance();
                messages->mMenuMessage.SetMessage(id + 370);
                messages = MenuManager::GetInstance();
                this->DrawMessage(mMessageText, 32, 0, &messages->mMenuMessage, false, 190, 51, 0, 0);
            } else {
                sprintf(text, "HP %5d", character->mStats.GetHp());
                this->DrawString(mMessageText, 32, 0, text, 172, 52, 0, 0);
            }
            if (++mInfoTimer >= 30) {
                mInfoTimer = 0;
                mShowTargetMessage ^= true;
            }
        }
    }
}

void cMainEffect::DrawFaces() {
    s32 i;
    MenuManager *menu = MenuManager::GetInstance();
    if (gGameData->mMultiplayerMode || menu->mTownIcons || gGameData->mFlags->Test(GameData::FLAG_FACES_HIDDEN)) {
        return;
    }
    if (MenuManager::GetInstance()->IsButtonEnabled(38)) {
        s16 x;
        switch (menu->GetCharacterSlot()) {
            case 1:
                x = 14;
                break;
            case 2:
                x = 37;
                break;
            default:
                x = 0;
                menu->SetButtonState(38, 0, 0);
                break;
        }
        if (menu->IsButtonEnabled(38)) {
            DrawMainAnimation(mFaceCursor, x, -4, mObjChars, mObjPalette, 0);
            mFaceCursor.Tick(FX32_ONE);
        }
    }
    for (i = 1; i < 3; i++) {
        if (mFaces[i].mLoaded) {
            s32 x = i * 23;
            menu->GetMainOam()->DrawCell(&mFaces[i].mCells, &mFaces[i].mAnimations, x - 11, -4, mFaces[i].mChars.mTileOffset,
                                         mFaces[i].mPalette.mFirstPalette, 0, 0, 0);
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, x - 11, -4, mObjChars.mTileOffset, mObjPalette.mFirstPalette,
                                         0, 9, 0);
        }
    }
}

void cMainEffect::DrawGauges() {
    static fx32 sFullGauge = FX32_CONST(100); // Present in the data but never read.
    static u8 sGaugeAlpha  = 31;

    for (s32 i = 0; i < 32; i++) {
        cCharacter *character = gCharacterManager->GetCharacter(i);
        if (!character) {
            continue;
        }
        CharacterStats *stats = &character->mStats;
        if (character->mBits.mHidden || (i >= 3 && stats->mUnk_15C <= 0)) {
            continue;
        }
        fx32 hp     = FX32_CONST(stats->GetHp() * 100 / stats->GetMaxHp());
        fx32 sp     = FX32_CONST(stats->mBase.mSp * 100 / stats->mBase.mMaxSp);
        VecFx32 pos = character->GetPosition();
        int x = 0, y = 0;
        NNS_G3dWorldPosToScrPos(&pos, &x, &y);
        if (x < -50 || x > 255 || y < -5 || y > 192) {
            continue;
        }
        this->DrawGauge(0, FX32_CONST(x - 18), FX32_CONST(y), FX32_CONST(32), FX32_CONST(4), 0, 0, 0, 31);
        u8 red, green, blue;
        if (i >= 3) {
            red   = 20;
            green = 0;
            blue  = 31;
        } else if (hp <= FX32_CONST(30)) {
            red   = 27;
            green = 3;
            blue  = 3;
        } else if (hp <= FX32_CONST(50)) {
            red   = 30;
            green = 26;
            blue  = 6;
        } else {
            red   = 8;
            green = 25;
            blue  = 3;
        }
        this->DrawGauge(hp, FX32_CONST(x - 17), FX32_CONST(y + 1), FX32_CONST(30), FX32_CONST(2), red, green, blue,
                        sGaugeAlpha);
    }
}

void cMainEffect::DrawGauge(fx32 percent, fx32 x, fx32 y, fx32 width, fx32 height, u8 red, u8 green, u8 blue, u8 alpha) {
    fx32 length = percent == 0 ? 0 : FX_MulInline(width, FX_Div(percent, FX32_CONST(100)));
    G3_OrthoW(0, FX32_CONST(192), 0, FX32_CONST(256), -FX32_CONST(1024), FX32_CONST(1024), FX32_CONST(1024), NULL);
    G3_MtxMode(GX_MTXMODE_POSITION);
    G3_Identity();
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, alpha, GX_POLYGON_ATTR_MISC_NONE);
    G3_TexImageParam(GX_TEXFMT_NONE, GX_TEXGEN_NONE, GX_TEXSIZE_S8, GX_TEXSIZE_T8, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE,
                     GX_TEXPLTTCOLOR0_TRNS, 0);
    if (length) {
        G3_PushMtx();
        G3_Translate(x, y, FX32_CONST(1024));
        G3_Scale(length, height, FX32_ONE);
        G3_Begin(GX_BEGIN_QUADS);
        G3_Color(GX_RGB(red, green, blue));
        G3_Vtx10(0, 0, 0);
        G3_Vtx10(FX32_ONE, 0, 0);
        G3_Vtx10(FX32_ONE, FX32_ONE, 0);
        G3_Vtx10(0, FX32_ONE, 0);
        G3_End();
        G3_PopMtx(1);

    } else if (red + green + blue == 0) {
        G3_PushMtx();
        G3_Translate(x + length, y, FX32_CONST(1024));
        G3_Scale(width - length, height, FX32_ONE);
        G3_Begin(GX_BEGIN_QUADS);
        G3_Color(GX_RGB(0, 0, 0));
        G3_Vtx10(0, 0, 0);
        G3_Vtx10(FX32_ONE, 0, 0);
        G3_Vtx10(FX32_ONE, FX32_ONE, 0);
        G3_Vtx10(0, FX32_ONE, 0);
        G3_End();
        G3_PopMtx(1);

        return;
    }
    if (width > length) {
        G3_PushMtx();
        G3_Translate(x + length, y, FX32_CONST(1024));
        G3_Scale(width - length, height, FX32_ONE);
        G3_Begin(GX_BEGIN_QUADS);
        G3_Color(GX_RGB(9, 9, 9));
        G3_Vtx10(0, 0, 0);
        G3_Vtx10(FX32_ONE, 0, 0);
        G3_Vtx10(FX32_ONE, FX32_ONE, 0);
        G3_Vtx10(0, FX32_ONE, 0);
        G3_End();
        G3_PopMtx(1);
    }
}

void cMainEffect::SetPrinting(bool printing) {
    mPrinting = printing;
    this->ClearMessage();
    if (mPrinting) {
        GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
        this->StartText(3);
    } else {
        GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
        this->FinishText();
    }
}

void cMainEffect::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

s32 cMainEffect::DrawStroke(s32 id, s32 arg, s16 *values, u16 count) {
    if (mDrawStrokes) {
        *values = DrawTouchStroke(mText, mTextChars.GetTileOffset(3), id, arg, count);
        if ((u16) *values == 0xffff) {
            *values = count;
            return 1;
        }
    }
    return 0;
}

void cMainEffect::ClearAllText() {
    this->ClearText();
    this->ClearMessage();
}

void cMainEffect::ClearMessage() {
    MI_CpuClearFast(mMessageText, sizeof(mMessageText));
}

void cMainEffect::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainEffect::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        MenuManager *menu = MenuManager::GetInstance();
        MI_CpuCopyFast(menu->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        menu->GetMainOam()->Clear();
        MI_CpuCopyFast(mMessageText, mMessageChars.GetAddress(), sizeof(mMessageText));
        if (mEffectId != 0) {
            MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        }
    }
}

void cMainEffect::FreeGraphics() {
    s32 i;
    if (!mDigitChars.IsAllocated()) {
        return;
    }
    MenuManager *menu = MenuManager::GetInstance();
    this->ClearMessage();
    MI_CpuCopyFast(mMessageText, mMessageChars.GetAddress(), sizeof(mMessageText));
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    this->UnloadMessage();
    menu->GetMainOam()->Clear();
    MI_CpuCopyFast(menu->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    mDigitCells.Free();
    mDigitAnimations.Free();
    mCursorCells.Free();
    mCursorAnimations.Free();
    mCells.Free();
    mAnimations.Free();
    menu->GetMainObj()->FreeChars(&mDigitChars);
    menu->GetMainObj()->FreeChars(&mCursorChars);
    menu->GetMainObj()->FreeChars(&mObjChars);
    menu->GetMainObjPalette()->FreePalette(&mDigitPalette);
    menu->GetMainObjPalette()->FreePalette(&mCursorPalette);
    menu->GetMainObjPalette()->FreePalette(&mObjPalette);
    this->FreeFaces();
    for (i = 0; i < 12; i++) {
        if (mIcons[i].mLoaded) {
            mIcons[i].mChars.Free();
            mIcons[i].mPalette.Free();
            mIcons[i].mCells.Free();
            mIcons[i].mAnimations.Free();
            mIcons[i].mLoaded = false;
        }
        mPacks[i].Free();
    }
    for (s32 i = 0; i < 4; i++) {
        menu->GetMainObj()->FreeChars(&mIconVram[i].mChars);
        menu->GetMainObjPalette()->FreePalette(&mIconVram[i].mPalette);
    }
    for (s32 i = 0; i < 2; i++) {
        this->FreeEmotion(i);
    }
    menu->GetMainBg()->FreeChars(&mBgChars);
    menu->GetMainBg()->FreeChars(&mBlank);
    menu->GetMainBg()->FreeChars(&mMessageChars);
    menu->GetMainBg()->FreeChars(&mTextChars);
    menu->GetMainBgPalette()->FreePalette(&mBgPalette);
    menu->GetMainBgPalette()->FreePalette(&mTextPalette);
    menu->GetMainBg()->FreeScreen(&mBg1);
    menu->GetMainBg()->FreeScreen(&mBg2);
    menu->GetMainBg()->FreeScreen(&mBg3);
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cMainEffect::Release() {
    if (mSelf) {
        this->FreeGraphics();
        mSelf = NULL;
    }
}

void cMainEffect::ResetButtons() {
    MenuManager *menu = MenuManager::GetInstance();
    if (!menu->mUnk_1013) {
        return;
    }
    menu->mPressedButton = 0xff;
    menu->SetButtonState(0, 1, 0);
    menu->SetButtonState(1, 1, 0);
    menu->SetButtonState(37, 0, 0);
    menu->SetButtonState(18, 1, 0);
    menu->SetButtonState(19, 1, 0);
    menu->SetButtonState(20, 1, 0);
    menu->SetButtonState(21, 1, 0);
    menu->SetButtonState(22, 1, 0);
    menu->SetButtonState(23, 1, 0);
    menu->SetButtonState(24, 1, 0);
    menu->SetButtonState(25, 1, 0);
    menu->SetButtonState(26, 1, 0);
    menu->SetButtonState(27, 1, 0);
    menu->SetButtonState(28, 1, 0);
    menu->SetButtonState(29, 1, 0);
    menu->SetButtonState(31, 1, 0);
    menu->SetButtonState(32, 1, 0);
    menu->SetButtonState(33, 1, 0);
    menu->SetButtonState(34, 1, 0);
    menu->SetButtonState(35, 1, 0);
    menu->SetButtonState(30, 1, 0);

    if (menu->mTownIcons) {
        menu->SetButtonState(2, 0, 0);
        menu->SetButtonState(3, 0, 0);
        menu->SetButtonState(4, 0, 0);
        menu->SetButtonState(5, 0, 0);
        menu->SetButtonState(6, 0, 0);
        menu->SetButtonState(7, 0, 0);
        menu->SetButtonState(8, 0, 0);
        menu->SetButtonState(9, 0, 0);
        menu->SetButtonState(10, 0, 0);
        menu->SetButtonState(11, 0, 0);
        menu->SetButtonState(12, 0, 0);
        menu->SetButtonState(13, 0, 0);
        menu->SetButtonState(38, 0, 0);
        menu->SetButtonState(36, 0, 0);

        menu->mShortcutSlot = 4;
        return;
    }
    if (gGameData->mFlags->Test(GameData::FLAG_SHORTCUTS_HIDDEN)) {
        menu->SetButtonState(2, 0, 0);
        menu->SetButtonState(3, 0, 0);
        menu->SetButtonState(4, 0, 0);
        menu->SetButtonState(5, 0, 0);
        menu->SetButtonState(6, 0, 0);
        menu->SetButtonState(7, 1, 0);
        menu->SetButtonState(8, 0, 0);
        menu->SetButtonState(9, 1, 0);

    } else {
        menu->SetButtonState(2, 1, 0);
        menu->SetButtonState(3, 1, 0);
        menu->SetButtonState(4, 1, 0);
        menu->SetButtonState(5, 1, 0);
        menu->SetButtonState(6, 1, 0);
        menu->SetButtonState(7, 0, 0);
        menu->SetButtonState(8, 1, 0);
        menu->SetButtonState(9, 0, 0);
    }
    if (gGameData->mFlags->Test(GameData::FLAG_FACES_HIDDEN)) {
        menu->SetButtonState(10, 0, 0);
        menu->SetButtonState(11, 0, 0);
        menu->SetButtonState(12, 0, 0);
        menu->SetButtonState(13, 1, 0);

    } else {
        menu->SetButtonState(10, gCharacterManager->GetCharacter(1) != NULL, 0);
        menu->SetButtonState(11, gCharacterManager->GetCharacter(2) != NULL, 0);
        bool empty = !gCharacterManager->GetCharacter(1) && !gCharacterManager->GetCharacter(2);
        menu->SetButtonState(12, !empty, 0);
        menu->SetButtonState(13, 0, 0);
    }
    menu->SetButtonState(14, 1, 0);
    menu->SetButtonState(15, 1, 0);
    menu->SetButtonState(16, 1, 0);
    menu->SetButtonState(17, 1, 0);

    if (mTacticsWindow) {
        cCharacter *character = gCharacterManager->GetCharacter(menu->GetCharacterSlot());
        s32 index             = this->GetTacticsIndex(character->mJob, character->mTactics);
        menu->SetButtonState(14 + index, 1, 1);
        menu->mPressedButton = menu->GetCharacterSlot() + 9;
    } else {
        menu->SetButtonState(38, 0, 0);
    }
    menu->SetButtonState(36, 0, 0);
    menu->mShortcutSlot = 4;
    if (gGameData->IsOptionEnabled(16)) {
        if (menu->mShowSkill) {
            menu->mShowSkill      = 0;
            cFieldMenuMap *map    = static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu());
            map->mBackgroundReady = false;
            MenuManager::GetInstance()->GetSubMenu()->ClearAllText();
            this->ClearAllText();
        }
        if (menu->mShowItem) {
            menu->mShowItem = 0;
            this->ClearAllText();
        }
    }
}

u8 cMainEffect::HandleTouch(MenuTouch *touch, u8 result) {
    s32 mainMenu, subMenu;
    MenuManager *menu = MenuManager::GetInstance();
    GameData *game    = gGameData;
    if (CAdvManager::GetInstance()->mScript->IsRunning()) {
        return 0;
    }
    if ((game->mMapType < GameData::MAP_TOWER_LOW || game->mMapType > GameData::MAP_TOWER_HIGH) &&
        game->mMapType != GameData::MAP_TOWER_CHAT) {
        if (!game->mFlags->Test(GameData::FLAG_NO_MENU_BUTTON) && gFieldController->mMenuEnabled &&
            this->TouchButton(touch, 0, &result, true)) {
            menu->mTransition                                      = 8;
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 1;
            MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 11;
            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
            gFieldController->SetMode(FieldController::MODE_MENU);
            game->mMode = 6;

            menu->SetCharacterSlot(0);
            menu->SetMainPage(0);
            menu->SetGuildPage(0xff);
            gSoundManager->PlaySound(4);
        } else if (gFieldController->mMenuEnabled && gPadPressed == PAD_BUTTON_R && gPadHeld == PAD_BUTTON_R) {
            this->CancelShortcut();
            menu->ClearButtons();
            menu->SetButtonState(0, 1, 0);

            menu->mTransition                                      = 8;
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 1;
            MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 35;
            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
            gFieldController->SetMode(FieldController::MODE_MENU);
            game->mMode = 6;

            gSoundManager->PlaySound(4);
            MenuManager::GetInstance()->SetMode(1);
        }
    }
    if (this->TouchButton(touch, 1, &result, true)) {
        u8 local                 = Multiplayer::GetLocalPlayerId();
        cCharacterManager *chars = gCharacterManager;
        cCharacter *character    = chars->GetCharacter(local);
        if (character->mStats.GetHp() > 0 && !character->mStats.mSettings.mBits.mDead) {
            if (character->mStats.mConditions.mActive[cCondition::BLIND]) {
                gSoundManager->PlaySound(2);
            } else {
                game->ChangeCameraDistance(0, 0);
                gSoundManager->PlaySound(0);
            }
        }
    }
    if (game->mMapType == GameData::MAP_TOWER_CHAT && this->TouchButton(touch, 30, &result, true)) {
        menu->mEditMessage                                     = 13;
        menu->mTransition                                      = 8;
        menu->mKeepSubMenu                                     = true;
        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 36;
        MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
        gFieldController->SetMode(FieldController::MODE_MENU);
        FadeManager::GetInstance()->FadeOut(true, false, 0, 8);
        game->mMode = 6;
        gSoundManager->PlaySound(4);
    }
    if (!game->mFlags->Test(GameData::FLAG_NO_SHORTCUTS)) {
        for (s32 i = 0; i < 4; i++) {
            if (this->HitButton(touch, i + 2) && (touch->flags & 1) && !(touch->flags & 2)) {
                this->PressShortcut(i);
                result = 1;
                if (this->SelectShortcut(i)) {
                    return 1;
                }
            }
        }
    }
    u8 local                 = Multiplayer::GetLocalPlayerId();
    cCharacterManager *chars = gCharacterManager;
    cCharacter *character    = chars->GetCharacter(local);
    if (character->mStats.GetHp() > 0 && !character->mStats.mSettings.mBits.mDead) {
        if (this->TouchButton(touch, 6, &result, true)) {
            ShortcutManager::GetInstance()->NextPage();
            this->func_ov008_02155488();
            this->ReloadIcons();
            gSoundManager->PlaySound(0);
        }
        if (this->TouchButton(touch, 8, &result, true)) {
            this->HideShortcuts();
            gSoundManager->PlaySound(0);
        }
        if (this->TouchButton(touch, 9, &result, true)) {
            this->ShowShortcuts();
            gSoundManager->PlaySound(0);
        }
    }
    if (!gGameData->mMultiplayerMode) {
        if (this->TouchButton(touch, 12, &result, true)) {
            this->HideFaces();
            gSoundManager->PlaySound(0);
        }
        if (this->TouchButton(touch, 13, &result, true)) {
            this->ShowFaces();
            gSoundManager->PlaySound(0);
        }
        if (!gGameData->mFlags->Test(GameData::FLAG_NO_PARTY_PICKING)) {
            bool targeting = false;
            if (gFieldController->mMode == FieldController::MODE_SKILL) {
                s16 id;
                s32 skill = menu->mActiveSkill;
                if (skill != -1) {
                    SkillManager *skills = SkillManager::GetInstance();
                    id                   = skills->mSkills[skill].mSkillId;
                    if (id != -1) {
                        u8 type = cSkillDatabase::GetInstance()->GetSkill(id)->GetTargetType();
                        if (type == 4 || type == 5) {
                            targeting = true;
                        }
                    }
                }
            } else if (gFieldController->mMode == FieldController::MODE_ITEM) {
                targeting = true;
            }
            if (!targeting) {
                for (s32 i = 0; i < 2; i++) {
                    if (gCharacterManager->GetCharacter(i + 1) && this->HitButton(touch, i + 10)) {
                        if ((touch->flags & 1) && !(touch->flags & 2)) {
                            this->CloseTacticsWindow();
                            if (i + 10 == menu->mPressedButton) {
                                break;
                            }
                            this->CancelShortcut();
                            menu->SetButtonState(38, 0, 0);
                            menu->SetButtonState(i + 10, 1, 1);
                            menu->mPressedButton = i + 10;
                            result               = 1;
                        }
                        if ((touch->flags & 4) && i + 10 == menu->mPressedButton) {
                            menu->SetButtonState(38, 1, 0);
                            menu->SetButtonState(i + 10, 1, 0);
                            this->OpenTacticsWindow(i);
                            gSoundManager->PlaySound(0);
                        }
                    }
                }
                if (mTacticsWindow) {
                    for (s32 i = 0; i < 4; i++) {
                        if (!this->HitButton(touch, i + 14)) {
                            continue;
                        }
                        cCharacter *member = gCharacterManager->GetCharacter(menu->GetCharacterSlot());
                        u16 index          = this->GetTacticsIndex(member->mJob, member->mTactics);
                        if ((touch->flags & 1) && !(touch->flags & 2)) {
                            menu->SetButtonState(14 + index, 1, 0);
                            menu->SetButtonState(i + 14, 1, 1);
                            menu->mPressedButton = i + 14;
                            result               = 1;
                        }
                        if ((touch->flags & 4) && i + 14 == menu->mPressedButton) {
                            menu->SetButtonState(i + 14, 1, 0);
                            member->mTactics = this->GetTactics(member->mJob, i);
                            this->CloseTacticsWindow();
                            gSoundManager->PlaySound(0);
                        }
                    }
                }
            }
        }
    }
    if (!game->mFlags->Test(GameData::FLAG_NO_MENU_BUTTON) &&
        (game->mMapType < GameData::MAP_TOWER_LOW || game->mMapType > GameData::MAP_TOWER_HIGH) &&
        game->mMapType != GameData::MAP_TOWER_CHAT && !gFieldController->mChoosingMessage && gFieldController->mMenuEnabled &&
        !CAdvManager::GetInstance()->mScript->IsRunning()) {
        if (gPadPressed & (PAD_BUTTON_A | PAD_BUTTON_X | PAD_BUTTON_Y | PAD_BUTTON_B)) {

            if (gPadPressed & PAD_BUTTON_A) {
                mainMenu = 11;
                subMenu  = 1;
                menu->SetMainPage(0);
            } else if (gPadPressed & PAD_BUTTON_X) {
                mainMenu = 13;
                subMenu  = 6;
                menu->SetMainPage(1);
            } else if (gPadPressed & PAD_BUTTON_Y) {
                mainMenu = 17;
                subMenu  = 1;
                MenuManager::GetInstance()->SetMode(0);
                gCharacterManager->GetCharacter(0)->mStats.mConditions.RefreshStats();
                MenuManager::GetInstance()->CalculateStats(true);
                menu->SetMainPage(1);
            } else if (gPadPressed & PAD_BUTTON_B) {
                mainMenu = 12;
                subMenu  = 6;
                menu->SetMainPage(0);
            }
            if (gFieldController->mMode == FieldController::MODE_SKILL) {
                MenuManager::GetInstance()->CancelShortcutSkill(1);
            }
            MenuManager::GetInstance()->ChangeMenus(mainMenu, subMenu);
            menu->SetCharacterSlot(0);
            menu->SetGuildPage(0xff);
            gSoundManager->PlaySound(4);
        }
    }
    return result;
}

u8 cMainEffect::HandleBranchTouch(MenuTouch *touch, u8 result) {
    MenuManager::GetInstance();
    if (mShowBranches) {
        switch (mBranch) {
            case 2:
                for (s32 i = 0; i < 2; i++) {
                    if (mBranchButtons[i] && this->TouchButton(touch, i + 21, &result, false)) {
                        this->SelectBranch(i);
                        gSoundManager->PlaySound(0);
                    }
                }
                break;
            case 3: {
                if (mMotion.mSlots[0].type == 4 || mMotion.mSlots[1].type == 4 || mMotion.mSlots[2].type == 4) {
                    break;
                }
                s32 end   = 3;
                s32 start = 0;
                if (mBranchPage == 0) {
                    start = 3;
                    end   = 5;
                } else if (mBranchPage == 1) {
                    start = 0;
                    end   = 3;
                } else if (mBranchPage == 2) {
                    start = 0;
                    end   = 3;
                }
                for (s32 i = start; i < end; i++) {
                    if (this->TouchButton(touch, i + 31, &result, false)) {
                        if (mBranchPage == 0) {
                            if (i == 3) {
                                this->ChangeBranchPage(1);
                                gSoundManager->PlaySound(0);
                            } else {
                                this->SelectBranch(0);
                                gSoundManager->PlaySound(1);
                            }
                        } else if (mBranchPage == 1) {
                            if (i == 0) {
                                this->SelectBranch(1);
                                gSoundManager->PlaySound(0);
                            } else if (i == 1) {
                                this->ChangeBranchPage(2);
                                gSoundManager->PlaySound(0);
                            } else {
                                this->ChangeBranchPage(0);
                                gSoundManager->PlaySound(1);
                            }
                        } else if (mBranchPage == 2) {
                            if (i == 0) {
                                this->SelectBranch(2);
                                gSoundManager->PlaySound(0);
                            } else if (i == 1) {
                                this->SelectBranch(3);
                                gSoundManager->PlaySound(0);
                            } else {
                                this->ChangeBranchPage(1);
                                gSoundManager->PlaySound(1);
                            }
                        }
                    }
                }
                break;
            }
            case 4:
                if (mMotion.mSlots[2].type == 1) {
                    for (s32 i = 0; i < 3; i++) {
                        if (this->TouchButton(touch, i + 23, &result, false)) {
                            this->SelectBranch(i);
                            if (i < 2) {
                                gSoundManager->PlaySound(0);
                            } else {
                                gSoundManager->PlaySound(1);
                            }
                        }
                    }
                }
                break;
            default:
                for (s32 i = 0; i < 3; i++) {
                    if (mBranchButtons[i] && this->TouchButton(touch, i + 18, &result, false)) {
                        this->SelectBranch(i);
                        gSoundManager->PlaySound(0);
                    }
                }
                break;
        }
    }
    return result;
}

u8 cMainEffect::HandleGameOverTouch(MenuTouch *touch, u8 result) {
    MenuManager *menu = MenuManager::GetInstance();
    GameData *game    = gGameData;
    if (mGameOver) {
        if (mMotion.mSlots[4].x < 256) {
            GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
            gSoundManager->PlayBgm(21, 0);
        }
        if (mMotion.mSlots[5].type != 4) {
            GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
            for (s32 i = 0; i < 2; i++) {
                if (this->TouchButton(touch, 28 + i, &result, false)) {
                    game->mFlags->Clear(GameData::FLAG_NO_WINGS);
                    game->mFlags->Clear(GameData::FLAG_NO_TEMPORARY_SAVE);
                    game->mFlags->Clear(GameData::FLAG_NO_SPAWNS);
                    game->mFlags->Clear(GameData::FLAG_NO_AI);
                    game->mFlags->Clear(GameData::FLAG_CONTINUING);
                    if (i == 1) {
                        GX_DispOff();
                        GXS_DispOff();
                        OS_WaitVBlankIntr();
                        OS_WaitVBlankIntr();
                        OS_ResetSystem(OS_GetResetParameter() + 1);
                    } else if (i == 0) {
                        game->mFlags->Set(GameData::FLAG_CONTINUING);
                        u32 zeny = Inventory::GetInstance()->mZeny;
                        Inventory::GetInstance()->SubtractMoney(zeny / 4);
                        cGuildManager::GetInstance()->SubtractFame(10);
                        if (game->mProgress < 201) {
                            gFieldController->ChangeMap(GameData::MAP_YUSIDRA_CAVES, 7, 0, 0);
                        } else if (game->mFlags->Test(1919) && game->mProgress < 800) {
                            gFieldController->ChangeMap(GameData::MAP_EAST_MJOLNIR, 2, 4, 0);
                        } else {
                            menu->mContinued       = 1;
                            FieldController *field = gFieldController;
                            field->ChangeMap(gGameData->GetContinueMap(), 0, 0, 0);
                        }
                    }
                    gSoundManager->PlaySound(0);
                }
            }
        }
    }
    return result;
}

bool cMainEffect::HitButton(MenuTouch *touch, u8 index) {
    if (MenuManager::GetInstance()->IsButtonEnabled(index) && index != 0xff && touch->x >= sButtons[index].left &&
        touch->x <= sButtons[index].right && touch->y >= sButtons[index].top && touch->y <= sButtons[index].bottom) {
        return true;
    }
    return false;
}

bool cMainEffect::TouchButton(MenuTouch *touch, u8 index, u8 *result, bool reset) {
    MenuManager *menu = MenuManager::GetInstance();
    if (this->HitButton(touch, index)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            if (reset) {
                this->CloseSelection();
            }
            menu->SetButtonState(index, 1, 1);
            menu->mPressedButton = index;
            *result              = 1;
        }
        if ((touch->flags & 4) && index == menu->mPressedButton) {
            if (reset) {
                menu->ClearButtons();
            }
            menu->SetButtonState(index, 1, 0);
            return true;
        }
    }
    return false;
}

bool cMainEffect::CancelButton(MenuTouch *touch, u8 index) {
    if (MenuManager::GetInstance()->IsButtonEnabled(index) && index != 0xff && (touch->flags & 2) &&
        (touch->x < sButtons[index].left || touch->x > sButtons[index].right || touch->y < sButtons[index].top ||
         touch->y > sButtons[index].bottom)) {
        return true;
    }
    return false;
}

void cMainEffect::ReloadIcons() {
    u8 page = ShortcutManager::GetInstance()->GetCurrentPage();
    for (s32 i = 0; i < 4; i++) {
        s32 index = page * 4 + i;
        if (ShortcutManager::GetInstance()->GetSlot(page, i)->mType != 3) {
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mIconVram[i].mChars, &mIcons[index].mChars);
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mIconVram[i].mPalette, &mIcons[index].mPalette);
        }
    }
    mReloadIcons = false;
}

void cMainEffect::func_ov008_02155488() {}

void cMainEffect::FinishText() {
    mCharsShown = mMessage.mLength;
    mCharTimer  = 0;
    mCharDelay  = 1;
    if (mPage + 1 < mMessage.mPageCount) {
        mHasNextPage = true;
    } else {
        mHasNextPage = false;
    }
    mRedraw = true;
}

void cMainEffect::ShowNextPage() {
    ++mPage;
    MenuManager::GetInstance()->SetButtonState(37, 0, 0);
    this->SetPrinting(true);
    mMessage.SetMessage(mMessageId, mPage);
    mHasNextPage = false;
}

void cMainEffect::ResetMessage() {
    mMessage.SetMessage(0);
    mMessageId = 0;
    this->ResetText();
    mMessageOpen = 0;
}

bool cMainEffect::LoadMessage(const char *file) {
    this->UnloadMessage();
    mMessageBuffer.LoadFile(file);
    mMessage.SetData(mMessageBuffer.mData);
    mMessage.mLineSpacing = 4;
    this->ResetMessage();
    return true;
}

void cMainEffect::UnloadMessage() {
    if (mMessageBuffer.mData) {
        mMessageBuffer.Free();
    }
}

bool cMainEffect::ShowMessage(u16 id) {
    mUnk_1C = id;
    mPage   = 0;
    this->SetPrinting(true);
    gFieldController->SetMode(FieldController::MODE_MESSAGE);
    MenuManager::GetInstance()->SetButtonState(0, 0, 0);
    MenuManager::GetInstance()->SetButtonState(1, 0, 0);

    mMessage.SetMessage(id, mPage);

    mMessageId   = id;
    mHasNextPage = false;
    mMessageOpen = 1;

    return true;
}

void cMainEffect::ShowTreasure(ItemType type, s32 id, s32 quantity) {
    mUnk_1C = 0;
    mPage   = 0;
    this->SetPrinting(true);
    gFieldController->SetMode(FieldController::MODE_MESSAGE);
    MenuManager::GetInstance()->SetButtonState(0, 0, 0);
    MenuManager::GetInstance()->SetButtonState(1, 0, 0);

    if (Inventory::GetInstance()->GetQuantity(type, id, 1) <= 99 - quantity) {
        Inventory::GetInstance()->AddItem(type, id, quantity, true, true);
        cItemBase *item = cItemDatabase::GetInstance()->GetItem(type, id);
        s32 lang        = gGameData->mLanguage;
        mMessage.Format(sTreasureNames[sTreasureCount * lang], item->GetName(), quantity);
    } else {
        mMessage.Format((sTreasureNames + 1)[sTreasureCount * gGameData->mLanguage]);
    }

    mMessageId   = 0;
    mHasNextPage = false;
    mMessageOpen = 1;
}

void cMainEffect::SetSmithyMes() {
    MenuManager *menu = MenuManager::GetInstance();
    ItemType type     = (ItemType) menu->mSmithyItemType;
    s32 id            = menu->mSmithyItemId;
    s32 refine        = menu->mSmithyRefine;

    mUnk_1C = 0;
    mPage   = 0;
    this->SetPrinting(true);
    gFieldController->SetMode(FieldController::MODE_MESSAGE);
    menu->SetButtonState(0, 0, 0);
    menu->SetButtonState(1, 0, 0);

    if (menu->mSmithyResult == 1) {
        cItemBase *item = cItemDatabase::GetInstance()->GetItem(type, id);
        s32 lang        = gGameData->mLanguage;
        mMessage.Format(sSmithyNames[sSmithyCount * lang], item->GetName(), refine);
    } else {
        cItemBase *item = cItemDatabase::GetInstance()->GetItem(type, id);
        s32 lang        = gGameData->mLanguage;
        mMessage.Format((sSmithyNames + 1)[sSmithyCount * lang], item->GetName());
    }

    mMessageId   = 0;
    mHasNextPage = false;
    mMessageOpen = 1;

    if (menu->mSmithyResult != 1) {
        s32 slot                    = MenuManager::GetInstance()->mEquipSlot;
        u8 member                   = MenuManager::GetInstance()->GetCharacterSlot();
        cCharacter *const character = gCharacterManager->GetCharacter(member);
        if (slot == SLOT_HELMET) {
            character->LoadParts(0xffff, 2);
        }
    }
}

void cMainEffect::SetMessageNumber(s32 number) {
    mMessage.mNumber = number;
}

void cMainEffect::CloseMessage(bool unload) {
    if (unload) {
        this->UnloadMessage();
    }
    MenuManager::GetInstance()->GetMainMenu()->SetPrinting(false);
    MenuManager::GetInstance()->SetButtonState(0, 1, 0);
    MenuManager::GetInstance()->SetButtonState(1, 1, 0);
    MenuManager::GetInstance()->SetButtonState(37, 0, 0);
    mMessageOpen = 0;
}

void cMainEffect::OpenTacticsWindow(u8 id) {
    mTacticsWindow = true;
    gFieldController->SetMode(FieldController::MODE_TACTICS);
    MenuManager *menu = MenuManager::GetInstance();
    menu->SetCharacterSlot(id + 1);
    cCharacter *character = gCharacterManager->GetCharacter(id + 1);
    u16 index             = this->GetTacticsIndex(character->mJob, character->mTactics);
    MenuManager::GetInstance()->SetButtonState(14 + index, 1, 1);
    this->ClearText();
    for (s32 i = 0; i < 4; i++) {
        s32 tactics = this->GetTactics(character->mJob, i);
        MenuManager::GetInstance()->SetMenuMessage(tactics + 196);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 6, 26 + i * 16, 0, 0);
    }
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
}

void cMainEffect::CloseTacticsWindow() {
    mTacticsWindow = false;
    this->ResetButtons();
    this->ClearText();
    gFieldController->SetMode(FieldController::MODE_FIELD);
    MenuManager::GetInstance()->SetCharacterSlot(0);
}

void cMainEffect::ShowGameOver() {
    MenuManager *menu = MenuManager::GetInstance();
    this->CloseSelection();
    cBuffer buffer(0);
    mGameOver = true;
    mShowHud  = false;
    gFieldController->SetMode(FieldController::MODE_GAME_OVER);
    this->ClearMessage();
    this->ClearText();
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_OBJ);
    G2_SetBG2Priority(1);

    {
        buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1581_gameover_nsc.bin"));
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2, false);
    }

    if (mBg3.IsAllocated()) {
        menu->GetMainBg()->FreeScreen(&mBg3);
    }
    G2_SetBG3Priority(2);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x00000);
    menu->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 2, 2);

    {
        buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1584_gaovwin_nsc.bin"));
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 2, false);
    }

    for (s32 i = 0; i < 2; i++) {
        menu->SetButtonState(28 + i, 1, 0);
    }
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_OBJ);
    gSoundManager->StopBgm(cTaskManager::GetInstance()->mHalfFrameRate ? 60 : 120);
    mMotion.MoveX(4, 2000, -12, 0, 4, true);
    mMotion.MoveX(4, 2256, -12, 0, 5, true);
}

void cMainEffect::HideGameOver() {
    cBuffer buffer(0);
    mGameOver = false;
    mShowHud  = true;
    this->ResetButtons();
    this->ClearText();
    gFieldController->SetMode(FieldController::MODE_FIELD);
    G2_SetBG2Priority(2);

    {
        buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1580_meswin_l_nsc.bin"));
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2, false);
    }

    this->Stop2DEffect();
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
}

void cMainEffect::StartMultiGameOver() {
    CAdvManager::GetInstance()->mScript->Start("/script/event/multi_gameover.lbn");
}

void cMainEffect::LoadBranchScreen() {
    cBuffer buffer(0);
    if (mBranch == 2) {
        buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1585_meswin_nsc.bin"));
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2, false);
    } else if (mBranch == 3) {
        buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1586_mulwin2_nsc.bin"));
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2, false);
    } else {
        buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1583_mulwin_nsc.bin"));
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2, false);
    }
}

void cMainEffect::LoadMessageScreen() {
    cBuffer buffer(0);
    G2_SetBG2Priority(2);

    {
        buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1580_meswin_l_nsc.bin"));
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2, false);
    }
}

void cMainEffect::SetBranchSelect(s32 count) {
    MenuManager *menu = MenuManager::GetInstance();
    mShowBranches     = 1;
    s32 index         = 0;
    mBranchResult     = 0;
    switch (count) {
        case 0:
            mBranchButtons[0] = false;
            mBranchButtons[1] = true;
            mBranchButtons[2] = true;
            break;
        case 1:
            mBranchButtons[0] = true;
            mBranchButtons[1] = true;
            mBranchButtons[2] = true;
            index             = 2;
            break;
        case 2:
            gFieldController->SetMode(FieldController::MODE_BRANCH);
            mBranchButtons[0] = true;
            mBranchButtons[1] = true;
            mBranchButtons[2] = false;
            index             = 5;
            break;
        case 3:
            gFieldController->SetMode(FieldController::MODE_BRANCH);
            break;
        case 4:
            gFieldController->SetMode(FieldController::MODE_BRANCH);
            break;
    }
    this->ClearText();
    if (count == 2) {
        for (s32 i = 0; i < 2; i++) {
            if (mBranchButtons[i]) {
                menu->SetMenuMessage(sBranchLabels[index]);
                this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 14, 78 + i * 32, 0, 0);
                menu->SetButtonState(21 + i, 1, 0);
                index++;
            }
        }
        this->LoadBranchScreen();
        GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);

    } else if (count == 3) {
        for (u8 i = 0; i < 3; i++) {
            menu->SetButtonState(i + 31, 1, 0);
        }
        mMotion.MoveY(4, 0, 6, 16, 0, false);
        mMotion.MoveY(4, 0, 6, 48, 1, false);

        mBranchPage = 0;
        this->LoadBranchScreen();
        GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);

    } else if (count == 4) {
        for (u8 i = 0; i < 3; i++) {
            menu->SetButtonState(i + 23, 1, 0);
        }
        mMotion.MoveY(4, 0, 6, 0, 0, false);
        mMotion.MoveY(4, 0, 6, 32, 1, false);
        mMotion.MoveY(4, 0, 6, 64, 2, false);

        this->LoadBranchScreen();
        GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);

    } else {
        for (s32 i = 0; i < 3; i++) {
            if (mBranchButtons[i]) {
                menu->SetMenuMessage(sBranchLabels[index]);
                this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 208, 83 + i * 25, 0, 0);
                menu->SetButtonState(18 + i, 1, 0);
                index++;
            }
        }
        GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    }
    menu->SetButtonState(37, 0, 0);
}

void cMainEffect::SelectBranch(s16 result) {
    for (s32 i = 0; i < 3; i++) {
        mBranchButtons[i] = false;
    }
    mShowBranches = 0;
    mBranchResult = result;
    switch (mBranch) {
        case 0:
            --mBranchResult;
            break;
        case 2:
        case 3:
        case 4:
            gFieldController->SetMode(FieldController::MODE_FIELD);
            GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
            this->LoadMessageScreen();
            break;
    }
    mBranch = -1;
    this->ResetButtons();
    this->ClearText();
}

void cMainEffect::ChangeBranchPage(u8 page) {
    switch (page) {
        case 0:
            mMotion.MoveY(4, 0, 6, 16, 0, false);
            mMotion.MoveY(4, 0, 6, 48, 1, false);
            break;
        case 1:
        case 2:
            mMotion.MoveY(4, 0, 6, 0, 0, false);
            mMotion.MoveY(4, 0, 6, 32, 1, false);
            mMotion.MoveY(4, 0, 6, 64, 2, false);
            break;
    }
    mBranchPage = page;
    this->ClearText();
}

void cMainEffect::Start2DEffect(u16 id) {
    MenuManager *menu = MenuManager::GetInstance();
    cBuffer buffer(0);
    mEffectId = id;
    FS_ChangeDir(gGameData->Get2DPath("/effect2d/"));
    switch (id) {
        case 0:
            GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_OBJ);
            G2_SetBG3Priority(2);
            G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x08000);
            if (mTextChars.IsAllocated()) {
                menu->GetMainBg()->FreeChars(&mTextChars);
            }
            if (mBg3.IsAllocated()) {
                menu->GetMainBg()->FreeScreen(&mBg3);
            }
            menu->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 2, 2);

            {
                buffer.Load("efc4107_gaseffect_ncl.bin");
                cNcl file(buffer.mData);
                menu->GetMainBgPalette()->Allocate(&mEffectPalette, file.GetSize());
                MI_CpuCopyFast(file.GetColors(), mEffectPalette.GetAddress(), file.GetSize());
            }
            {
                buffer.Load("efc4107_gaseffect_ncg.bin");
                cNcg file(buffer.mData);
                menu->GetMainBg()->AllocateTiles(&mTextChars, 8, 32 * 24);
                MI_CpuCopyFast(file.GetTiles(), mTextChars.GetAddress(), file.GetSize());
            }
            {
                buffer.Load("efc4107_gaseffect_nsc.bin");
                cNsc file(buffer.mData);
                CopyBgScreen(file, mBg3, mTextChars, mEffectPalette, 3, false);
            }

            G2_BlendNone();
            G2_SetBlendAlpha(GX_PLANEMASK_BG3, GX_PLANEMASK_BG0, 16, 16);
            GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
            break;
        case 1: {
            GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_OBJ);
            if (mBgChars.IsAllocated()) {
                menu->GetMainBg()->FreeChars(&mBgChars);
            }
            if (mBg2.IsAllocated()) {
                menu->GetMainBg()->FreeScreen(&mBg2);
            }
            menu->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 0, 1);

            {
                buffer.Load("efc4107_gaseffect_ncl.bin");
                cNcl file(buffer.mData);
                menu->GetMainBgPalette()->Allocate(&mEffectPalette, file.GetSize());
                MI_CpuCopyFast(file.GetColors(), mEffectPalette.GetAddress(), file.GetSize());
            }
            {
                buffer.Load("efc4107_gaseffect_ncg.bin");
                cNcg file(buffer.mData);
                menu->GetMainBg()->AllocateChars(&mBgChars, 4, file.GetSize());
                MI_CpuCopyFast(file.GetTiles(), mBgChars.GetAddress(), file.GetSize());
            }
            {
                buffer.Load("sis1582_obi_bg1_nsc.bin");
                cNsc file(buffer.mData);
                CopyBgScreen(file, mBg2, mBgChars, mEffectPalette, 2, false);
            }

            this->ClearText();
            s32 map = gGameData->mMapType;
            s16 id  = (s16) gMapNameMessages[(u8) map];
            if (id != -1) {
                MessageLines lines = sMessageLines;
                u16 y;
                if (lines.lines[map] == 2) {
                    y = 78;
                } else {
                    y = 90;
                }
                menu->SetMenuMessage(id);
                this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 14, y, 0, 0);
            }
            G2_BlendNone();
            G2_SetBlendAlpha(GX_PLANEMASK_BG2, GX_PLANEMASK_BG0, 31, 31);
            mAlpha = 31;
            GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
            break;
        }
    }
}

void cMainEffect::UpdateEffect() {
    switch (mEffectId) {
        case 1:
            G2_SetBlendAlpha(GX_PLANEMASK_BG2, GX_PLANEMASK_BG0, mAlpha, mAlpha);
            if (mAlpha < 6) {
                mAlpha    = 6;
                mEffectId = 3;
            } else {
                mAlpha--;
            }
            break;
        case 3:
            if (mAlpha >= 12) {
                mAlpha = 6;
                GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 |
                                   GX_PLANEMASK_OBJ);

                mEffectId = 2;
            } else {
                mAlpha++;
            }
            break;
        case 4:
            G2_SetBlendAlpha(GX_PLANEMASK_BG2, GX_PLANEMASK_BG0, mAlpha, mAlpha);
            if (mAlpha >= 16) {
                GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
                mAlpha = 16;
                this->Stop2DEffect();
            } else {
                mAlpha++;
            }
            break;
    }
}

void cMainEffect::Stop2DEffect() {
    MenuManager *menu = MenuManager::GetInstance();
    cBuffer buffer(0);
    G2_SetBG3Priority(1);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x08000);
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_OBJ);
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    if (mEffectId == 4) {
        if (mBgChars.IsAllocated()) {
            menu->GetMainBg()->FreeChars(&mBgChars);
        }
        if (mBg2.IsAllocated()) {
            menu->GetMainBg()->FreeScreen(&mBg2);
        }
        menu->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 0, 1);
        {
            buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1580_meswin_ncg.bin"));
            cNcg file(buffer.mData);
            menu->GetMainBg()->AllocateChars(&mBgChars, 4, file.GetSize());
            MI_CpuCopyFast(file.GetTiles(), mBgChars.GetAddress(), file.GetSize());
        }

        {
            buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1580_meswin_l_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2, false);
        }
    }
    mEffectId = -1;
    if (mTextChars.IsAllocated()) {
        menu->GetMainBg()->FreeChars(&mTextChars);
    }
    if (mEffectPalette.IsAllocated()) {
        menu->GetMainBgPalette()->FreePalette(&mEffectPalette);
    }
    if (mBg3.IsAllocated()) {
        menu->GetMainBg()->FreeScreen(&mBg3);
    }
    menu->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 2, 2);
    menu->GetMainBg()->AllocateTiles(&mTextChars, 8, 32 * 24);
    MI_CpuFill16(mBg3.GetAddress(), mBlank.GetTileOffset(1), mBg3.GetSize());
    InitTextMap(mBg3, mTextChars, mTextPalette, 3);
    G2_BlendNone();
    G2_SetBlendAlpha(0, GX_PLANEMASK_BG0, 6, 6);
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
}

void cMainEffect::HideShortcuts() {
    MenuManager *menu = MenuManager::GetInstance();
    menu->SetButtonState(2, 0, 0);
    menu->SetButtonState(3, 0, 0);
    menu->SetButtonState(4, 0, 0);
    menu->SetButtonState(5, 0, 0);
    menu->SetButtonState(6, 0, 0);
    menu->SetButtonState(8, 0, 0);
    menu->SetButtonState(36, 0, 0);
    menu->SetButtonState(7, 1, 0);
    menu->SetButtonState(9, 1, 0);

    gGameData->mFlags->Set(GameData::FLAG_SHORTCUTS_HIDDEN);
}

void cMainEffect::ShowShortcuts() {
    MenuManager *menu = MenuManager::GetInstance();
    menu->SetButtonState(2, 1, 0);
    menu->SetButtonState(3, 1, 0);
    menu->SetButtonState(4, 1, 0);
    menu->SetButtonState(5, 1, 0);
    menu->SetButtonState(6, 1, 0);
    menu->SetButtonState(8, 1, 0);
    menu->SetButtonState(36, 1, 0);
    menu->SetButtonState(7, 0, 0);
    menu->SetButtonState(9, 0, 0);

    gGameData->mFlags->Clear(GameData::FLAG_SHORTCUTS_HIDDEN);
}

void cMainEffect::HideFaces() {
    MenuManager *menu = MenuManager::GetInstance();
    menu->SetButtonState(10, 0, 0);
    menu->SetButtonState(11, 0, 0);
    menu->SetButtonState(12, 0, 0);
    menu->SetButtonState(13, 1, 0);

    gGameData->mFlags->Set(GameData::FLAG_FACES_HIDDEN);
}

void cMainEffect::ShowFaces() {
    MenuManager *menu = MenuManager::GetInstance();
    menu->SetButtonState(10, 1, 0);
    menu->SetButtonState(11, 1, 0);
    menu->SetButtonState(12, 1, 0);
    menu->SetButtonState(13, 0, 0);

    gGameData->mFlags->Clear(GameData::FLAG_FACES_HIDDEN);
}

void cMainEffect::PressShortcut(s32 slot) {
    if (mTacticsWindow) {
        this->CloseTacticsWindow();
    }
    MenuManager::GetInstance()->SetButtonState(slot + 2, 1, 1);
    MenuManager::GetInstance()->mPressedButton = slot + 2;
    FieldCursor::GetInstance()->mEnabled       = false;
}

bool cMainEffect::SelectShortcut(s32 slot) {
    MenuManager *menu = MenuManager::GetInstance();
    u8 previous       = menu->mShortcutSlot;
    if (previous != 4) {
        if (ShortcutManager::GetInstance()->GetType(previous) == 0) {
            this->CancelSkill(1);
        } else {
            this->CancelItem();
        }
        menu->mShortcutSlot = 4;
        gFieldController->SetMode(FieldController::MODE_FIELD);
        menu->SetButtonState(36, 0, 0);
        if (previous == slot) {
            return false;
        }
    }
    if (slot + 2 == menu->mPressedButton) {
        if (ShortcutManager::GetInstance()->IsUsable(slot)) {
            menu->mShortcutSlot = slot;
            this->UseShortcut(slot);
            gSoundManager->PlaySound(0);
            return true;
        }
        return false;
    }
    return false;
}

void cMainEffect::UseShortcut(s32 slot) {
    MenuManager *menu          = MenuManager::GetInstance();
    ShortcutManager *shortcuts = ShortcutManager::GetInstance();
    u8 local                   = Multiplayer::GetLocalPlayerId();
    cCharacterManager *chars   = gCharacterManager;
    cCharacter *character      = chars->GetCharacter(local);
    s32 type                   = shortcuts->GetType(slot);
    u8 id                      = shortcuts->GetId(slot);
    u8 level                   = shortcuts->GetCount(slot);
    if (type == 0) {
        menu->SetButtonState(slot + 2, 1, 0);
        menu->mPressedButton = 0xff;
        shortcuts->SetSlot(slot);
        u8 unit              = character->GetId();
        SkillManager *skills = SkillManager::GetInstance();
        menu->mActiveSkill   = skills->StartSkill(id, level, unit);
        gFieldController->SetMode(FieldController::MODE_SKILL);
        if (gGameData->IsOptionEnabled(16)) {
            menu->mShowSkill      = 1;
            menu->mSkillId        = id;
            cFieldMenuMap *map    = static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu());
            map->mBackgroundReady = false;
            mShortcutDrawn        = false;
        }
    } else if (type == 1) {
        menu->SetButtonState(slot + 2, 1, 0);
        menu->mPressedButton = 0xff;
        shortcuts->SetSlot(slot);
        menu->mActiveSkill = -1;
        gFieldController->SetMode(FieldController::MODE_ITEM);
        if (gGameData->IsOptionEnabled(16)) {
            menu->mShowItem = 1;
            mShortcutDrawn  = false;
        }
    }
    menu->SetButtonState(36, 1, 0);
}

void cMainEffect::CancelShortcut() {
    u8 slot = MenuManager::GetInstance()->mShortcutSlot;
    if (ShortcutManager::GetInstance()->GetType(slot) == 0) {
        this->CancelSkill(gFieldController->mMode == FieldController::MODE_SKILL ? 1 : 0);
    } else {
        this->CancelItem();
    }
}

void cMainEffect::CloseSelection() {
    if (mTacticsWindow) {
        this->CloseTacticsWindow();
    }
    this->CancelShortcut();
}

void cMainEffect::LoadIcons() {
    char path[256];
    for (s32 i = 0; i < 12; i++) {
        ShortcutManager::Slot *slot = ShortcutManager::GetInstance()->GetSlot(i / 4, i % 4);
        if (slot->mType == 3) {
            mIcons[i].mLoaded = false;
            continue;
        }
        if (slot->mType == 0) {
            sprintf(path, gGameData->Get2DPath("/skill_icon/sic%04x.ntrp"), gSkillIcons[slot->mId]);
        } else {
            sprintf(path, gGameData->Get2DPath("/item_icon/iic%04x.ntrp"), gConsumptionIcons[slot->mId]);
        }
        mPacks[i].Load(path);
        mIcons[i].mChars.LoadData(mPacks[i].GetCharacters(0));
        mIcons[i].mPalette.LoadData(mPacks[i].GetPalette(0));
        mIcons[i].mCells.LoadData(mPacks[i].GetCells(0));
        mIcons[i].mAnimations.LoadData(mPacks[i].GetAnimations(0));
        mPacks[i].Free();
        mIcons[i].mLoaded = true;
    }
}

void cMainEffect::ClearShortcut(u8 page, u8 slot) {
    mIcons[page * 4 + slot].mLoaded = false;
}

void cMainEffect::LoadFaces() {
    FS_ChangeDir(gGameData->Get2DPath("/up_menu/face/"));
    for (s32 i = 1; i < 3; i++) {
        char path[512]        = {};
        cCharacter *character = gCharacterManager->GetCharacter(i);
        if (!character) {
            mFaces[i].mLoaded = false;
            continue;
        }
        CharacterAppearance appearance = character->GetAppearance();
        u8 sex                         = appearance.mHead / 23;
        u8 color                       = appearance.mPalette % 8;
        u8 faceIndex                   = appearance.mHead % 23;
        u16 face                       = 0x1600 + sex * 128 + faceIndex;
        sprintf(path, "sis%4x_%d_%c.NCGR", face, faceIndex + 1, sex == 0 ? 'm' : 'f');
        MenuCharacters chars;
        chars.Load(path);
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mFaces[i].mChars, &chars);
        sprintf(path, "%s", gFacePalettes[color]);
        MenuPalette palette;
        palette.Load(path);
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mFaces[i].mPalette, &palette);
        sprintf(path, "sis%4x_%d_%c.NCER", face, faceIndex + 1, sex == 0 ? 'm' : 'f');
        mFaces[i].mCells.Load(path);
        sprintf(path, "sis%4x_%d_%c.NANR", face, faceIndex + 1, sex == 0 ? 'm' : 'f');
        mFaces[i].mAnimations.Load(path);
        mFaces[i].mLoaded = true;
    }
}

void cMainEffect::FreeFaces() {
    for (s32 i = 1; i < 3; i++) {
        if (mFaces[i].mLoaded) {
            MenuManager::GetInstance()->GetMainObj()->FreeChars(&mFaces[i].mChars);
            MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mFaces[i].mPalette);
            mFaces[i].mCells.Free();
            mFaces[i].mAnimations.Free();
            mFaces[i].mLoaded = false;
        }
    }
}

void cMainEffect::Refresh() {
    this->FreeFaces();
    this->LoadFaces();
    if (mTacticsWindow) {
        this->CloseTacticsWindow();
    }
    this->ResetButtons();
}

void cMainEffect::CancelSkill(s32 stop) {
    if (stop) {
        u8 local                 = Multiplayer::GetLocalPlayerId();
        cCharacterManager *chars = gCharacterManager;
        cCharacter *character    = chars->GetCharacter(local);
        if (character->mSkillId != 0xff) {
            character->mUnk_3AC = 0;
            character->mSkillId = 0xff;
        }
        if (MenuManager::GetInstance()->mActiveSkill != -1) {
            s32 skill = MenuManager::GetInstance()->mActiveSkill;
            SkillManager::GetInstance()->mSkills[skill].Stop();
            MenuManager::GetInstance()->mActiveSkill = -1;
        }
    }
    if (MenuManager::GetInstance()->mShowSkill) {
        static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())->mBackgroundReady = false;
        MenuManager::GetInstance()->GetSubMenu()->ClearAllText();
    }
    gFieldController->SetMode(FieldController::MODE_FIELD);
    mDrawStrokes = 0;
    this->ClearAllText();
    MenuManager::GetInstance()->mShowSkill = 0;
}

void cMainEffect::CancelItem() {
    gFieldController->SetMode(FieldController::MODE_FIELD);
    MenuManager::GetInstance()->mShowItem = 0;
}

void cMainEffect::ShowStrokes() {
    mDrawStrokes = 1;
}

void cMainEffect::HideStrokes() {
    mDrawStrokes = 0;
    this->ClearAllText();
}

void cMainEffect::UpdateWarp() {
    MenuManager *menu      = MenuManager::GetInstance();
    FieldController *field = gFieldController;
    switch (menu->mWarpState) {
        case 1:
        case 4: {
            mWarpTimer = 90;
            if (menu->mWarpState == 1) {
                menu->mWarpState = 2;
            } else {
                menu->mWarpState = 5;
            }
            gCharacterManager->SetHidden(true);
            u8 local                 = Multiplayer::GetLocalPlayerId();
            cCharacterManager *chars = gCharacterManager;
            cCharacter *character    = chars->GetCharacter(local);
            character->mBits.mHidden = false;
            EffectParams params;
            cVecFx32 offset(0, 0, 0);
            params.Init();
            params.mId             = 160;
            params.mDepthOffset    = FX32_ONE / 2;
            params.mFlags          = 0x1000;
            u8 unit                = character->GetId();
            EffectManager *effects = EffectManager::GetInstance();
            effects->AttachEffect(&params, unit, offset, false);
            character->vfunc_58(0);
            character->mBits.mInputLocked = 0;
            character->Stand();
            FieldCursor::GetInstance()->ClearTouch();
            for (s32 i = 0; i < 3; i++) {
                cCharacter *member = gCharacterManager->GetCharacter(i);
                if (member) {
                    member->mBits.mBattleStance = 0;
                }
            }
            field->mPaused = 1;
            gSoundManager->PlaySound(99);
            break;
        }
        case 2:
        case 5:
            if (--mWarpTimer <= 0) {
                mWarpTimer = 0;
                if (menu->mWarpState == 2) {
                    menu->mWarpState = 3;
                } else {
                    menu->mWarpState = 6;
                }
            }
            break;
        case 3:
            menu->mWarpState = 0;
            field->ChangeMap(GameData::MAP_WORLD, 0, 0, 1);
            field->mPaused = 0;
            break;
        case 6: {
            menu->mWarpState = 0;
            LuaScript lua;
            lua.Open();
            lua_settop(lua.mState, 0);
            lua.RunFile("/script/dat/fly.lbn");
            s32 map  = gGameData->mMapType;
            s32 type = lua.GetIntField("%s%d%s", "FLY_INFO", map + 1, "MapType");
            s32 no   = lua.GetIntField("%s%d%s", "FLY_INFO", map + 1, "MapNo");
            s32 pos  = lua.GetIntField("%s%d%s", "FLY_INFO", map + 1, "PosNo");
            lua.Close();
            field->ChangeMap(type, no, pos, 1);
            field->mPaused = 0;
            if (gMapCategories[(u8) type] == GameData::CATEGORY_FIELD) {
                gGameData->mFlags->Set(GameData::FLAG_FLY_WING_USED);
            }
            break;
        }
    }
}

void cMainEffect::ClearEmotions() {
    for (s32 i = 0; i < 2; i++) {
        if (mEmotions[i].mChars.IsAllocated()) {
            MenuManager::GetInstance()->GetMainObj()->FreeChars(&mEmotions[i].mChars);
            mEmotions[i].mCells.Free();
            mEmotions[i].mAnimations.Free();
        }
        mEmotions[i].mCount = 0;
        mEmotions[i].mId    = -1;
    }
}

s32 cMainEffect::LoadEmotion(s32 id, s32 slot) {
    s32 state = 0;
    s16 index;
    for (index = 0; index < 2; index++) {
        if (mEmotions[index].mId == id) {
            state = 1;
            break;
        }
    }
    if (state < 1) {
        for (index = 0; index < 2; index++) {
            if (mEmotions[index].mCount <= 0) {
                state = 2;
                break;
            }
        }
    }
    if (state == 0) {
        return 0xff;
    }
    FS_ChangeDir(gGameData->Get2DPath("/emotion/"));
    if (state == 2) {
        char path[256];
        MenuCharacters chars;
        sprintf(path, "%s.NCGR", sEmotionNames[id]);
        chars.Load(path);
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mEmotions[index].mChars, &chars);
        MenuPalette palette;
        sprintf(path, "%s.NCLR", sEmotionNames[id]);
        palette.Load(path);
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mIconVram[index].mPalette, &palette);
        sprintf(path, "%s.NCER", sEmotionNames[id]);
        mEmotions[index].mCells.Load(path);
        sprintf(path, "%s.NANR", sEmotionNames[id]);
        mEmotions[index].mAnimations.Load(path);
    }
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    cG2DCellAnim *anim    = &character->mCellAnim;
    anim->Init(mEmotions[index].mCells.mData, mEmotions[index].mAnimations.mData, NULL);
    anim->SetSequence(0, true);
    ++mEmotions[index].mCount;
    mEmotions[index].mId = id;
    return index;
}

void cMainEffect::ReleaseEmotion(u8 id) {
    if (--mEmotions[id].mCount <= 0) {
        this->FreeEmotion(id);
    }
}

void cMainEffect::FreeEmotion(s16 index) {
    if (mEmotions[index].mChars.IsAllocated()) {
        MenuManager::GetInstance()->GetMainObj()->FreeChars(&mEmotions[index].mChars);
        mEmotions[index].mCells.Free();
        mEmotions[index].mAnimations.Free();
        mEmotions[index].mCount = 0;
        mEmotions[index].mId    = -1;
    }
}

void cMainEffect::DrawEmotions() {
    s32 priority = mEffectId == 0 ? 2 : 3;
    for (s32 i = 0; i < 32; i++) {
        cCharacter *character = gCharacterManager->GetCharacter(i);
        if (character && character->mUnk_325 && character->mEffectId != 0xff) {
            VecFx32 pos = character->GetPosition();
            if (character->mMotion == cCharacter::MOTION_DEAD) {
                if (character->mDirection == 0 || character->mDirection == 3) {
                    pos.x -= FX32_CONST(0.2);
                } else {
                    pos.x += FX32_CONST(0.2);
                }
            }
            pos.y += character->mEffectOffsetY + character->mOffset.y + character->mUnk_1D4.y;
            pos.x += character->mEffectOffsetX;
            int x, y;
            if (NNS_G3dWorldPosToScrPos(&pos, &x, &y) != -1) {
                u8 id                   = character->mEffectId;
                cG2DCellAnim *animation = &character->mCellAnim;
                u8 palette              = mIconVram[id].mPalette.mFirstPalette;
                u16 tile                = mEmotions[id].mChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawAnimation(animation, x, y, tile, palette, priority);
                animation->Tick(FX32_ONE);
            }
        }
    }
}

u16 cMainEffect::GetTacticsIndex(s32 job, s32 tactics) {
    for (s32 i = 0; i < 4; i++) {
        if (tactics == sTactics[job - 1][i]) {
            return i;
        }
    }
    return 0;
}

s32 cMainEffect::GetTactics(s32 job, u16 index) {
    return sTactics[job - 1][index];
}

void cMainEffect::ShowTargetMessage() {
    mShowTargetMessage = true;
    mInfoTimer         = 0;
}
