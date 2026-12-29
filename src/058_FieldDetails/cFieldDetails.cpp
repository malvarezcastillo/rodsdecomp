#include "058_FieldDetails/cFieldDetails.hpp"
#include "052_MainPassword/cMainPassword.hpp"
#include "Character/JobData.hpp"
#include "Character/cAbilityList.hpp"
#include "Character/cCharacter.hpp"
#include "Guild/cGuildManager.hpp"
#include "Item/Inventory.hpp"
#include "Item/cItemDatabase.hpp"
#include "Menu/MenuFace.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Network/Network.hpp"
#include "Skill/SkillManager.hpp"
#include "Skill/cSkillDatabase.hpp"

#include <stdio.h>
#include <string.h>

#pragma thumb on

extern u16 data_020c4ce8[];
extern u16 gEquipmentIcons[];
extern u16 gSundriesIcons[];
extern u16 gCardArtIds[];

extern u16 gEventItemIcons[];
extern u16 data_020c515c[];

// The three sets of gesture labels are UTF-8. Their order in memory depends on the sizes of all static data.
static s16 sSkillStride  = 20;
static char sInputEn09[] = "Charge Location";
// Fullwidth signs in the original UTF-8 messages.
static char sNone[]      = "\xef\xbc\x8d";
static char sPlus2[]     = "\xef\xbc\x8b"
                           "2";
static char sPlus3[]     = "\xef\xbc\x8b"
                           "3";
static char sPlus1[]     = "\xef\xbc\x8b"
                           "1";
static char sInputJp05[] = "\xe5\x91\xb3\xe6\x96\xb9\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";

static char sInputJp01[]  = "\xe8\x87\xaa\xe5\x8b\x95\xe7\x99\xba\xe5\x8b\x95";
static char sInputEn01[]  = "Passive Skill";
static char sInputEn17[]  = "Circle on Ground";
static char sInputJp00[]  = "";
static char sActiveIcon[] = "sis1521_skli";
static char sInputJp15[]  = "\xe4\xbd\x8d\xe7\xbd\xae\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputJp12[] = "\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8\xe3\x81\x97\xe3\x81\xa6\xe9\x81\xb8\xe3\x81\xb6 ";
static char sInputKr12[] = "\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8\xe3\x81\x97\xe3\x81\xa6\xe9\x81\xb8\xe3\x81\xb6 ";
static char sInputKr15[] = "\xe4\xbd\x8d\xe7\xbd\xae\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputKr06[] = "\xe8\x87\xaa\xe5\x88\x86\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputKr07[] = "\xe8\x87\xaa\xe5\x88\x86\xe3\x82\x92\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8 ";
static char sInputJp03[] = "\xe9\x81\xb8\xe3\x82\x93\xe3\x81\xa7\xe9\x80\xa3\xe7\xb6\x9a\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputJp10[] = "\xe6\x96\xb9\xe5\x90\x91\xe3\x82\x92\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8 ";
static char sInputKr09[] = "\xe4\xbd\x8d\xe7\xbd\xae\xe3\x82\x92\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8 ";
static char sInputJp07[] = "\xe8\x87\xaa\xe5\x88\x86\xe3\x82\x92\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8 ";
static char sInputKr03[] = "\xe9\x81\xb8\xe3\x82\x93\xe3\x81\xa7\xe9\x80\xa3\xe7\xb6\x9a\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputJp14[] = "\xe7\xbd\xa0\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sStatusIcon[] = "sis1860_statusic";
static char sInputJp02[]  = "\xe6\x95\xb5\xe3\x81\xab\xe7\xb7\x9a\xe3\x82\x92\xe6\x8f\x8f\xe3\x81\x8f ";
static char sInputKr10[]  = "\xe6\x96\xb9\xe5\x90\x91\xe3\x82\x92\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8 ";
static char sInputKr11[]  = "\xe7\xaf\x84\xe5\x9b\xb2\xe3\x82\x92\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8 ";
static char sInputJp18[]  = "\xe3\x81\xa9\xe3\x81\x93\xe3\x81\x8b\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81";
static char sInputJp19[]  = "\xe6\x9c\x80\xe5\xa4\xa7\xe3\x81\xbe\xe3\x81\xa7\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8";
static char sInputEn00[]  = "";
static char sInputEn12[]  = "Charge/Select";
static char sInputEn13[]  = "Touch Enemy";
static char sInputEn19[]  = "Max Charge";
static char sInputEn04[]  = "Tap Area";
static char sInputEn05[]  = "Touch Ally";
static char sInputEn14[]  = "Touch Trap";
static char sInputEn11[]  = "Charge Area";
static char sInputEn15[]  = "Touch Location";
static s8 sRefineAttack[4][4] = {{0, 10, 25, 50}, {0, 15, 30, 62}, {0, 20, 38, 80}, {0, 25, 43, 99}};
static char sInputJp13[]      = "\xe6\x95\xb5\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputEn02[]      = "Slash Enemy";
static char sPassiveIcon[]    = "sis1521_skli2";
static char sInputEn07[]      = "Charge Self";
static char sInputEn06[]      = "Touch Self";
static char sInputEn18[]      = "Touch Anywhere";
static char sInputEn08[]      = "Charge/Release";
static char sInputKr14[]      = "\xe7\xbd\xa0\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputEn16[]      = "Line on Ground";
static char sInputEn03[]      = "Tap Target";
static char sInputKr00[] =
    "\xec\xa0\x81\xec\x97\x90\xea\xb2\x8c \xec\x84\xa0\xec\x9d\x84 \xea\xb7\xb8\xeb\xa6\xb0\xeb\x8b\xa4";
static char sInputKr01[] = "\xe8\x87\xaa\xe5\x8b\x95\xe7\x99\xba\xe5\x8b\x95";
static char sInputKr02[] = "\xe6\x95\xb5\xe3\x81\xab\xe7\xb7\x9a\xe3\x82\x92\xe6\x8f\x8f\xe3\x81\x8f ";
static char sInputKr04[] = "\xe4\xbd\x8d\xe7\xbd\xae\xe3\x82\x92\xe8\xa4\x87\xe6\x95\xb0\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputJp04[] = "\xe4\xbd\x8d\xe7\xbd\xae\xe3\x82\x92\xe8\xa4\x87\xe6\x95\xb0\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputJp06[] = "\xe8\x87\xaa\xe5\x88\x86\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputKr05[] = "\xe5\x91\xb3\xe6\x96\xb9\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputJp16[] = "\xe5\x9c\xb0\xe9\x9d\xa2\xe3\x81\xab\xe7\xb7\x9a\xe3\x82\x92\xe6\x8f\x8f\xe3\x81\x8f ";
static char sInputKr08[] = "\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8\xe3\x81\x97\xe3\x81\xa6\xe5\xbc\xbe\xe3\x81\x8f ";
static char sInputJp17[] = "\xe5\x9c\xb0\xe9\x9d\xa2\xe3\x81\xab\xe5\x86\x86\xe3\x82\x92\xe6\x8f\x8f\xe3\x81\x8f ";
static char sInputKr16[] = "\xe5\x9c\xb0\xe9\x9d\xa2\xe3\x81\xab\xe7\xb7\x9a\xe3\x82\x92\xe6\x8f\x8f\xe3\x81\x8f ";
static char sInputKr17[] = "\xe5\x9c\xb0\xe9\x9d\xa2\xe3\x81\xab\xe5\x86\x86\xe3\x82\x92\xe6\x8f\x8f\xe3\x81\x8f ";
static char sInputJp08[] = "\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8\xe3\x81\x97\xe3\x81\xa6\xe5\xbc\xbe\xe3\x81\x8f ";
static char sInputKr13[] = "\xe6\x95\xb5\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputEn10[] = "Charge Direction";
static const char *sRefinements[] = {sNone, sPlus1, sPlus2, sPlus3, NULL};
static char sInputJp11[]          = "\xe7\xaf\x84\xe5\x9b\xb2\xe3\x82\x92\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8 ";
static char sInputJp09[]          = "\xe4\xbd\x8d\xe7\xbd\xae\xe3\x82\x92\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8 ";
static char sInputKr18[]          = "\xe3\x81\xa9\xe3\x81\x93\xe3\x81\x8b\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81";
static char sInputKr19[] = "\xe6\x9c\x80\xe5\xa4\xa7\xe3\x81\xbe\xe3\x81\xa7\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8";

static const char *sSkillInputs[] = {
    sInputJp00, sInputJp01, sInputJp02, sInputJp03, sInputJp04, sInputJp05, sInputJp06, sInputJp07, sInputJp08,
    sInputJp09, sInputJp10, sInputJp11, sInputJp12, sInputJp13, sInputJp14, sInputJp15, sInputJp16, sInputJp17,
    sInputJp18, sInputJp19, sInputEn00, sInputEn01, sInputEn02, sInputEn03, sInputEn04, sInputEn05, sInputEn06,
    sInputEn07, sInputEn08, sInputEn09, sInputEn10, sInputEn11, sInputEn12, sInputEn13, sInputEn14, sInputEn15,
    sInputEn16, sInputEn17, sInputEn18, sInputEn19, sInputKr00, sInputKr01, sInputKr02, sInputKr03, sInputKr04,
    sInputKr05, sInputKr06, sInputKr07, sInputKr08, sInputKr09, sInputKr10, sInputKr11, sInputKr12, sInputKr13,
    sInputKr14, sInputKr15, sInputKr16, sInputKr17, sInputKr18, sInputKr19, NULL};

