#include "Character/JobData.hpp"
#include "Character/cCharacter.hpp"
#include "Character/cChrParam.hpp"
#include "Item/Inventory.hpp"
#include "Menu/GuildMenu.hpp"
#include "Menu/MenuSizes.hpp"

static inline bool IsSavedUnit(u32 unit) {
    return unit <= 18;
}

class cMainGuildMemberData : public cFieldMenuMode {
    static const s32 ButtonCount;
    static const s32 PreviewSlot;
    static const s32 RecruitId;

public:
    /* 0020 */ cNtrBgScrVrmBlk mBg0;
    /* 004C */ cNtrBgScrVrmBlk mBg1;
    /* 0078 */ cNtrBgScrVrmBlk mBg2;
    /* 00A4 */ cNtrBgScrVrmBlk mBg3;
    /* 00D0 */ cNtrBgChrVrmBlk mBgChars;
    /* 00F4 */ cNtrBgChrVrmBlk mBg2Chars;
    /* 0118 */ cNtrPltRamBlk mBgPalette;
    /* 0138 */ cNtrObjChrVrmBlk mObjChars;
    /* 015C */ cNtrPltRamBlk mObjPalette;
    /* 017C */ MenuCells mCells;
    /* 0194 */ MenuAnimations mAnimations;
    /* 01AC */ cMessage mMessage;
    /* 01D4 */ cBuffer mMessageBuffer;
    /* 01E0 */ u8 mUnk_1E0;
    /* 01E4 */ cNtrPltRamBlk mTextPalette;
    /* 0204 */ cNtrBgChrVrmBlk mTextChars;
    /* 0228 */ u8 mText[32 * 24 * 32];
    /* 6228 */ u8 mPressed;
    /* 6229 */ u8 mUnitId;
    /* 622C */

    cMainGuildMemberData();
    virtual ~cMainGuildMemberData();
    virtual void Init();
    virtual void AllocateScreens();
    virtual void LoadGraphics();
    virtual void FreeGraphics();
    virtual void Release();
    virtual void VBlank(s32 arg);
    virtual s32 Update(fx32 step);
    virtual s32 Draw();

    virtual u8 HandleTouch(MenuTouch *touch, u8 result);
    void InitGraphics();
    void DrawText();
    void DrawButtons();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void ClearText();
    bool Hit(MenuTouch touch, GuildButton button);
};
CHECK_MENU_SIZE(cMainGuildMemberData);

const s32 cMainGuildMemberData::ButtonCount = 3;
const s32 cMainGuildMemberData::PreviewSlot = 29;
const s32 cMainGuildMemberData::RecruitId   = 20;

static GuildCell sCells[]     = {{2, 24, 48}, {91, 44, 152}, {91, 148, 152}, {0, 224, 176}};
static GuildButton sButtons[] = {{44, 152, 72, 20}, {148, 152, 72, 20}, {224, 176, 32, 16}};

cMainGuildMemberData::cMainGuildMemberData() :
    mMessage(24 * gGameData->GetTextCapacityMultiplier()),
    mMessageBuffer(0),
    mPressed(0),
    mUnitId(0) {
    mMenuId                                     = 27;
    mNextMenuId                                 = 27;
    mState                                      = 0;
    MenuManager::GetInstance()->mShowCharacters = true;
}

cMainGuildMemberData::~cMainGuildMemberData() {
    this->Release();
    Inventory::GetInstance()->ClearInactiveBonuses();
}

void cMainGuildMemberData::Init() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    MenuManager *menu = MenuManager::GetInstance();
    menu->ClearButtons();
    mPressed = ButtonCount;
    for (s32 i = 0; i <= 1; ++i) {
        menu->SetButtonOffset(i, -32, 0);
    }
    mState = 6;
}

void cMainGuildMemberData::InitGraphics() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG0Priority(0);
    G2_SetBG1Priority(1);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(3);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x14000);
    G2_SetBG3Priority(2);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x10000);
    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG0,
                     GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ |
                         GX_BLEND_PLANEMASK_BD,
                     0, 0);
}