cFieldDetails::cFieldDetails() :
    mExtPalette(false),
    mConsumption(64 * data_020ddb30->GetTextCapacityMultiplier()),
    mConsumptionBuffer(0),
    mEquipment(64 * data_020ddb30->GetTextCapacityMultiplier()),
    mEquipmentBuffer(0),
    mSundries(64 * data_020ddb30->GetTextCapacityMultiplier()),
    mSundriesBuffer(0),
    mEvent(64 * data_020ddb30->GetTextCapacityMultiplier()),
    mEventBuffer(0),
    mCard(64 * data_020ddb30->GetTextCapacityMultiplier()),
    mCardBuffer(0),
    mSkill(116 * data_020ddb30->GetTextCapacityMultiplier()),
    mSkillBuffer(0),
    mFade(1, 0) {
    mSelf         = this;
    mShowBg3      = false;
    mUnk_51       = false;
    mUpdatePlanes = false;
    mUnk_54       = 0;
    mSkillLevel   = 0xFF;
    mCardId       = 66;
    mIconSet      = 0;
    mMenuId       = 6;
    mNextMenuId   = 6;
    mState        = 0;
    for (s32 i = 0; i < 10; i++) {
        mPalettes[i].mFrame     = 0;
        mPalettes[i].mLastFrame = 0;
        mPalettes[i].mTimer     = 0;
        mPalettes[i].mColors    = NULL;
        mPalettes[i].mPalette.Free();
    }
    mCarried = true;
    s32 mode = MenuManager::GetInstance()->GetMode();
    if (mode == 4 || mode == 6) {
        mCarried = false;
    }
}

cFieldDetails::~cFieldDetails() {
    this->Release();
}

void cFieldDetails::InitGraphics() {
    mExtPalette.Init(5);
    GXS_SetGraphicsMode(GX_BGMODE_0);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
    GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2S_SetBG0Priority(0);
    G2S_BG0Mosaic(FALSE);
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x10000,
                      GX_BG_EXTPLTT_01);
    G2S_SetBG1Priority(3);
    G2S_BG1Mosaic(FALSE);
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x00000,
                      GX_BG_EXTPLTT_23);
    G2S_SetBG2Priority(2);
    G2S_BG2Mosaic(FALSE);
    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x512, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x00000);
    G2S_SetBG3Priority(1);
    G2S_BG3Mosaic(FALSE);
    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_256, GX_BG_SCRBASE_0x2000, GX_BG_CHARBASE_0x04000);
    G2S_BlendNone();
}

void cFieldDetails::AllocateScreens() {
    MenuManager *menu = MenuManager::GetInstance();
    menu->GetSubBg()->AllocateScreen(&mBg0, 0, 0, 24, 0, 0, 4, 0);
    menu->GetSubBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 1);
    menu->GetSubBg()->AllocateScreen(&mBg2, 2, 0, 24, 2, 0, 0, 2);
    menu->GetSubBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 1, 1, 4);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cFieldDetails::LoadGraphics() {
    MenuManager *menu = MenuManager::GetInstance();
    MI_CpuClear8((void *) HW_DB_BG_PLTT, HW_DB_BG_PLTT_SIZE);
    menu->GetSubOam()->Clear();
    MI_CpuCopyFast(menu->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
    MI_CpuClear8(G2S_GetBG0CharPtr(), 0x6000);
    MI_CpuClear8(G2S_GetBG1CharPtr(), 0x6000);
    MI_CpuClear8(G2S_GetBG2CharPtr(), 0x6000);
    MI_CpuClear8(G2S_GetBG3CharPtr(), 0xC000);
    MI_CpuClear8(G2S_GetBG0ScrPtr(), 0x2800);
    menu->GetSubBg()->AllocateTiles(&mTextChars, 1, 32 * 24);
    FS_ChangeDir(data_020ddb30->Get2DPath("/up_menu/bg"));
    cBuffer buffer(0);
    {
        buffer.Load("sis1500_menu_bg_ncl.bin");
        cNcl palette(buffer.mData);
        CopySubBgPalette(menu, mBgPalette, palette);
    }
    {
        buffer.Load("sis1500_menu_bg_ncg.bin");
        cNcg chars(buffer.mData);
        CopySubBgChars(menu, mBgChars, chars, 6);
    }
    {
        buffer.Load("sis1500_menu_bg2_nsc.bin");
        cNsc map(buffer.mData);
        CopyBgScreen(map, mBg1, mBgChars, mBgPalette, 1, false);
    }

    FS_ChangeDir(data_020ddb30->Get2DPath("/up_menu/cell"));
    {
        MenuCharacters chars;
        chars.Load("sis1501_gauge.NCGR");
        LoadObjChars(menu->GetSubObj(), &mGaugeChars, &chars);
    }
    {
        MenuPalette palette;
        palette.Load("sis1501_gauge.NCLR");
        LoadObjPalette(menu->GetSubObjPalette(), &mGaugePalette, &palette);
    }
    mGaugeCells.Load("sis1501_gauge.NCER");
    mGaugeAnimations.Load("sis1501_gauge.NANR");
    mGauge1.Init(mGaugeCells.mData, mGaugeAnimations.mData, NULL);
    mGauge1.SetSequence(14, true);
    mGauge2.Init(mGaugeCells.mData, mGaugeAnimations.mData, NULL);
    mGauge2.SetSequence(15, true);

    s32 icons = 0;
    switch (menu->mDetailCategory) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            icons = 2;
            break;
    }
    this->LoadIcons(icons);
    this->LoadFaces();
    {
        MenuPalette palette;
        palette.Load(data_020ddb30->Get2DPath("/up_menu/face/sis1708_gray_m.NCLR"));
        LoadObjPalette(menu->GetSubObjPalette(), &mGrayPalette, &palette);
    }
    FS_ChangeDir(data_020ddb30->Get2DPath("/up_menu/cell"));
    s8 offsets[10] = {1, 1, 2, 2, 3, 3, 1, 2, 3, 0};
    for (s32 i = 0; i < 10; i++) {
        mPalettes[i].mFrame     = 0;
        mPalettes[i].mLastFrame = 0;
        mPalettes[i].mTimer     = 0;
        mPalettes[i].mColors    = (u16 *) HW_DB_OBJ_PLTT + 6 * 16;
        mPalettes[i].mColors += offsets[i] * 16;
    }
    mPalettes[0].mPalette.Load("sis1860_poi.NCLR");
    mPalettes[1].mPalette.Load("sis1860_sil.NCLR");
    mPalettes[2].mPalette.Load("sis1860_dar.NCLR");
    mPalettes[3].mPalette.Load("sis1860_cur.NCLR");
    mPalettes[4].mPalette.Load("sis1860_con.NCLR");
    mPalettes[5].mPalette.Load("sis1860_imm.NCLR");
    mPalettes[6].mPalette.Load("sis1860_sto.NCLR");
    mPalettes[7].mPalette.Load("sis1860_fre.NCLR");
    mPalettes[8].mPalette.Load("sis1860_stu.NCLR");
    mPalettes[9].mPalette.Load("sis1860_sle.NCLR");
    mExtPalette.AllocatePalettes(&mCardPalette, 16);
    menu->GetSubBg()->AllocateTiles(&mCardChars, 8, 192);
    this->LoadBackground(menu->mDetailCategory);
    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    if (!mBlankTile.IsAllocated()) {
        menu->GetSubBg()->AllocateTiles(&mBlankTile, 1, 1);
    }
    MI_CpuClearFast(mBlankTile.GetAddress(), mBlankTile.GetSize());
    MI_CpuFill16(mBg0.GetAddress(), mBlankTile.GetTileOffset(0), mBg0.GetSize());
    s32 i;
    u16 *map   = (u16 *) mBg0.GetAddress();
    u16 tile   = mTextChars.GetTileOffset(0);
    u8 palette = mTextPalette.mFirstPalette;
    for (s32 i = 0; i < 32 * 24; i++) {
        map[i] = (u16) (tile | (palette << 12)) + i;
    }

    if (!mConsumptionBuffer.mData) {
        mConsumptionBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_consumption.msg", 0));
        mConsumption.SetData(mConsumptionBuffer.mData);
        mConsumption.SetMessage(0);
        this->ResetText();
        mConsumption.mLineSpacing = 4;
    }
    if (!mEquipmentBuffer.mData) {
        mEquipmentBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_equipment.msg", 0));
        mEquipment.SetData(mEquipmentBuffer.mData);
        mEquipment.SetMessage(0);
        mEquipment.mLineSpacing = 4;
    }
    if (!mSundriesBuffer.mData) {
        mSundriesBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_sundries.msg", 0));
        mSundries.SetData(mSundriesBuffer.mData);
        mSundries.SetMessage(0);
        this->ResetText();
        mSundries.mLineSpacing = 4;
    }
    if (!mEventBuffer.mData) {
        mEventBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_eventitem.msg", 0));
        mEvent.SetData(mEventBuffer.mData);
        mEvent.SetMessage(0);
        this->ResetText();
        mEvent.mLineSpacing = 4;
    }
    if (!mCardBuffer.mData) {
        mCardBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_card.msg", 0));
        mCard.SetData(mCardBuffer.mData);
        mCard.SetMessage(0);
        mCard.mLineSpacing = 4;
    }
    if (!mSkillBuffer.mData) {
        mSkillBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_skill.msg", 0));
        mSkill.SetData(mSkillBuffer.mData);
        mSkill.SetMessage(0);
        mSkill.mLineSpacing = 4;
    }
}

void cFieldDetails::Init() {
    if (mState == 0) {
        GX_SetBankForSubBGExtPltt(GX_VRAM_SUB_BGEXTPLTT_0123_H);
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        mState       = 6;
        s32 category = MenuManager::GetInstance()->mDetailCategory;
        if (category != 8 && category != 5) {
            this->Refresh();
        }
        if (category >= 0 && category <= 4) {
            mFade.Start(8, 16, 15, 10);
            mFade.Start(1, 16, 5, 25);
            mFade.MoveY(2, -90, 6, 15, 0);
        }
        mShowBg3 = true;
        if (category >= 6) {
            mShowBg3 = false;
        }
    }
}

s32 cFieldDetails::Update(fx32 step) {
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
            mFade.Update();
            mGauge1.Tick(FX32_ONE);
            mGauge2.Tick(FX32_ONE);
            if (MenuManager::GetInstance()->mDetailCategory == 0) {
                for (s32 i = 0; i < 10; i++) {
                    if (++mPalettes[i].mTimer >= 10) {
                        mPalettes[i].mTimer = 0;
                        if (++mPalettes[i].mFrame >= 6) {
                            mPalettes[i].mFrame = 0;
                        }
                    }
                    this->UpdatePalette(i, mPalettes[i].mFrame);
                }
            }
            break;
    }
    return 4;
}

s32 cFieldDetails::Draw() {
    switch (mState) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 7:
            break;
        case 8:
            return 1;
        case 4:
        case 5:
        case 6:
            if (mRedraw) {
                this->ClearText();
                this->DrawText();
                mRedraw = false;
            }
            if (!mFade.IsActive()) {
                this->DrawIcons();
            }
            break;
    }
    return 0;
}

void cFieldDetails::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadSubPalette(block, path);
}

void cFieldDetails::DrawIcons() {
    MenuManager *menu = MenuManager::GetInstance();
    if (menu->mShowLinkLevel) {
        u8 sequence = 17;
        if (data_020ddb30->mMultiplayerMode == Multiplayer::MODE_WIFI) {
            sequence = 21;
        }
        s32 level = 0;
        if (Multiplayer::GetInstance()) {
            level = Multiplayer::GetInstance()->GetLinkLevel();
        }
        sequence += level;
        menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 240, 0, mGaugeChars.mTileOffset,
                                    mGaugePalette.mFirstPalette, 0, sequence, 0);
    }
    switch (menu->mDetailCategory) {
        case 0:
            this->DrawStatus();
        // Fall through.
        case 1:
        case 2:
        case 3:
        case 4: {
            if (MenuManager::GetInstance()->GetMainMenu()->mMenuId != 38) {
                this->DrawFaces();
            }
            s32 mode = MenuManager::GetInstance()->GetMode();
            if (((mode == 2 || mode == 4) && menu->mDetailItemId == 255) || (!menu->mEquipped && menu->mItemId == 255)) {
                return;
            }
            if (menu->mDetailCategory == 1 || (menu->mDetailCategory == 4 && menu->mDetailItemType >= ITEM_KNIFE &&
                                               menu->mDetailItemType <= ITEM_ACCESSORY)) {
                menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 212, 4, mGaugeChars.mTileOffset,
                                            mGaugePalette.mFirstPalette, 0, 73, 0);
            }
            menu->GetSubOam()->DrawCell(&mItemCells, &mItemAnimations, 4, 28, mItemChars.mTileOffset,
                                        mItemPalette.mFirstPalette, 0, 0, 0);
            break;
        }
        case 6:
            menu->GetSubOam()->DrawCell(&mItemCells, &mItemAnimations, 4, 28, mItemChars.mTileOffset,
                                        mItemPalette.mFirstPalette, 0, 0, 0);
            break;
        case 7: {
            if (menu->mSkillId == 255) {
                break;
            }
            menu->GetSubOam()->DrawCell(&mItemCells, &mItemAnimations, 4, 28, mItemChars.mTileOffset,
                                        mItemPalette.mFirstPalette, 0, 0, 0);
            s32 icon  = 0;
            s32 skill = menu->mSkillId;
            if (cSkillDatabase::GetInstance()->GetSkill(skill)->GetCategory() != cSkillData::CATEGORY_PASSIVE) {
                icon = this->GetSkillIcon(menu->mSkillId);
                if (icon == 255) {
                    return;
                }
            }
            menu->GetSubOam()->DrawCell(&mIconCells, &mIconAnimations, 198, 116, mIconChars.mTileOffset,
                                        mIconPalette.mFirstPalette, 0, icon, 0);
        } break;
        case 8:
            menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 120, 40, mGaugeChars.mTileOffset,
                                        mGaugePalette.mFirstPalette, 0, 10, 0);
            menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 104, 40, mGaugeChars.mTileOffset,
                                        mGaugePalette.mFirstPalette, 0, 11, 0);
            menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 144, 40, mGaugeChars.mTileOffset,
                                        mGaugePalette.mFirstPalette, 0, 11, 0);
            menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 160, 40, mGaugeChars.mTileOffset,
                                        mGaugePalette.mFirstPalette, 0, 12, 0);
            menu->GetSubOam()->DrawAnimation(&mGauge1, 111, 88, mGaugeChars.mTileOffset, mGaugePalette.mFirstPalette, 0);
            menu->GetSubOam()->DrawAnimation(&mGauge2, 88, 88, mGaugeChars.mTileOffset, mGaugePalette.mFirstPalette, 0);
            break;
        case 5:
            if (mCardId < 66) {
                s32 id   = mCardId;
                s32 slot = cItemDatabase::GetInstance()->GetItem(ITEM_CARD, id)->GetCardSlotType();
                menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 212, 16, mGaugeChars.mTileOffset,
                                            mGaugePalette.mFirstPalette, 0, 62 + slot, 0);
            }
            break;
    }
}

void cFieldDetails::DrawStatus() {
    for (s32 i = 0; i < 3; i++) {
        u8 count              = 0;
        cCharacter *character = data_020ddb08->GetCharacter(i);
        if (!character) {
            continue;
        }
        cCondition *conditions = &character->mStats.mConditions;
        for (s32 j = 0; j < 10; j++) {
            if (conditions->mActive[j + 1]) {
                u8 palette = mIconPalette.mFirstPalette;
                u16 tile   = mIconChars.mTileOffset;
                MenuManager::GetInstance()->GetSubOam()->DrawCell(&mIconCells, &mIconAnimations,
                                                                  84 + 15 * (count % 2) + i * 64, 153 + 15 * (count / 2), tile,
                                                                  palette, 1, j, 0);
                count++;
            }
        }
    }
}

void cFieldDetails::UpdatePalette(u8 index, u8 frame) {

    if (frame != mPalettes[index].mLastFrame) {
        mPalettes[index].mLastFrame = frame;
        s8 offsets[10]              = {1, 6, 1, 6, 1, 6, 11, 11, 11, 11};
        MI_CpuCopy8((u16 *) mPalettes[index].mPalette.mData->pRawData + frame * 16 + 1,
                    mPalettes[index].mColors + offsets[index], 10);
    }
}

void cFieldDetails::DrawText() {
    switch (MenuManager::GetInstance()->mDetailCategory) {
        case 8:
            this->DrawStatusText();
            break;
        case 0:
            this->DrawConsumption();
            break;
        case 1:
            this->DrawEquipment();
            break;
        case 2:
            this->DrawSundries();
            break;
        case 3:
            this->DrawEventItem();
            break;
        case 4:
            this->DrawShopItem();
            break;
        case 5:
            this->DrawCard();
            break;
        case 6:
            this->DrawShortcutSkill();
            break;
        case 7:
            this->DrawSkill();
            break;
    }
}

void cFieldDetails::DrawStatusText() {
    s32 offset;
    MenuManager *menu = MenuManager::GetInstance();
    char text[16];
    menu->SetMenuMessage(15);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 34, 74, 0, 0);
    offset = 0;
    if (data_020ddb30->mLanguage == 1) {
        offset = -4;
    }
    menu->SetMenuMessage(159);
    this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 76 + offset, 43, 0, 0);
    sprintf(text, "%2d", 90);
    this->DrawString(mText, 32, 0, text, 126, 43, 0, 0);
    sprintf(text, "%2d", 11);
    this->DrawString(mText, 32, 0, text, 174, 43, 0, 0);
}