void cMainGuildMemberData::AllocateScreens() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 2);
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainGuildMemberData::LoadGraphics() {
    s32 unit;
    UnitStats stats;
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/cell"));
    {
        MenuCharacters file;
        file.Load("sis1505_icon.NCGR");
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load("sis1505_icon.NCLR");
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &file);
    }
    mCells.Load("sis1505_icon.NCER");
    mAnimations.Load("sis1505_icon.NANR");
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/bg"));
    cBuffer buffer(0);
    {
        buffer.Load("sis1801_gime_bg_ncl.bin");
        cNcl file(buffer.mData);
        CopyMainBgPalette(mBgPalette, file);
    }
    {
        buffer.Load("sis1506_menu_bg_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBgChars, file, 8);
    }
    {
        buffer.Load("sis1506_menu_bg2_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBg2Chars, file, 4);
    }
    {
        buffer.Load("sis1506_menu_bg2_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2, false);
    }
    {
        buffer.Load("sis1807_mejo_bg1_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    }
    buffer.Free();
    this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));
    if (!mMessageBuffer.mData) {
        mMessageBuffer.LoadFile(gGameData->GetLocalizedPath("msg_gminfo.msg", 0));
        mMessage.SetData(mMessageBuffer.mData);
        mMessage.SetMessage(0);
        mUnk_1E0 = 0;
        this->ResetText();
        mMessage.mLineSpacing = 4;
    }
    InitTextMap(mBg1, mTextChars, mTextPalette, 1);
    bool inParty = false;
    s32 slot     = PreviewSlot;
    CharacterAppearance appearance;
    EquipmentSet equipment;
    // The menu opens only for a saved unit (modes 0, 15, 34) or a recruit (21).
    switch (MenuManager::GetInstance()->GetMode()) {
        case 0:
        case 15:
        case 34: {
            u8 id      = MenuManager::GetInstance()->GetCharacterSlot();
            appearance = gGameData->GetUnit(id)->mAppearance;
            id         = MenuManager::GetInstance()->GetCharacterSlot();
            stats      = gGameData->GetUnit(id)->mStats;
            unit       = MenuManager::GetInstance()->GetCharacterSlot();
            inParty    = gGameData->IsInParty(unit);
            ItemType type;
            s32 itemId;
            if (Inventory::GetInstance()->GetEquippedItem(unit, SLOT_HELMET, &type, &itemId)) {
                appearance.mHeadgear = gJobData.GetHeadgear(itemId);
            }
            for (s32 i = 0; i < 8; ++i) {
                equipment.mItems[i] = *Inventory::GetInstance()->GetEquippedData(unit, i);
            }
            if (inParty) {
                for (s32 i = 0; i < 3; ++i) {
                    if (unit == gCharacterManager->GetCharacter(i)->GetAppearance().mUnitId) {
                        slot = i;
                        break;
                    }
                }
            }
            break;
        }
        case 21: {
            u8 index             = MenuManager::GetInstance()->GetCharacterSlot();
            cGuildManager *guild = cGuildManager::GetInstance();
            appearance           = guild->mRecruits[guild->mOrder[index]].mAppearance;
            index                = MenuManager::GetInstance()->GetCharacterSlot();
            guild                = cGuildManager::GetInstance();
            stats                = guild->mRecruits[guild->mOrder[index]].mStats;
            unit                 = RecruitId;
            break;
        }
    }
    cCharacter *preview = gCharacterManager->CreateCharacter(PreviewSlot, appearance, 0, true);
    if (preview) {
        cVecFx32 position;
        gFieldController->ScreenToWorld(74, 130, &position, 136);
        if (appearance.mJob == 32) {
            position.z += 4;
        }
        preview->SetPosition(position);
        preview->PlayMotion(cCharacter::MOTION_WALK, FX32_ONE);
    }
    // The game assumes preview creation succeeded here.
    preview->mStats.SetBase(&stats);
    if (IsSavedUnit(unit)) {
        Inventory::GetInstance()->UpdateBonuses(unit, NULL);
    }
    MenuManager::GetInstance()->CalculateMemberStats(slot, unit, inParty);
    mUnitId = unit;
}

void cMainGuildMemberData::FreeGraphics() {
    if (!mObjChars.IsAllocated()) {
        return;
    }
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    MenuManager::GetInstance()->GetMainOam()->Clear();
    MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    mMessageBuffer.Free();
    mCells.Free();
    mAnimations.Free();
    MenuManager::GetInstance()->GetMainObj()->FreeChars(&mObjChars);
    MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mObjPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBg2Chars);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mBgPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg1);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
}

void cMainGuildMemberData::Release() {
    this->FreeGraphics();
    if (gCharacterManager->GetCharacter(PreviewSlot)) {
        gCharacterManager->DeleteCharacter(PreviewSlot);
    }
}

void cMainGuildMemberData::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        MenuManager::GetInstance()->GetMainOam()->Clear();
    }
}

u8 cMainGuildMemberData::HandleTouch(MenuTouch *touch, u8 result) {
    u32 button = ButtonCount;
    for (u32 i = 0; i < ButtonCount; ++i) {
        if (i == 2 || MenuManager::GetInstance()->IsButtonReady(i)) {
            if (this->Hit(*touch, sButtons[i])) {
                button = i;
                break;
            }
        }
    }
    if (button == ButtonCount) {
        if (mPressed != ButtonCount) {
            mPressed = ButtonCount;
        }
    } else {
        switch (button) {
            case 0:
                if (touch->flags == MenuTouch::Down) {
                    mPressed = 0;
                } else if (touch->flags == MenuTouch::Released && mPressed == 0) {
                    ChangeMainMenu(17);
                    switch (MenuManager::GetInstance()->GetMode()) {
                        case 0:
                            break;
                        case 15:
                            MenuManager::GetInstance()->SetMode(16);
                            break;
                        case 21:
                            MenuManager::GetInstance()->SetMode(22);
                            break;
                        case 34:
                            MenuManager::GetInstance()->SetMode(35);
                            break;
                    }
                    gSoundManager->PlaySound(0);
                }
                break;
            case 1:
                if (touch->flags == MenuTouch::Down) {
                    mPressed = 1;
                } else if (touch->flags == MenuTouch::Released && mPressed == 1) {
                    MenuManager::GetInstance()->mTransition                = 8;
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 6;
                    MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 16;
                    MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                    switch (MenuManager::GetInstance()->GetMode()) {
                        case 0:
                            break;
                        case 15:
                            MenuManager::GetInstance()->SetMode(17);
                            break;
                        case 21:
                            MenuManager::GetInstance()->SetMode(23);
                            break;
                        case 34:
                            MenuManager::GetInstance()->SetMode(36);
                            break;
                    }
                    gSoundManager->PlaySound(0);
                }
                break;
            case 2:
                if (touch->flags == MenuTouch::Down) {
                    mPressed = 2;
                } else if (touch->flags == MenuTouch::Released && mPressed == 2) {
                    MenuManager::GetInstance()->mTransition                = 8;
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 5;
                    MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 23;
                    MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                    switch (MenuManager::GetInstance()->GetMode()) {
                        case 0:
                            break;
                        case 15:
                            MenuManager::GetInstance()->SetMode(14);
                            break;
                        case 21:
                            MenuManager::GetInstance()->SetMode(20);
                            break;
                        case 34:
                            MenuManager::GetInstance()->SetMode(33);
                            break;
                    }
                    gSoundManager->PlaySound(1);
                }
                break;
        }
    }
    return result;
}

s32 cMainGuildMemberData::Update(fx32 step) {
    switch (mState) {
        case 0:
            this->Init();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            break;
        case 6:
            MenuManager::GetInstance()->SlideButtons(4);
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            return 60;
        case 5:
            MenuManager::GetInstance()->SlideButtons(4);
            break;
    }
    return 27;
}

s32 cMainGuildMemberData::Draw() {
    switch (mState) {
        case 8:
            return 1;
        case 4:
        case 5:
        case 6:
            this->ClearText();
            this->DrawText();
            this->DrawButtons();
            break;
    }
    return 0;
}