void cFieldDetails::DrawConsumption() {
    MenuManager *menu    = MenuManager::GetInstance();
    Inventory *inventory = Inventory::GetInstance();
    bool show            = true;
    s32 id;
    s32 mode = MenuManager::GetInstance()->GetMode();
    if (mode == 2 || mode == 4) {
        id = menu->mDetailItemId;
        if (id == 255) {
            show = false;
        }
    } else if (menu->mItemId != 255) {
        id = inventory->GetItemId(ITEM_CONSUMPTION, menu->mItemId, mCarried);
    } else {
        show = false;
    }
    if (!show) {
        return;
    }
    mConsumption.Format(cItemDatabase::GetInstance()->GetItem(ITEM_CONSUMPTION, id)->GetName());
    this->DrawMessage(mText, 32, 1, &mConsumption, false, 20, 9, 0, 0);
    menu->SetMenuMessage(285);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 44, 30, 0, 0);
    switch (inventory->GetConsumptionType(id)) {
        case 0:
            menu->SetMenuMessage(325);
            break;
        case 1:
            menu->SetMenuMessage(326);
            break;
        case 2:
        case 3:
        case 7:
        case 8:
            menu->SetMenuMessage(327);
            break;
        case 6:
            menu->SetMenuMessage(329);
            break;
        case 4:
        case 5:
            menu->SetMenuMessage(328);
            break;
        case 10:
        case 11:
        case 12:
        case 13:
            menu->SetMenuMessage(331);
            break;
        case 9:
            menu->SetMenuMessage(330);
            break;
    }
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 108, 30, 0, 0);
    mConsumption.SetMessage(inventory->GetNameId(ITEM_CONSUMPTION, id));
    this->DrawMessage(mText, 32, 1, &mConsumption, false, 32, 90, 224, 160, 0, 0);
}

static inline void DrawRefinement(cFieldDetails *details, s32 refine) {
    if (refine) {
        details->mEquipment.Format(sRefinements[refine]);
        details->DrawMessage(details->mText, 32, 1, &details->mEquipment, false, 229, 7, 0, 0);
    } else {
        details->mEquipment.Format(sRefinements[0]);
        details->DrawMessage(details->mText, 32, 1, &details->mEquipment, false, 232, 7, 0, 0);
    }
}

static inline void DrawEquipmentStats(cFieldDetails *details, MenuManager *menu, ItemType type, s32 refine, s16 &power,
                                      s16 secondary, s32 rank) {
    char text[8];
    if (type >= ITEM_KNIFE && type <= ITEM_ARROW) {
        menu->SetMenuMessage(286);
        details->DrawMessage(details->mText, 32, 1, &menu->mMenuMessage, false, 44, 45, 0, 0);
        s32 color = 1;
        if (refine) {
            power += sRefineAttack[rank - 1][refine];
            color = 12;
        }
        sprintf(text, "%d", power);
        details->DrawString(details->mText, 32, color, text, 108, 46, 0, 0);
        menu->SetMenuMessage(290);
        details->DrawMessage(details->mText, 32, 1, &menu->mMenuMessage, false, 141, 45, 0, 0);
        menu->SetMenuMessage(315 + secondary);
        details->DrawMessage(details->mText, 32, 1, &menu->mMenuMessage, false, 212, 45, 0, 0);
    } else if (type >= ITEM_SHIELD && type <= ITEM_ACCESSORY) {
        menu->SetMenuMessage(287);
        details->DrawMessage(details->mText, 32, 1, &menu->mMenuMessage, false, 44, 45, 0, 0);
        s32 color = 1;
        if (refine) {
            power += refine;
            color = 12;
        }
        sprintf(text, "%d", power);
        details->DrawString(details->mText, 32, color, text, 108, 46, 0, 0);
        menu->SetMenuMessage(289);
        details->DrawMessage(details->mText, 32, 1, &menu->mMenuMessage, false, 141, 45, 0, 0);
        sprintf(text, "%d", secondary);
        details->DrawString(details->mText, 32, 1, text, 212, 46, 0, 0);
    }
}

void cFieldDetails::DrawEquipment() {
    MenuManager *menu             = MenuManager::GetInstance();
    cItemDatabase *items          = cItemDatabase::GetInstance();
    cCharacterManager *characters = data_020ddb08;
    s16 power, secondary;
    s32 rank;
    Inventory *inventory = Inventory::GetInstance();
    ItemType type;
    s32 id;
    s32 refine;
    power     = 0;
    secondary = 0;
    rank      = 0;
    s32 mode  = MenuManager::GetInstance()->GetMode();
    if (mode == 2 || mode == 4) {
        type = menu->mDetailItemType;
        id   = menu->mDetailItemId;
        if (id == 255) {
            return;
        }
        refine = menu->mDetailRefine;
    } else if (menu->mEquipped) {
        CharacterAppearance appearance = characters->GetCharacter(menu->GetCharacterSlot())->mAppearance;
        s32 unit                       = appearance.mUnitId;
        inventory->GetEquippedItem(unit, (EquipSlot) menu->mEquipSlot, &type, &id);
        refine = inventory->GetEquippedRefine(unit, menu->mEquipSlot);
    } else {
        if (menu->mItemId == 255) {
            return;
        }
        if (!mCarried) {
            inventory->GetEquipment(mCarried, menu->mItemId, &type, &id);
            refine = inventory->GetRefine(mCarried, menu->mItemId);
        } else {
            cCharacter *character = characters->GetCharacter(menu->GetCharacterSlot());
            bool dual             = character->mJob == 12;
            bool arrow            = character->UsesBow();
            s32 index             = inventory->FindEquipment(1, menu->mEquipSlot, menu->mItemId, dual, arrow);
            inventory->GetEquipment(1, index, &type, &id);
            refine = inventory->GetRefine(1, index);
        }
    }
    if (type >= ITEM_KNIFE && type <= ITEM_ARROW) {
        cItemBase *item = items->GetItem(type, id);
        power           = item->GetAttack();
        secondary       = item->GetElement();
        rank            = item->GetGrade();
    } else if (type >= ITEM_SHIELD && type <= ITEM_ACCESSORY) {
        cProtectorItem *item = static_cast<cProtectorItem *>(items->GetItem(type, id));
        power                = item->mDefense;
        secondary            = item->mMagicDefense;
        rank                 = item->GetGrade();
    }
    mEquipment.Format(inventory->GetItemName(type, id));
    this->DrawMessage(mText, 32, 1, &mEquipment, false, 20, 9, 0, 0);
    menu->SetMenuMessage(285);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 44, 30, 0, 0);
    menu->SetMenuMessage(292 + type);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 108, 30, 0, 0);
    DrawEquipmentStats(this, menu, type, refine, power, secondary, rank);
    mEquipment.SetMessage(inventory->GetEquipmentNameId(type, id));
    this->DrawMessage(mText, 32, 1, &mEquipment, false, 32, 90, 224, 160, 0, 0);
    DrawRefinement(this, refine);
}

void cFieldDetails::DrawSundries() {
    MenuManager *menu = MenuManager::GetInstance();
    bool show         = true;
    s32 id;
    s32 mode = MenuManager::GetInstance()->GetMode();
    if (mode == 2 || mode == 4) {
        id = menu->mDetailItemId;
        if (id == 255) {
            show = false;
        }
    } else if (menu->mItemId != 255) {
        s32 index = menu->mItemId;
        id        = Inventory::GetInstance()->GetItemId(ITEM_SUNDRIES, index, mCarried);
    } else {
        show = false;
    }
    if (!show) {
        return;
    }
    mSundries.Format(cItemDatabase::GetInstance()->GetItem(ITEM_SUNDRIES, id)->GetName());
    this->DrawMessage(mText, 32, 1, &mSundries, false, 20, 9, 0, 0);
    menu->SetMenuMessage(285);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 44, 30, 0, 0);
    menu->SetMenuMessage(293);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 108, 30, 0, 0);
    mSundries.SetMessage(Inventory::GetInstance()->GetNameId(ITEM_SUNDRIES, id));
    this->DrawMessage(mText, 32, 1, &mSundries, false, 32, 90, 224, 160, 0, 0);
}

void cFieldDetails::DrawEventItem() {
    MenuManager *menu = MenuManager::GetInstance();
    if (menu->mItemId == 255) {
        return;
    }
    s32 id;
    if (MenuManager::GetInstance()->GetMainMenu()->mMenuId != 38) {
        s32 ids[75];
        if (Inventory::GetInstance()->ListEventItems(ids) <= 0) {
            return;
        }
        id = ids[menu->mItemId];
    } else {
        id = static_cast<cMainPassword *>(MenuManager::GetInstance()->GetMainMenu())->mItemId;
    }
    mEvent.Format(cItemDatabase::GetInstance()->GetItem(ITEM_EVENT, id)->GetName());
    this->DrawMessage(mText, 32, 1, &mEvent, false, 20, 9, 0, 0);
    menu->SetMenuMessage(285);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 44, 30, 0, 0);
    menu->SetMenuMessage(314);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 108, 30, 0, 0);
    mEvent.SetMessage(Inventory::GetInstance()->GetNameId(ITEM_EVENT, id));
    this->DrawMessage(mText, 32, 1, &mEvent, false, 32, 90, 224, 160, 0, 0);
}