void cMainGuildMemberData::DrawText() {
    UnitSettings settings;
    s32 spacing, x, index;
    MenuManager *menu = MenuManager::GetInstance();
    switch (MenuManager::GetInstance()->GetMode()) {
        case 21:
            menu->SetMenuMessage(417);
            this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 10, 2, 0, 0);
            menu->SetMenuMessage(454);
            this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 10, 178, 0, 0);
            break;
        case 15:
            menu->SetMenuMessage(87);
            this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 10, 2, 0, 0);
            menu->SetMenuMessage(450);
            this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 10, 178, 0, 0);
            break;
        case 34:
            menu->SetMenuMessage(87);
            this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 10, 2, 0, 0);
            menu->SetMenuMessage(450);
            this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 10, 178, 0, 0);
            break;
        default:
            menu->SetMenuMessage(87);
            this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 10, 2, 0, 0);
            menu->SetMenuMessage(450);
            this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 10, 178, 0, 0);
            break;
    }
    spacing = 24;
    x       = 0;
    if (gGameData->mLanguage == 1) {
        spacing = 0;
        x       = -2;
    }
    menu->SetMenuMessage(274);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 22, 30, 0, 0);
    menu->SetMenuMessage(177);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 139 + x, 56, 0, spacing);
    menu->SetMenuMessage(178);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 139 + x, 80, 0, spacing);
    if (IsSavedUnit(mUnitId)) {
        cUnit *unit = gGameData->GetUnit(mUnitId);
        settings    = unit->mSettings;
        index       = unit->mPerson;
        if (mUnitId >= 1 && mUnitId <= 4) {
            index = mUnitId + 6;
        }
    } else if (mUnitId == RecruitId) {
        u8 slot              = menu->GetCharacterSlot();
        cGuildManager *guild = cGuildManager::GetInstance();
        settings             = guild->mRecruits[guild->mOrder[slot]].mSettings;
        slot                 = menu->GetCharacterSlot();
        guild                = cGuildManager::GetInstance();
        index                = guild->mRecruits[guild->mOrder[slot]].mPerson;
    }
    mMessage.SetMessage(mUnitId == 0 ? 16 : index + 5);
    this->DrawMessage(mText, 32, 1, &mMessage, false, 182, 56, 0, 0);
    mMessage.SetMessage(mUnitId == 0 ? 16 : cChrParam::GetInstance()->GetTrustLevel(settings.mTrust));
    this->DrawMessage(mText, 32, 1, &mMessage, false, 182, 80, 0, 0);
    if (menu->IsButtonReady(0)) {
        s32 y = mPressed == 0 ? 1 : 0;
        menu->SetMenuMessage(428);
        s32 gap = 15;
        if (gGameData->mLanguage == 1) {
            gap = 0;
        }
        this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 47, 156 + y, 0, gap);
    }
    if (menu->IsButtonReady(1)) {
        s32 y = mPressed == 1 ? 1 : 0;
        menu->SetMenuMessage(429);
        this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 149, 156 + y, 0, 0);
    }
}

void cMainGuildMemberData::DrawButtons() {
    MenuManager *manager = MenuManager::GetInstance();

    {
        u8 palette;
        u16 tile;
        s32 offset = mPressed == 0 ? 1 : 0;
        s32 y      = manager->mButtons[0].mOffset;
        if (manager->mButtons[0].mTarget != y) {
            offset = 0;
        }
        palette           = mObjPalette.mFirstPalette;
        tile              = mObjChars.mTileOffset;
        MenuManager *menu = MenuManager::GetInstance();
        s32 position      = sCells[1].y + offset;
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, sCells[1].x, position + y, tile, palette, 3,
                                     sCells[1].sequence + offset, 0);
    }

    {
        u8 palette;
        u16 tile;
        s32 offset = mPressed == 1 ? 1 : 0;
        s32 y      = manager->mButtons[1].mOffset;
        if (manager->mButtons[1].mTarget != y) {
            offset = 0;
        }
        palette           = mObjPalette.mFirstPalette;
        tile              = mObjChars.mTileOffset;
        MenuManager *menu = MenuManager::GetInstance();
        s32 position      = sCells[2].y + offset;
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, sCells[2].x, position + y, tile, palette, 3,
                                     sCells[2].sequence + offset, 0);
    }

    {
        s32 offset        = mPressed == 2 ? 1 : 0;
        u8 palette        = mObjPalette.mFirstPalette;
        u16 tile          = mObjChars.mTileOffset;
        MenuManager *menu = MenuManager::GetInstance();
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, sCells[3].x, sCells[3].y + offset, tile, palette, 2,
                                     sCells[3].sequence + offset, 0);
    }
}

void cMainGuildMemberData::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainGuildMemberData::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

bool cMainGuildMemberData::Hit(MenuTouch touch, GuildButton button) {
    return HitGuildButton(touch, button);
}