void cFieldDetails::DrawCard() {
    if (mCardId >= 66) {
        return;
    }
    s32 id = mCardId;
    Inventory::GetInstance();
    mCard.SetMessage(id);
    this->DrawMessage(mText, 32, 1, &mCard, false, 23, 19, 0, 0);
    id = mCardId;
    Inventory::GetInstance();
    mCard.SetMessage(id + 66);
    this->DrawMessage(mText, 32, 1, &mCard, false, 136, 60, 224, 162, 0, 0);
    id = mCardId;
    mCard.SetMessage(132 + cItemDatabase::GetInstance()->GetItem(ITEM_CARD, id)->GetCardSlotType());
    s32 width = 12;
    if (data_020ddb30->mLanguage == 1) {
        width = 6;
    }
    this->DrawMessage(mText, 32, 1, &mCard, false, 142 + mCard.GetCenterOffset(width, 96), 164, 248, 172, 0, 0);
}

void cFieldDetails::DrawShopItem() {
    MenuManager *menu    = MenuManager::GetInstance();
    cItemDatabase *items = cItemDatabase::GetInstance();
    Inventory *inventory = Inventory::GetInstance();
    s16 power = 0, secondary = 0;
    u8 rank = 0, refine = 0;
    s32 id;
    if (menu->mItemId == 255) {
        return;
    }
    ItemType type = menu->mDetailItemType;
    id            = menu->mDetailItemId;
    if (type == ITEM_CONSUMPTION) {
        mConsumption.Format(items->GetItem(type, id)->GetName());
        this->DrawMessage(mText, 32, 1, &mConsumption, false, 20, 9, 0, 0);
        mConsumption.SetMessage(inventory->GetNameId(type, id));
        this->DrawMessage(mText, 32, 1, &mConsumption, false, 32, 90, 224, 160, 0, 0);
        switch (inventory->GetConsumptionType(id)) {
            case 0:
                menu->SetMenuMessage(325);
                break;
            case 1:
                menu->SetMenuMessage(326);
                break;
            case 2:
            case 3:
            case 7:
            case 8:
                menu->SetMenuMessage(327);
                break;
            case 6:
                menu->SetMenuMessage(329);
                break;
            case 4:
            case 5:
                menu->SetMenuMessage(328);
                break;
            case 10:
            case 11:
            case 12:
            case 13:
                menu->SetMenuMessage(331);
                break;
            case 9:
                menu->SetMenuMessage(330);
                break;
        }
        this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 108, 30, 0, 0);
    } else if (type == ITEM_SUNDRIES) {
        mSundries.Format(items->GetItem(type, id)->GetName());
        this->DrawMessage(mText, 32, 1, &mSundries, false, 20, 9, 0, 0);
        mSundries.SetMessage(inventory->GetNameId(type, id));
        this->DrawMessage(mText, 32, 1, &mSundries, false, 32, 90, 224, 160, 0, 0);
    } else {
        mEquipment.Format(inventory->GetItemName(type, id));
        this->DrawMessage(mText, 32, 1, &mEquipment, false, 20, 9, 0, 0);
        mEquipment.SetMessage(inventory->GetEquipmentNameId(type, id));
        this->DrawMessage(mText, 32, 1, &mEquipment, false, 32, 90, 224, 160, 0, 0);
        refine = menu->mDetailRefine;
        DrawRefinement(this, refine);
    }
    if (type >= ITEM_KNIFE && type <= ITEM_ARROW) {
        menu->SetMenuMessage(292 + type);
        this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 108, 30, 0, 0);
        cItemBase *item = items->GetItem(type, id);
        power           = item->GetAttack();
        secondary       = item->GetElement();
        rank            = item->GetGrade();
    } else if (type >= ITEM_SHIELD && type <= ITEM_ACCESSORY) {
        menu->SetMenuMessage(292 + type);
        this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 108, 30, 0, 0);
        cProtectorItem *item = static_cast<cProtectorItem *>(items->GetItem(type, id));
        power                = item->mDefense;
        secondary            = item->mMagicDefense;
        rank                 = item->GetGrade();
    }
    menu->SetMenuMessage(285);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 44, 30, 0, 0);
    DrawEquipmentStats(this, menu, type, refine, power, secondary, rank);
}

static inline const char *SkillInput(s32 input) {
    return (sSkillInputs + input)[sSkillStride * data_020ddb30->mLanguage];
}

static inline bool UnitActive(const cUnit *unit) {
    if (unit->mFlags & 1) {
        return true;
    }
    return false;
}

void cFieldDetails::DrawSkill() {
    s32 tier;
    MenuManager *menu      = MenuManager::GetInstance();
    cSkillDatabase *skills = cSkillDatabase::GetInstance();
    if (menu->mSkillId == 255 || mSkillLevel == 255) {
        return;
    }
    s32 id = MenuManager::GetInstance()->mSkillId;

    switch (MenuManager::GetInstance()->mCharacterSource) {
        case 0:
        default: {
            u8 slot = MenuManager::GetInstance()->GetCharacterSlot();
            tier    = data_020ddb08->GetCharacter(slot)->mAbilities.GetSkillTier(id);
            break;
        }
        case 1: {
            u8 slot     = MenuManager::GetInstance()->GetCharacterSlot();
            cUnit *unit = data_020ddb30->GetUnit(slot);
            bool active = UnitActive(unit);
            // Fake match: one check drops the second conditional branch before the ability search.
            if (!active) {
                if (active == false) {
                    return;
                }
            }
            Ability *ability = unit->mAbilities;
            s32 count        = unit->mAbilityCount;
            bool found       = false;
            for (s32 i = 0; i < count; i++, ability++) {
                if (ability->mSkillId == id) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                return;
            }
            tier = cAbilityList::CalcTier(ability->mSkillId, ability->mUses);
            break;
        }
        case 2: {
            u8 slot              = MenuManager::GetInstance()->GetCharacterSlot();
            cGuildManager *guild = cGuildManager::GetInstance();
            tier                 = guild->mRecruits[guild->mOrder[slot]].mAbilities.GetSkillTier(id);
            break;
        }
    }
    char text[12];
    mSkill.Format(skills->GetSkill(id)->GetName());
    this->DrawMessage(mText, 32, 1, &mSkill, false, 20, 9, 0, 0);
    if (skills->GetSkill(id)->GetCategory() == cSkillData::CATEGORY_PASSIVE) {
        menu->SetMenuMessage(158);
        this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 44, 45, 0, 0);
        menu->SetMenuMessage(166);
        this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 44, 30, 0, 0);
        sprintf(text, "---");
        this->DrawString(mText, 32, 1, text, 108, 30, 0, 0);
        menu->SetMenuMessage(168);
        this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 56, 70, 0, 0);
        mSkill.SetMessage(7);
        this->DrawMessage(mText, 32, 1, &mSkill, false, 104, 70, 0, 0);
    } else {
        menu->SetMenuMessage(157);
        this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 44, 45, 0, 0);
        menu->SetMenuMessage(166);
        this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 44, 30, 0, 0);
        u16 level = mSkillLevel;
        menu->SetMenuMessage(168);
        this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 56, 70, 0, 0);
        if (level >= 239) {
            mSkill.SetMessage(7);
        } else {
            switch (tier) {
                case 0:
                    mSkill.SetMessage(2);
                    break;
                case 1:
                    mSkill.SetMessage(3);
                    break;
                case 2:
                    mSkill.SetMessage(4);
                    break;
                case 3:
                    mSkill.SetMessage(5);
                    break;
                case 4:
                    mSkill.SetMessage(6);
                    break;
            }
        }
        this->DrawMessage(mText, 32, 1, &mSkill, false, 104, 70, 0, 0);
        if (level >= 239) {
            level = 0;
        }
        sprintf(text, "%2d", SkillManager::GetInstance()->GetSpCost(id, level, tier));
        this->DrawString(mText, 32, 1, text, 108, 31, 0, 0);
    }
    mSkill.SetMessage(gJobData.GetSkillMessage((u8) id));
    this->DrawMessage(mText, 32, 1, &mSkill, false, 14, 86, 110, 168, 0, 0);
    if (skills->GetSkill(id)->GetCategory() == cSkillData::CATEGORY_PASSIVE) {
        mSkill.Format(SkillInput(1));
    } else if (id == 136) {
        mSkill.Format(SkillInput(12));
    } else {
        switch (cSkillDatabase::GetInstance()->GetSkill(id)->GetTargetType()) {
            case 1:
                mSkill.Format(SkillInput(2));
                break;
            case 2:
                mSkill.Format(SkillInput(3));
                break;
            case 3:
                mSkill.Format(SkillInput(4));
                break;
            case 4:
            case 5:
                mSkill.Format(SkillInput(5));
                break;
            case 6:
                mSkill.Format(SkillInput(13));
                break;
            case 7:
                mSkill.Format(SkillInput(6));
                break;
            case 8:
                mSkill.Format(SkillInput(7));
                break;
            case 19:
                mSkill.Format(SkillInput(19));
                break;
            case 9:
                mSkill.Format(SkillInput(8));
                break;
            case 10:
            case 11:
                mSkill.Format(SkillInput(9));
                break;
            case 16:
                mSkill.Format(SkillInput(15));
                break;
            case 12:
                mSkill.Format(SkillInput(10));
                break;
            case 13:
                mSkill.Format(SkillInput(11));
                break;
            case 14:
                mSkill.Format(SkillInput(16));
                break;
            case 15:
                mSkill.Format(SkillInput(17));
                break;
            case 17:
            case 18:
                mSkill.Format(SkillInput(14));
                break;
            default:
                return;
        }
    }
    s32 width = 12;
    if (data_020ddb30->mLanguage == 1) {
        width = 6;
    }
    s32 x = mSkill.GetCenterOffset(width, 120) + 142;
    this->DrawMessage(mText, 32, 1, &mSkill, false, x, 170, 248, 180, 0, 0);
}

void cFieldDetails::DrawShortcutSkill() {
    MenuManager *menu = MenuManager::GetInstance();
    if (menu->mSkillId == 255) {
        return;
    }
    if (Multiplayer::GetInstance()) {
        Multiplayer::GetInstance()->GetLocalId();
    }
    s32 id = menu->mSkillId;
    mSkill.Format(cSkillDatabase::GetInstance()->GetSkill(id)->GetName());
    this->DrawMessage(mText, 32, 2, &mSkill, false, 20, 9, 0, 0);
    char text[128];
    if (cSkillDatabase::GetInstance()->GetSkill(id)->GetCategory() == cSkillData::CATEGORY_PASSIVE) {
        menu->SetMenuMessage(158);
        sprintf(text, "---");
        this->DrawString(mText, 32, 1, text, 108, 30, 0, 0);
    } else {
        menu->SetMenuMessage(157);
        sprintf(text, "%2d", SkillManager::GetInstance()->GetSpCost(id, 0, 4));
        this->DrawString(mText, 32, 1, text, 108, 31, 0, 0);
    }
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 44, 45, 0, 0);
    menu->SetMenuMessage(166);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 44, 30, 0, 0);
    mSkill.SetMessage(gJobData.GetSkillDetailMessage((u8) id));
    this->DrawMessage(mText, 32, 1, &mSkill, false, 20, 86, 236, 178, 0, 0);
}

void cFieldDetails::DrawFaces() {
    for (s32 i = 0; i < 3; i++) {
        if (!mFaces[i].mLoaded || !data_020ddb08->GetCharacter(i)) {
            continue;
        }
        MenuManager *menu = MenuManager::GetInstance();
        if (menu->mPartyEnabled[(u8) i]) {
            DrawSubCell(&mFaces[i].mCells, &mFaces[i].mAnimations, 52 + i * 64, 152, mFaces[i].mChars, mFaces[i].mPalette, 1,
                        0, 0);
        } else {
            DrawSubCell(&mFaces[i].mCells, &mFaces[i].mAnimations, 52 + i * 64, 152, mFaces[i].mChars, mGrayPalette, 1, 0, 0);
        }
        if (MenuManager::GetInstance()->mPartyStatsUp[(u8) i]) {
            DrawSubCell(&mGaugeCells, &mGaugeAnimations, 82 + i * 64, 153, mGaugeChars, mGaugePalette, 0, 0, 0);
        }
        if (MenuManager::GetInstance()->mPartyStatsDown[(u8) i]) {
            DrawSubCell(&mGaugeCells, &mGaugeAnimations, 82 + i * 64, 168, mGaugeChars, mGaugePalette, 0, 1, 0);
        }
        if (MenuManager::GetInstance()->mPartyEquipped[(u8) i]) {
            DrawSubCell(&mGaugeCells, &mGaugeAnimations, 54 + i * 64, 154, mGaugeChars, mGaugePalette, 0, 69, 0);
        }
    }
}

void cFieldDetails::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cFieldDetails::ClearTiles(s32 x, s32 y, s32 width, s32 height) {
    s32 offset = (x + y * 32) * 32;
    MI_CpuClearFast(mText + offset, width * height * 32 - offset);
}

void cFieldDetails::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        MenuManager::GetInstance()->GetSubOam()->EndFrame();
        MI_CpuCopyFast(MenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        if (mUpdatePlanes) {
            u32 planes = GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ;
            if (!mShowBg3) {
                planes &= ~GX_PLANEMASK_BG3;
            }
            GXS_SetVisiblePlane(planes);
            mUpdatePlanes = false;
        }
    }
}

void cFieldDetails::FreeGraphics() {
    if (!mBgChars.IsAllocated()) {
        return;
    }
    MenuManager *menu = MenuManager::GetInstance();
    MI_CpuClearFast(mTextChars.GetAddress(), sizeof(mText));
    menu->GetSubOam()->Clear();
    MI_CpuCopyFast(menu->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
    this->FreeItemIcon();
    if (mGaugeChars.IsAllocated()) {
        menu->GetSubObj()->FreeChars(&mGaugeChars);
        menu->GetSubObjPalette()->FreePalette(&mGaugePalette);
        mGaugeCells.Free();
        mGaugeAnimations.Free();
    }
    if (mIconChars.IsAllocated()) {
        menu->GetSubObj()->FreeChars(&mIconChars);
        menu->GetSubObjPalette()->FreePalette(&mIconPalette);
        mIconCells.Free();
        mIconAnimations.Free();
    }
    mConsumptionBuffer.Free();
    mEquipmentBuffer.Free();
    mSundriesBuffer.Free();
    mCardBuffer.Free();
    mSkillBuffer.Free();
    this->FreeFaces();
    menu->GetSubObjPalette()->FreePalette(&mGrayPalette);
    menu->GetSubBg()->FreeChars(&mBgChars);
    menu->GetSubBg()->FreeChars(&mBlankTile);
    menu->GetSubBg()->FreeChars(&mTextChars);
    menu->GetSubBg()->FreeChars(&mCardChars);
    menu->GetSubBgPalette()->FreePalette(&mBgPalette);
    menu->GetSubBgPalette()->FreePalette(&mTextPalette);
    menu->GetSubBgPalette()->FreePalette(&mCardPalette);
    menu->GetSubBg()->FreeScreen(&mBg0);
    menu->GetSubBg()->FreeScreen(&mBg1);
    menu->GetSubBg()->FreeScreen(&mBg2);
    menu->GetSubBg()->FreeScreen(&mBg3);
    GXS_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cFieldDetails::Release() {
    if (mSelf != NULL) {
        this->FreeGraphics();
        mSelf = NULL;
    }
}

void cFieldDetails::Refresh() {
    this->FreeItemIcon();
    this->LoadItemIcon();
}

void cFieldDetails::LoadItemIcon() {
    MenuManager *menu = MenuManager::GetInstance();
    s32 category      = menu->mDetailCategory;
    if ((!menu->mEquipped && menu->mItemId == 255) || category == 5) {
        return;
    }
    char path[256];
    s32 id = 0;
    ItemType type;
    s32 equipmentId;
    CharacterAppearance::UnitId unit;
    u16 icon;
    s32 mode = MenuManager::GetInstance()->GetMode();
    if (mode == 2 || mode == 4) {
        type        = menu->mDetailItemType;
        equipmentId = id = menu->mDetailItemId;
    } else {
        switch (category) {
            case 0: {
                s32 index            = menu->mItemId;
                Inventory *inventory = Inventory::GetInstance();
                id                   = inventory->GetItemId(ITEM_CONSUMPTION, index, mCarried);
                break;
            }
            case 1:
                if (menu->mEquipped) {
                    unit                 = data_020ddb08->GetCharacter(menu->GetCharacterSlot())->GetAppearance().mUnitId;
                    EquipSlot slot       = (EquipSlot) menu->mEquipSlot;
                    Inventory *inventory = Inventory::GetInstance();
                    inventory->GetEquippedItem(unit, slot, &type, &equipmentId);
                } else if (!mCarried) {
                    s32 index            = menu->mItemId;
                    Inventory *inventory = Inventory::GetInstance();
                    inventory->GetEquipment(mCarried, index, &type, &equipmentId);
                } else {
                    cCharacter *character = data_020ddb08->GetCharacter(menu->GetCharacterSlot());
                    bool arrow            = character->UsesBow();
                    s32 job               = character->mJob;
                    u16 item              = menu->mItemId;
                    s32 slot              = menu->mEquipSlot;
                    Inventory *carried    = Inventory::GetInstance();
                    s32 index             = carried->FindEquipment(1, slot, item, job == 12, arrow);
                    if (index == 100) {
                        return;
                    }
                    Inventory *inventory = Inventory::GetInstance();
                    inventory->GetEquipment(mCarried, index, &type, &equipmentId);
                }
                break;
            case 2: {
                s32 index            = menu->mItemId;
                Inventory *inventory = Inventory::GetInstance();
                id                   = inventory->GetItemId(ITEM_SUNDRIES, index, mCarried);
                break;
            }
            case 3:
                if (MenuManager::GetInstance()->GetMainMenu()->mMenuId != 38) {
                    s32 ids[75];
                    if (Inventory::GetInstance()->ListEventItems(ids) <= 0) {
                        return;
                    }
                    id = ids[menu->mItemId];
                } else {
                    id = static_cast<cMainPassword *>(MenuManager::GetInstance()->GetMainMenu())->mItemId;
                }
                break;
            case 6:
            case 7:
                id = menu->mSkillId;
                if (id == 255) {
                    return;
                }
                break;
        }
    }
    if (category == 4) {
        this->LoadDetailIcon();
        return;
    }
    char prefix[4];

    switch (category) {
        case 1:
            FS_ChangeDir(data_020ddb30->Get2DPath("/item_icon"));
            sprintf(prefix, "iic");
            icon = gEquipmentIcons[(u8) type - ITEM_KNIFE];
            break;
        case 0:
            FS_ChangeDir(data_020ddb30->Get2DPath("/item_icon"));
            sprintf(prefix, "iic");
            icon = data_020c4ce8[(u8) id];
            break;
        case 2:
            FS_ChangeDir(data_020ddb30->Get2DPath("/item_icon"));
            sprintf(prefix, "iic");
            icon = gSundriesIcons[(u8) id];
            break;
        case 3:
            FS_ChangeDir(data_020ddb30->Get2DPath("/item_icon"));
            sprintf(prefix, "iic");
            icon = gEventItemIcons[(u8) id];
            break;
        case 6:
        case 7:
            FS_ChangeDir(data_020ddb30->Get2DPath("/skill_icon"));
            sprintf(prefix, "sic");
            icon = data_020c515c[(u8) id];
            break;
    }

    sprintf(path, "%s%04x.ntrp", prefix, icon);
    mItemPack.Load(path);
    MenuCharacters chars;
    MenuPalette palette;
    chars.LoadData(mItemPack.GetCharacters(0));
    palette.LoadData(mItemPack.GetPalette(0));
    LoadObjChars(menu->GetSubObj(), &mItemChars, chars.mData);
    LoadObjPalette(menu->GetSubObjPalette(), &mItemPalette, palette.mBuffer.mData, palette.mData);
    mItemCells.LoadData(mItemPack.GetCells(0));
    mItemAnimations.LoadData(mItemPack.GetAnimations(0));
    mItemPack.Free();
    if (category >= 6 && category <= 7) {
        u8 set = cSkillDatabase::GetInstance()->GetSkill(id)->GetCategory() == cSkillData::CATEGORY_PASSIVE ? 2 : 1;
        this->UpdateSkillIcons(set);
    }
}

void cFieldDetails::LoadDetailIcon() {
    MenuManager *menu = MenuManager::GetInstance();
    ItemType type     = menu->mDetailItemType;
    u8 id             = menu->mDetailItemId;
    FS_ChangeDir(data_020ddb30->Get2DPath("/item_icon"));
    u16 icon;
    switch (type) {
        case ITEM_CONSUMPTION:
            icon = data_020c4ce8[id];
            break;
        case ITEM_SUNDRIES:
            icon = gSundriesIcons[id];
            break;
        default:
            icon = gEquipmentIcons[(u8) type - ITEM_KNIFE];
            break;
    }
    char path[256];
    sprintf(path, "iic%04x.ntrp", icon);
    mItemPack.Load(path);
    MenuCharacters chars;
    MenuPalette palette;
    chars.LoadData(mItemPack.GetCharacters(0));
    palette.LoadData(mItemPack.GetPalette(0));
    LoadObjPalette(menu->GetSubObjPalette(), &mItemPalette, palette.mBuffer.mData, palette.mData);
    LoadObjChars(menu->GetSubObj(), &mItemChars, chars.mData);
    mItemCells.LoadData(mItemPack.GetCells(0));
    mItemAnimations.LoadData(mItemPack.GetAnimations(0));
    mItemPack.Free();
}

void cFieldDetails::FreeItemIcon() {
    if (mItemChars.IsAllocated()) {
        MenuManager::GetInstance()->GetSubObj()->FreeChars(&mItemChars);
        MenuManager::GetInstance()->GetSubObjPalette()->FreePalette(&mItemPalette);
        mItemCells.Free();
        mItemAnimations.Free();
    }
}

void cFieldDetails::LoadCard(u8 id) {
    if (id >= 66) {
        return;
    }
    cBuffer buffer(0);
    char path[256] = {};
    {
        sprintf(path, data_020ddb30->Get2DPath("/card/mca%04x_ncl.bin"), gCardArtIds[id]);
        buffer.Load(path);
        cNcl palette(buffer.mData);
        s32 size = palette.GetSize();
        DC_FlushRange(palette.GetColors(), size);
        GXS_BeginLoadBGExtPltt();
        GXS_LoadBGExtPltt(palette.GetColors(), (u32) mCardPalette.GetAddress(), size);
        GXS_EndLoadBGExtPltt();
    }
    {
        sprintf(path, data_020ddb30->Get2DPath("/card/mca%04x_ncg.bin"), gCardArtIds[id]);
        buffer.Load(path);
        cNcg chars(buffer.mData);
        s32 size = chars.GetSize();
        MI_CpuCopyFast(chars.GetTiles(), mCardChars.GetAddress(), size);
    }
    {
        sprintf(path, data_020ddb30->Get2DPath("/card/mca%04x_nsc.bin"), gCardArtIds[id]);
        buffer.Load(path);
        cNsc map(buffer.mData);
        CopyBgScreen(map, mBg3, mCardChars, mCardPalette, 3, false);
    }
}

void cFieldDetails::LoadStatusBackground() {
    cBuffer buffer(0);
    {
        buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1531_stse_bg1_nsc.bin"));
        cNsc map(buffer.mData);
        CopyBgScreen(map, mBg2, mBgChars, mBgPalette, 2, false);
    }
    buffer.Free();
}

void cFieldDetails::LoadItemBackground() {
    cBuffer bg0(0), bg1(0);
    bg0.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1532_1_bg0_nsc.bin"));
    bg1.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1532_1_bg1_nsc.bin"));
    cNsc map0(bg0.mData), map1(bg1.mData);
    s32 i;
    u16 *map   = (u16 *) mBg2.GetAddress();
    u16 tile   = mBgChars.GetTileOffset(2);
    u8 palette = mBgPalette.mFirstPalette;
    for (s32 i = 32 * 24; i < 32 * 64; i++) {
        map[i] = (palette << 12) | tile;
    }
    CopyBgScreen(map1, mBg2, mBgChars, mBgPalette, 2, false);
    CopyBgScreen(map0, mBg3, mBgChars, mBgPalette, 2, false);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    bg0.Free();
    bg1.Free();
    mShowBg3 = true;
}

void cFieldDetails::LoadEquipmentBackground() {
    cBuffer buffer(0);
    {
        buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1532_0_bg1_nsc.bin"));
        s32 i;
        u16 *map   = (u16 *) mBg2.GetAddress();
        u16 tile   = mBgChars.GetTileOffset(2);
        u8 palette = mBgPalette.mFirstPalette;
        for (s32 i = 0; i < 32 * 64; i++) {
            map[i] = (palette << 12) | tile;
        }
        cNsc screen(buffer.mData);
        CopyBgScreen(screen, mBg2, mBgChars, mBgPalette, 2, false);
    }
    {
        buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1532_0_bg0_nsc.bin"));
        cNsc screen(buffer.mData);
        CopyBgScreen(screen, mBg3, mBgChars, mBgPalette, 2, false);
    }
    buffer.Free();
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
}

void cFieldDetails::LoadCardBackground() {
    cBuffer buffer(0);
    {
        buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1534_cash_bg1_nsc.bin"));
        cNsc map(buffer.mData);
        CopyBgScreen(map, mBg2, mBgChars, mBgPalette, 2, false);
    }
    buffer.Free();
    mShowBg3 = true;
}

void cFieldDetails::LoadSkillBackground() {
    cBuffer buffer(0);
    {
        buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1521_skli_bg1_nsc.bin"));
        cNsc map(buffer.mData);
        CopyBgScreen(map, mBg2, mBgChars, mBgPalette, 2, false);
    }
    buffer.Free();
    mShowBg3 = false;
}

void cFieldDetails::LoadShortcutBackground() {
    cBuffer buffer(0);
    {
        buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1533_sksh_bg1_nsc.bin"));
        cNsc map(buffer.mData);
        CopyBgScreen(map, mBg2, mBgChars, mBgPalette, 2, false);
    }
    buffer.Free();
    mShowBg3 = false;
}

void cFieldDetails::SetSkillLevel(s32 level) {
    if (level == 255) {
        level = 0;
    }
    mSkillLevel = level;
}

void cFieldDetails::ShowCard(u8 id) {
    if (mCardId != id) {
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
        mCardId = id;
        if (id < 66) {
            this->LoadCard(id);
            GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
        }
        mRedraw = true;
    }
}

void cFieldDetails::ResetCard() {
    mCardId = 66;
}

void cFieldDetails::ShowShortcut(bool item) {
    MenuManager *menu = MenuManager::GetInstance();
    this->ClearTiles(0, 5, 32, 24);
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    if (item) {
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
        this->LoadItemBackground();
        this->Refresh();
        if (menu->mItemId != 255) {
            menu->GetSubOam()->DrawCell(&mItemCells, &mItemAnimations, 4, 28, mItemChars.mTileOffset,
                                        mItemPalette.mFirstPalette, 0, 0, 0);
            menu->GetSubOam()->EndFrame();
            MI_CpuCopyFast(menu->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
        }
        this->LoadIcons(2);
    } else {
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
        this->LoadSkillBackground();
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
        this->Refresh();
        if (menu->mSkillId != 255) {
            menu->GetSubOam()->DrawCell(&mItemCells, &mItemAnimations, 4, 28, mItemChars.mTileOffset,
                                        mItemPalette.mFirstPalette, 0, 0, 0);
            menu->GetSubOam()->EndFrame();
            MI_CpuCopyFast(menu->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
        }
        this->LoadIcons(0);
    }
    mRedraw       = true;
    mUpdatePlanes = true;
}

void cFieldDetails::ShowSkill(s32 category) {
    MenuManager *menu     = MenuManager::GetInstance();
    s32 old               = menu->mDetailCategory;
    menu->mDetailCategory = category;
    this->Refresh();
    menu->mDetailCategory = old;
    mRedraw               = true;
    if (category != menu->mDetailCategory) {
        this->ClearTiles(0, 8, 32, 24);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        if (menu->mSkillId != 255) {
            menu->GetSubOam()->DrawCell(&mItemCells, &mItemAnimations, 4, 28, mItemChars.mTileOffset,
                                        mItemPalette.mFirstPalette, 0, 0, 0);
        }
        menu->GetSubOam()->EndFrame();
        MI_CpuCopyFast(menu->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
        mUpdatePlanes = true;
        if (category == 7) {
            this->LoadSkillBackground();
            menu->mDetailCategory = 7;
        } else {
            this->LoadShortcutBackground();
            menu->mDetailCategory = 6;
        }
    }
}

void cFieldDetails::LoadBackground(s32 category) {
    this->SetBackgroundMode(category);
    this->LoadCategory(category);
}

void cFieldDetails::SetBackgroundMode(s32 category) {
    MenuManager *menu = MenuManager::GetInstance();
    if (category != menu->mDetailCategory) {
        GXS_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
        mUpdatePlanes = true;
    }
    switch (category) {
        case 5:
            G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_256, GX_BG_SCRBASE_0x2000,
                                  GX_BG_CHARBASE_0x04000);
            menu->GetSubBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 1, 1, 4);
            break;
        case 0:
        case 1:
        case 2:
        case 4:
        case 6:
        case 7:
        case 8:
            G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x2000,
                                  GX_BG_CHARBASE_0x00000);
            menu->GetSubBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 0, 4);
            break;
    }
}

void cFieldDetails::LoadCategory(s32 category) {
    switch (category) {
        case 5:
            this->LoadCardBackground();
            break;
        case 0:
        case 2:
        case 3:
            this->LoadItemBackground();
            break;
        case 1:
            this->LoadEquipmentBackground();
            break;
        case 6:
            this->LoadShortcutBackground();
            break;
        case 7:
            this->LoadSkillBackground();
            break;
        case 8:
            this->LoadStatusBackground();
            break;
        case 4:
            if (MenuManager::GetInstance()->GetMainMenu()->mMenuId == 40) {
                this->LoadItemBackground();
            } else {
                this->LoadEquipmentBackground();
            }
            break;
    }
    if (category != MenuManager::GetInstance()->mDetailCategory) {
        GXS_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    }
}

void cFieldDetails::LoadFaces() {
    for (s32 i = 0; i < 3; i++) {
        char path[512]        = {};
        cCharacter *character = data_020ddb08->GetCharacter(i);
        if (!character) {
            mFaces[i].mLoaded = false;
            continue;
        }
        CharacterAppearance appearance = character->mAppearance;
        u8 gender                      = appearance.mHead / 23;
        u8 color                       = appearance.mPalette % 8;
        u8 face                        = appearance.mHead % 23;
        u16 id                         = 0x1600 + gender * 0x80 + face;
        FS_ChangeDir(data_020ddb30->Get2DPath("/up_menu/face"));
        sprintf(path, "sis%4x_%d_%c.NCGR", id, face + 1, gender == 0 ? 'm' : 'f');
        MenuCharacters chars;
        chars.Load(path);
        sprintf(path, "%s", data_020c4d54[color]);
        MenuPalette palette;
        palette.Load(path);
        LoadObjChars(MenuManager::GetInstance()->GetSubObj(), &mFaces[i].mChars, &chars);
        LoadObjPalette(MenuManager::GetInstance()->GetSubObjPalette(), &mFaces[i].mPalette, &palette);
        sprintf(path, "sis%4x_%d_%c.NCER", id, face + 1, gender == 0 ? 'm' : 'f');
        mFaces[i].mCells.Load(path);
        sprintf(path, "sis%4x_%d_%c.NANR", id, face + 1, gender == 0 ? 'm' : 'f');
        mFaces[i].mAnimations.Load(path);
        mFaces[i].mLoaded = true;
    }
}

void cFieldDetails::FreeFaces() {
    for (s32 i = 0; i < 3; i++) {
        if (mFaces[i].mLoaded) {
            MenuManager::GetInstance()->GetSubObj()->FreeChars(&mFaces[i].mChars);
            MenuManager::GetInstance()->GetSubObjPalette()->FreePalette(&mFaces[i].mPalette);
            mFaces[i].mCells.Free();
            mFaces[i].mAnimations.Free();
            mFaces[i].mLoaded = false;
        }
    }
}

void cFieldDetails::UpdateSkillIcons(u8 set) {
    if (set == mIconSet) {
        return;
    }
    MenuManager *menu = MenuManager::GetInstance();
    FS_ChangeDir(data_020ddb30->Get2DPath("/up_menu/cell"));
    MenuCharacters chars;
    menu->GetSubOam()->Clear();
    menu->GetSubOam()->DrawCell(&mItemCells, &mItemAnimations, 4, 28, mItemChars.mTileOffset, mItemPalette.mFirstPalette, 0, 0,
                                0);
    menu->GetSubOam()->EndFrame();
    MI_CpuCopyFast(menu->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
    if (set == 1) {
        this->LoadIcons(0);
        mIconSet = 1;
    } else {
        this->LoadIcons(1);
        mIconSet = 2;
    }
    u8 icon = 0;
    if (set == 1) {
        icon = this->GetSkillIcon(menu->mSkillId);
    }
    if (icon == 255) {
        return;
    }
    if (menu->mDetailCategory == 7) {
        menu->GetSubOam()->DrawCell(&mIconCells, &mIconAnimations, 198, 116, mIconChars.mTileOffset,
                                    mIconPalette.mFirstPalette, 0, icon, 0);
    }
    menu->GetSubOam()->DrawCell(&mItemCells, &mItemAnimations, 4, 28, mItemChars.mTileOffset, mItemPalette.mFirstPalette, 0, 0,
                                0);
    menu->GetSubOam()->EndFrame();
    MI_CpuCopyFast(menu->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
}

u8 cFieldDetails::GetSkillIcon(u16 id) {
    if (id == 136) {
        return 10;
    }
    switch (cSkillDatabase::GetInstance()->GetSkill(id)->GetTargetType()) {
        case 1:
            return 0;
        case 4:
        case 5:
            return 1;
        case 6:
            return 11;
        case 7:
            return 2;
        case 8:
        case 19:
            return 3;
        case 9:
            return 4;
        case 10:
        case 11:
        case 12:
        case 13:
            return 5;
        case 14:
            return 6;
        case 15:
            return 7;
        case 2:
            return 8;
        case 3:
            return 9;
        case 16:
        case 17:
        case 18:
            return 12;
        default:
            return 255;
    }
}

void cFieldDetails::AllocateIcons() {
    if (!mIconChars.IsAllocated()) {
        MenuManager *menu = MenuManager::GetInstance();
        menu->GetSubObj()->AllocateTiles(&mIconChars, 190, 0);
        menu->GetSubObjPalette()->AllocatePalettes(&mIconPalette, 4);
        MenuPalette palette;
        palette.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis1521_skli.NCLR"));
        LoadObjPalette(menu->GetSubObjPalette(), &mIconPalette, &palette);
    }
}

void cFieldDetails::LoadIcons(s32 index) {
    if (!mIconChars.IsAllocated()) {
        this->AllocateIcons();
    }
    MenuManager *menu = MenuManager::GetInstance();
    char path[128];
    MenuCharacters chars;
    MenuPalette palette;
    FS_ChangeDir(data_020ddb30->Get2DPath("/up_menu/cell"));
    const char *names[3][2] = {{sActiveIcon, sActiveIcon}, {sPassiveIcon, sActiveIcon}, {sStatusIcon, sStatusIcon}};
    sprintf(path, "%s.NCGR", names[index][0]);
    chars.Load(path);
    sprintf(path, "%s.NCLR", names[index][1]);
    palette.Load(path);
    sprintf(path, "%s.NCER", names[index][0]);
    mIconCells.Load(path);
    sprintf(path, "%s.NANR", names[index][0]);
    mIconAnimations.Load(path);
    LoadObjChars(menu->GetSubObj(), &mIconChars, &chars);
    LoadObjPalette(menu->GetSubObjPalette(), &mIconPalette, &palette);
}

bool cFieldDetails::IsFading() {
    return mFade.IsActive();
}
