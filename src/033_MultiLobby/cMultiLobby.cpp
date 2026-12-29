#include "Graphics/FadeManager.hpp"
#include "Map/cMap.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuMotion.hpp"
#include "Menu/MultiLobby.hpp"
#include "Menu/MultiMenu.hpp"
#include "Menu/MultiStart.hpp"
#include "Script/CFlag.hpp"
#include "Sound/SoundManager.hpp"

namespace MultiMenu {
    static const MenuRect sButtons[] = {
        {224, 176, 255, 192}, {68, 48, 203, 72}, {68, 80, 203, 104},
        {68, 112, 203, 136},  {60, 64, 195, 86}, {60, 96, 195, 120},
    };

    class cMultiLobby : public cFieldMenuMode {
    public:
        /* 0020 */ cMessage mMessage;
        /* 0048 */ cBuffer mMessageBuffer;
        /* 0054 */ cNtrPltRamBlk mTextPalette;
        /* 0074 */ cNtrBgChrVrmBlk mTextChars;
        /* 0098 */ u8 mText[32 * 24 * 32];
        /* 6098 */ cNtrObjChrVrmBlk mObjChars;
        /* 60BC */ cNtrPltRamBlk mObjPalette;
        /* 60DC */ MenuCells mCells;
        /* 60F4 */ MenuAnimations mAnimations;
        /* 610C */ cNtrPltRamBlk mBgPalette;
        /* 612C */ cNtrBgScrVrmBlk mBg1;
        /* 6158 */ cNtrBgChrVrmBlk mBg2Chars;
        /* 617C */ cNtrBgScrVrmBlk mBg2;
        /* 61A8 */ cNtrBgChrVrmBlk mBg3Chars;
        /* 61CC */ cNtrBgScrVrmBlk mBg3;
        /* 61F8 */ u8 mPage;
        /* 61F9 */ u8 mLocalId;
        /* 61FA */ bool mChooseFloor;
        /* 61FB */ u8 mLastFloorOption;
        /* 61FC */ u8 mVotes[3];
        /* 6200 */ u16 mPlayers;
        /* 6202 */ u16 mReceived;
        /* 6204 */ u16 mReady;
        /* 6208 */ DWCFriendData mToken;
        /* 6214 */ u16 mDelay;
        /* 6218 */ OSTick mStartTime;
        /* 6220 */ u8 mBackground;
        /* 6221 */ u8 mLoadedBackground;
        /* 6222 */ MenuMotion mMotion;
        /* 64A4 */

        cMultiLobby();
        virtual ~cMultiLobby();
        virtual void Init();
        virtual void AllocateScreens();
        virtual void LoadGraphics();
        virtual void FreeGraphics();
        virtual void Release();
        virtual void VBlank(s32 arg);
        virtual s32 Update(fx32 step);
        virtual s32 Draw();
        virtual void ResetButtons();
        virtual u8 HandleTouch(MenuTouch *touch, u8 result);
        virtual bool HitButton(MenuTouch *touch, u8 index);
        virtual bool CancelButton(MenuTouch *touch, u8 index);

        enum {
            MULTIPLAYER_LOBBY = true,
            APPEARANCE        = 2,
            NO_VOTE           = 3
        };
        void InitGraphics();
        void DrawText();
        void DrawButtons();
        void ClearText();
        void LoadPalette(cNtrPltRamBlk *block, const char *path);
        void SetPage(u8 page);
        void UpdateTimer();
        void ExchangeVotes();
        void ExchangeDungeon();
        template <int FirstArea> void ExchangeEnemies();
        void ExchangeTokens();
        void ResolveVotes();
        void StartDungeon();

        void PrepareCharacter() {
            this->StartExchange();
            cCharacterManager *characters = data_020ddb08;
            characters->SaveUnit(Multiplayer::GetLocalPlayerId());
            characters->CopyToLeader(Multiplayer::GetLocalPlayerId());
        }
        void StartExchange() {
            if (mChooseFloor) {
                this->SetPage(1);
            } else {
                this->SetPage(APPEARANCE);
                ResetExchange(*this);
            }
        }
        OSTick Elapsed() const {
            return OS_GetTick() - mStartTime;
        }
        void SelectLobbyButtons(bool &actions) const {
            switch (mPage) {
                case 0:
                    actions = true;
                    break;
                case 1:
                    actions = false;
                    break;
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                    if (mChooseFloor) {
                        actions = false;
                    }
                    break;
            }
        }
        static bool IsLocal() {
            bool active = false;
            if (Multiplayer::GetInstance()) {
                active = Multiplayer::GetInstance()->mMode == Multiplayer::MODE_LOCAL;
            }
            return active;
        }
        static bool IsWifi() {
            bool active = false;
            if (Multiplayer::GetInstance()) {
                active = Multiplayer::GetInstance()->mMode == Multiplayer::MODE_WIFI;
            }
            return active;
        }
        void StartCountdown() {
            if (mDelay == WAITING && mReceived == mPlayers) {
                mDelay     = START_DELAY;
                mStartTime = OS_GetTick();
            }
            if (mDelay < WAITING) {
                OSTick elapsed = this->Elapsed();
                Network::GetInstance()->SendCountdown(0, START_DELAY - OS_TicksToMilliSeconds(elapsed));
            }
        }
        void ReadCountdown() {
            if (mReceived == mPlayers && mDelay == WAITING) {
                u32 offset = Network::GetInstance()->FindPacket(0, Network::PACKET_COUNTDOWN, NULL);
                if (offset) {
                    mDelay     = Network::GetInstance()->ReadCountdown(offset);
                    mStartTime = OS_GetTick();
                }
            }
        }
    };

    cMultiLobby::cMultiLobby() :
        mMessage(40 * data_020ddb30->GetTextCapacityMultiplier()),
        mMessageBuffer(0) {
        mMenuId     = 46;
        mNextMenuId = 46;
        mState      = 0;
    }

    cMultiLobby::~cMultiLobby() {
        this->Release();
    }

    void cMultiLobby::Init() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        mState            = 6;
        mLoadedBackground = 0;
        this->SetPage(0);
        mLocalId         = Multiplayer::GetLocalPlayerId();
        mChooseFloor     = data_020ddb30->mFloor == 0;
        mLastFloorOption = data_020ddb30->GetLastFloorOption();
        for (u32 i = 0; i < 3; ++i) {
            mVotes[i] = NO_VOTE;
        }
        mPlayers = Multiplayer::GetInstance()->GetAidBitmap();
        ResetExchange(*this);
        mStartTime = 0;
        if (MenuManager::GetInstance()->mTimeLimit == 0xFFFF) {
            MenuManager::GetInstance()->mTimeLimit = 301;
        }
        MenuManager::GetInstance()->mShowLinkLevel = true;
    }

    typedef cMultiLobby StartMenu;
} // namespace MultiMenu

#include "Menu/MultiStartGraphics.hpp"

namespace MultiMenu {
    s32 cMultiLobby::Update(fx32 step) {
        if (IsLocal()) {
            Multiplayer::GetInstance()->CheckLocalError();
        } else if (IsWifi()) {
            Multiplayer::GetInstance()->CheckWifiError();
        }
        switch (mState) {
            case 0:
                this->Init();
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 6:
            case 9:
            case 10:
                break;
            case 7:
                mState = 8;
                break;
            case 8:
                return 60;
            case 5:
                mMotion.Update(FX32_ONE);
                switch (mPage) {
                    case 0:
                    case 1:
                        this->UpdateTimer();
                        this->ExchangeVotes();
                        break;
                    case 2:
                        this->UpdateTimer();
                        ExchangeAppearance(*this);
                        break;
                    case 3:
                        this->UpdateTimer();
                        ExchangeStats(*this);
                        break;
                    case 4:
                        this->UpdateTimer();
                        ExchangeAbilities(*this);
                        break;
                    case 5:
                        this->UpdateTimer();
                        ExchangeEquipment<cMultiLobby, 0>(*this);
                        break;
                    case 6:
                        this->UpdateTimer();
                        ExchangeEquipment<cMultiLobby, 4>(*this);
                        break;
                    case 7:
                        this->UpdateTimer();
                        this->ExchangeDungeon();
                        break;
                    case 8:
                        this->UpdateTimer();
                        this->ExchangeEnemies<0>();
                        break;
                    case 9:
                        this->UpdateTimer();
                        this->ExchangeEnemies<5>();
                        break;
                    case 10:
                        this->ExchangeTokens();
                        break;
                    case 11:
                        break;
                }
                break;
        }
        return 46;
    }

    u8 cMultiLobby::HandleTouch(MenuTouch *touch, u8 result) {
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        if (mMotion.mSlots[0].type == 4 || mMotion.mSlots[1].type == 4 || mMotion.mSlots[2].type == 4) {
            return 0;
        }
        if (mPage == 0) {
            for (s32 i = 0; i < 2; ++i) {
                if (this->HitButton(touch, i + 4)) {
                    if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                        MenuManager::GetInstance()->mPressedButton = i + 4;
                        MenuManager::GetInstance()->SetButtonState(i + 4, 1, 1);
                        result = 1;
                    }
                    if ((touch->flags & MenuTouch::Released) && MenuManager::GetInstance()->mPressedButton == i + 4) {
                        MenuManager::GetInstance()->SetButtonState(i + 4, 1, 0);
                        if (i == 0) {
                            OpenLobbyEquipment();
                            MenuManager::GetInstance()->SetCharacterSlot(mLocalId);
                            MenuManager::GetInstance()->SetMainPage(0);
                        } else if (i == 1) {
                            this->PrepareCharacter();
                        }
                        data_020ddbd8->PlaySound(0);
                    }
                }
            }
        } else if (mPage == 1) {
            if (this->HitButton(touch, 0) && mVotes[mLocalId] == NO_VOTE) {
                if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                    MenuManager::GetInstance()->SetButtonState(0, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = 0;
                    result                                     = 1;
                }
                if ((touch->flags & MenuTouch::Released) && MenuManager::GetInstance()->mPressedButton == 0) {
                    MenuManager::GetInstance()->SetButtonState(0, 1, 0);
                    this->SetPage(0);
                    data_020ddbd8->PlaySound(1);
                }
            }
            if (mReceived != mPlayers) {
                u8 count = mLastFloorOption + 1;
                for (s32 i = 0; i < count; ++i) {
                    if (this->HitButton(touch, i + 1)) {
                        if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                            MenuManager::GetInstance()->mPressedButton = i + 1;
                            MenuManager::GetInstance()->SetButtonState(i + 1, 1, 1);
                            result = 1;
                        }
                        if ((touch->flags & MenuTouch::Released) && MenuManager::GetInstance()->mPressedButton == i + 1) {
                            MenuManager::GetInstance()->SetButtonState(i + 1, 1, 0);
                            mVotes[mLocalId] = i;
                            if (!(mReceived & (1 << mLocalId))) {
                                mReceived |= 1 << mLocalId;
                            }
                            data_020ddbd8->PlaySound(0);
                        }
                    }
                }
            }
        }
        return result;
    }

    s32 cMultiLobby::Draw() {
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
            case 0:
            case 1:
            case 2:
            case 3:
            case 7:
            case 9:
            case 10:
                break;
        }
        return 0;
    }

    void cMultiLobby::DrawText() {
        bool actions = true;
        mMessage.SetMessage(10);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        MenuManager::GetInstance()->DrawTime(&mMessage, mText, 32);
        DrawMainCell(&mCells, &mAnimations, 190, 0, mObjChars, mObjPalette, 2, 135, 0);
        this->SelectLobbyButtons(actions);
        if (actions) {
            DrawLobbyActions(*this);
        } else {
            DrawFloorOptions(*this, 78);
        }
    }

    void cMultiLobby::DrawButtons() {
        bool actions = true;
        s32 sequence;
        this->SelectLobbyButtons(actions);
        if (actions) {
            s16 y    = mMotion.mSlots[0].y + 64;
            sequence = MenuManager::GetInstance()->GetButtonState(4) ? 113 : 112;
            DrawMainCell(&mCells, &mAnimations, 60, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
            y = mMotion.mSlots[1].y + 96;
            if (mPage >= 2 && mPage <= 10) {
                DrawMainCell(&mCells, &mAnimations, 60, y, mObjChars, mObjPalette, 2, 113, 0);
            } else {

                sequence = MenuManager::GetInstance()->GetButtonState(5) ? 113 : 112;
                DrawMainCell(&mCells, &mAnimations, 60, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
            }
        } else {
            for (s32 i = 0; i < 3; ++i) {
                u8 palette;
                u16 tile;
                s16 x = sButtons[i + 1].left;
                s16 y = sButtons[i + 1].top + mMotion.mSlots[(s16) i].y;
                s32 seq;
                bool selected = true;
                if (!MenuManager::GetInstance()->GetButtonState(i + 1) && mVotes[mLocalId] != i) {
                    selected = false;
                }
                if (selected) {
                    seq = 113;
                } else if (mLastFloorOption < i) {
                    seq = 114;
                } else {
                    seq = 112;
                }
                palette = mObjPalette.mFirstPalette;
                tile    = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, x, y, tile, palette, 2, (u8) seq, 0);
            }
            for (u32 i = 0; i < 3; ++i) {
                u8 palette;
                u16 tile;
                u8 vote = mVotes[i];
                if (vote != NO_VOTE) {
                    palette = mObjPalette.mFirstPalette;
                    tile    = mObjChars.mTileOffset;
                    MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, sButtons[vote + 1].left - 8,
                                                                       sButtons[vote + 1].top, tile, palette, 2, 115 + i, 0);
                }
            }
        }
        if (mPage == 1 && mVotes[mLocalId] == NO_VOTE) {
            sequence = MenuManager::GetInstance()->GetButtonState(0);
            DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        } else {
            DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, 121, 0);
        }
    }

    void cMultiLobby::VBlank(s32 arg) {
        CopyMainGraphics(*this);
        if (mLoadedBackground != mBackground) {
            cBuffer buffer(0);
            switch (mBackground) {
                case 0:
                    buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1980_muts_bg1_nsc.bin"));
                    break;
                case 1:
                    buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1981_loby_bg1_nsc.bin"));
                    break;
                default:
                    return;
            }
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2, false);
            mLoadedBackground = mBackground;
        }
    }

    void cMultiLobby::Release() {
        this->FreeGraphics();
    }

    void cMultiLobby::FreeGraphics() {
        FreeMainGraphics(*this);
    }

    void cMultiLobby::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool cMultiLobby::HitButton(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }

    bool cMultiLobby::CancelButton(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void cMultiLobby::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    void cMultiLobby::ResetButtons() {
        if (MenuManager::GetInstance()->mUnk_1013) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
            MenuManager::GetInstance()->SetButtonState(2, 1, 0);
            MenuManager::GetInstance()->SetButtonState(3, 1, 0);
            MenuManager::GetInstance()->SetButtonState(4, 1, 0);
            MenuManager::GetInstance()->SetButtonState(5, 1, 0);
        }
    }

    void cMultiLobby::SetPage(u8 page) {
        mPage                                             = page;
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        switch (mPage) {
            case 0:
                mBackground = 0;
                ShowLobbyActions(mMotion);
                break;
            case 1:
                mBackground = 1;
                ShowFloorOptions(mMotion);
                break;
            case 11:
                break;
        }
    }
    void cMultiLobby::UpdateTimer() {
        MenuManager::GetInstance()->UpdateTime();
    }

    inline void FinishEquipmentExchange(cMultiLobby &menu) {
        if (menu.mLocalId == 0) {
            cMap::CreateMultiDungeon();
        }
        menu.SetPage(7);
    }
} // namespace MultiMenu

#include "Menu/MultiExchange.hpp"

namespace MultiMenu {
    void cMultiLobby::ExchangeVotes() {
        if (MenuManager::GetInstance()->mTimeLeft == 0) {
            switch (mPage) {
                case 0:
                    this->StartExchange();
                    break;
                case 1:
                    mDelay = 0;
                    break;
            }
        }
        CheckReady<cMultiLobby, Network::PACKET_FLOOR_VOTE>(*this, mLocalId);
        for (u32 i = 0; i < 3; ++i) {
            if (Multiplayer::GetInstance()->IsConnected(i) && i != mLocalId) {
                u32 offset = Network::GetInstance()->FindPacket(i, Network::PACKET_FLOOR_VOTE, NULL);
                if (offset) {
                    u16 vote = Network::GetInstance()->ReadFloorVote(offset);
                    if (vote != mVotes[i]) {
                        mVotes[i] = vote;
                    }
                    if (!(mReceived & (1 << i))) {
                        mReceived |= 1 << i;
                    }
                }
            }
        }
        if (mVotes[mLocalId] != NO_VOTE) {
            Network *net = Network::GetInstance();
            net->SendFloorVote(mLocalId, mLastFloorOption, mVotes[mLocalId], mReceived == mPlayers);
        }
        if (mDelay < WAITING) {
            this->ResolveVotes();
            if (mDelay < OS_TicksToMilliSeconds(this->Elapsed())) {
                SelectStartingFloor(mVotes[mLocalId]);
                this->SetPage(APPEARANCE);
                ResetExchange(*this);
            }
        }
    }

    template void ExchangeAppearance(cMultiLobby &);
    template void ExchangeStats(cMultiLobby &);
    template void ExchangeAbilities(cMultiLobby &);
    template void ExchangeEquipment<cMultiLobby, 0>(cMultiLobby &);
    template void ExchangeEquipment<cMultiLobby, 4>(cMultiLobby &);

    // The client acknowledges a layout or enemy block only after two consecutive packets agree.
    inline void CheckDungeonField(s8 value, s8 GameData::*member, bool &same) {
        GameData *game = GetGameData();
        if (value != game->*member) {
            game->*member = value;
            same          = false;
        }
    }

    template <class T, int Size> inline void CheckDungeonEntry(T value, T (GameData::*member)[Size], s32 index, bool &same) {
        GameData *game = GetGameData();
        if (value != (game->*member)[index]) {
            (game->*member)[index] = value;
            same                   = false;
        }
    }

    inline void CheckEnemy(s16 enemy, s32 area, s32 index, bool &same) {
        GameData *game = GetGameData();
        if (enemy != game->mEnemies[area][index]) {
            game->mEnemies[area][index] = enemy;
            same                        = false;
        }
    }

    void cMultiLobby::ExchangeDungeon() {
        s8 areas[9];
        u8 routes[9];
        u32 values[4];
        s8 floor, type, number, gimmick, start, goal;

        u32 offset;
        if (mLocalId == 0) {
            for (u32 i = 1; i < 3; ++i) {
                if (Multiplayer::GetInstance()->IsConnected(i) && !(mReceived & (1 << i))) {
                    offset = Network::GetInstance()->FindPacket(i, Network::PACKET_DUNGEON_LAYOUT, NULL);
                    if (offset && Network::GetInstance()->ReadDungeonLayoutReady(offset)) {
                        mReceived |= (1 << i) + 1;
                    }
                }
            }
            this->StartCountdown();
        } else if (mReceived == 0) {
            offset = Network::GetInstance()->FindPacket(0, Network::PACKET_DUNGEON_LAYOUT, NULL);
            if (offset) {
                Network::GetInstance()->ReadDungeonLayout(offset, &floor, &type, &number, &gimmick, &start, &goal);
                data_020ddb30->mFloor       = floor;
                data_020ddb30->mDungeonType = type;
                data_020ddb30->mDungeonNo   = number;
                data_020ddb30->mGimmick     = gimmick;
                data_020ddb30->mStart       = start;
                data_020ddb30->mGoal        = goal;
                for (u32 i = 0; i < 9; ++i) {
                    areas[i]                        = Network::GetInstance()->ReadDungeonArea(offset, i);
                    data_020ddb30->mAreas[(s32) i]  = areas[i];
                    routes[i]                       = Network::GetInstance()->ReadDungeonRoutes(offset, i);
                    data_020ddb30->mRoutes[(s32) i] = routes[i];
                    if (i < 4) {
                        values[i]                            = Network::GetInstance()->ReadDungeonGimmickData(offset, i);
                        data_020ddb30->mGimmickData[(s32) i] = values[i];
                    }
                }
                mReceived = 1;
            }
        } else if (mReceived == 1) {
            offset = Network::GetInstance()->FindPacket(0, Network::PACKET_DUNGEON_LAYOUT, NULL);
            if (offset) {
                bool same = true;
                Network::GetInstance()->ReadDungeonLayout(offset, &floor, &type, &number, &gimmick, &start, &goal);
                CheckDungeonField(floor, &GameData::mFloor, same);
                CheckDungeonField(type, &GameData::mDungeonType, same);
                CheckDungeonField(number, &GameData::mDungeonNo, same);
                CheckDungeonField(gimmick, &GameData::mGimmick, same);
                CheckDungeonField(start, &GameData::mStart, same);
                CheckDungeonField(goal, &GameData::mGoal, same);
                for (u32 i = 0; i < 9; ++i) {
                    areas[i] = Network::GetInstance()->ReadDungeonArea(offset, i);
                    CheckDungeonEntry(areas[i], &GameData::mAreas, i, same);
                    routes[i] = Network::GetInstance()->ReadDungeonRoutes(offset, i);
                    CheckDungeonEntry(routes[i], &GameData::mRoutes, i, same);
                    if (i < 4) {
                        values[i] = Network::GetInstance()->ReadDungeonGimmickData(offset, i);
                        CheckDungeonEntry(values[i], &GameData::mGimmickData, i, same);
                    }
                }
                if (same) {
                    mReceived = mPlayers;
                }
            }
        } else {
            this->ReadCountdown();
        }
        GameData *game = data_020ddb30;
        floor          = game->mFloor;
        type           = game->mDungeonType;
        number         = game->mDungeonNo;
        gimmick        = game->mGimmick;
        start          = game->mStart;
        goal           = game->mGoal;
        for (u32 i = 0; i < 9; ++i) {
            areas[i]  = game->mAreas[(s32) i];
            routes[i] = game->mRoutes[(s32) i];
            if (i < 4) {
                values[i] = game->mGimmickData[(s32) i];
            }
        }
        Network::GetInstance()->SendDungeonLayout(mLocalId, floor, type, number, gimmick, start, goal, areas, routes, values,
                                                  mReceived == mPlayers);
        if (mDelay < WAITING && mDelay < OS_TicksToMilliSeconds(this->Elapsed())) {
            this->SetPage(8);
            ResetExchange(*this);
        }
    }

    template <int FirstArea> void cMultiLobby::ExchangeEnemies() {
        enum {
            COUNT  = FirstArea == 0 ? 5 : 4,
            PACKET = FirstArea == 0 ? Network::PACKET_FIRST_ENEMY_BLOCK : Network::PACKET_SECOND_ENEMY_BLOCK
        };

        s16 enemies[COUNT][5];
        u32 offset;
        if (mLocalId == 0) {
            for (u32 i = 1; i < 3; ++i) {
                if (Multiplayer::GetInstance()->IsConnected(i) && !(mReceived & (1 << i))) {
                    offset = Network::GetInstance()->FindPacket(i, PACKET, NULL);
                    if (offset && (FirstArea == 0 ? Network::GetInstance()->ReadFirstEnemyBlockReady(offset)
                                                  : Network::GetInstance()->ReadSecondEnemyBlockReady(offset))) {
                        mReceived |= (1 << i) + 1;
                    }
                }
            }
            this->StartCountdown();
        } else if (mReceived == 0) {
            offset = Network::GetInstance()->FindPacket(0, PACKET, NULL);
            if (offset) {
                for (u32 i = 0; i < COUNT; ++i) {
                    for (u32 j = 0; j < 5; ++j) {
                        enemies[i][j] = FirstArea == 0 ? Network::GetInstance()->ReadFirstEnemyBlock(offset, i, j)
                                                       : Network::GetInstance()->ReadSecondEnemyBlock(offset, i, j);
                        data_020ddb30->mEnemies[(s32) (i + FirstArea)][(s32) j] = enemies[i][j];
                    }
                }
                mReceived = 1;
            }
        } else if (mReceived == 1) {
            offset = Network::GetInstance()->FindPacket(0, PACKET, NULL);
            if (offset) {
                bool same = true;
                for (u32 i = 0; i < COUNT; ++i) {
                    for (u32 j = 0; j < 5; ++j) {
                        enemies[i][j] = FirstArea == 0 ? Network::GetInstance()->ReadFirstEnemyBlock(offset, i, j)
                                                       : Network::GetInstance()->ReadSecondEnemyBlock(offset, i, j);
                        CheckEnemy(enemies[i][j], i + FirstArea, j, same);
                    }
                }
                if (same) {
                    mReceived = mPlayers;
                }
            }
        } else {
            this->ReadCountdown();
        }
        for (u32 i = 0; i < COUNT; ++i) {
            for (u32 j = 0; j < 5; ++j) {
                enemies[i][j] = data_020ddb30->mEnemies[(s32) (i + FirstArea)][(s32) j];
            }
        }
        if (FirstArea == 0) {
            Network::GetInstance()->SendFirstEnemyBlock(mLocalId, &enemies[0][0], mReceived == mPlayers);
        } else {
            Network::GetInstance()->SendSecondEnemyBlock(mLocalId, &enemies[0][0], mReceived == mPlayers);
        }
        if (mDelay < WAITING && mDelay < OS_TicksToMilliSeconds(this->Elapsed())) {
            if (FirstArea == 0) {
                this->SetPage(9);
            } else {
                data_020ddb30->mFlags->SetRange(GameData::FLAG_SWITCHES, 3, false);
                GameData *game     = data_020ddb30;
                Multiplayer *multi = Multiplayer::GetInstance();
                multi->CreateExchangeToken(game->GetWifiUser(), &mToken);
                this->SetPage(10);
            }
            ResetExchange(*this);
        }
    }

    template void cMultiLobby::ExchangeEnemies<0>();
    template void cMultiLobby::ExchangeEnemies<5>();

    void cMultiLobby::ExchangeTokens() {
        CheckReady<cMultiLobby, Network::PACKET_EXCHANGE_TOKEN>(*this, mLocalId);
        for (u32 i = 0; i < 3; ++i) {
            if (Multiplayer::GetInstance()->IsConnected(i) && !(mReceived & (1 << i))) {
                if (i == mLocalId) {
                    mReceived |= 1 << i;
                } else {
                    u32 offset = Network::GetInstance()->FindPacket(i, Network::PACKET_EXCHANGE_TOKEN, NULL);
                    if (offset) {
                        DWCFriendData token = Network::GetInstance()->ReadExchangeToken(offset);
                        if (IsLocal()) {
                            data_020ddb30->UpdateFriend(&token, 1, data_020ddb30->GetUnit(16 + i)->mName);
                        } else if (IsWifi()) {
                            data_020ddb30->UpdateFriendName(&token, data_020ddb30->GetUnit(16 + i)->mName);
                        }
                        mReceived |= 1 << i;
                    }
                }
            }
        }
        Network::GetInstance()->SendExchangeToken(mLocalId, mToken, mReceived == mPlayers);
        if (mDelay < WAITING && mDelay < OS_TicksToMilliSeconds(this->Elapsed())) {
            this->StartDungeon();
        }
    }

    void cMultiLobby::ResolveVotes() {
        u32 highest = 0;
        for (u32 i = 0; i < 3; ++i) {
            if (Multiplayer::GetInstance()->IsConnected(i) && mVotes[i] != NO_VOTE && highest < mVotes[i]) {
                highest = mVotes[i];
            }
        }
        for (u32 i = 0; i < 3; ++i) {
            if (Multiplayer::GetInstance()->IsConnected(i)) {
                mVotes[i] = highest;
            }
        }
    }

    void cMultiLobby::StartDungeon() {
        u32 i;
        // The game queries the multiplayer instance once before the screen change and again after it.
        Multiplayer::GetInstance();
        EnterDungeon();
        Multiplayer *multi = Multiplayer::GetInstance();
        multi->SetMessage(NULL);
        for (i = 0; i < 3; ++i) {
            multi->SetCounter((u16) i, 0);
        }
        MenuManager::GetInstance()->mTimeLimit = 0xFFFF;
        MenuManager::GetInstance()->ResetTime();
        ResetExchange(*this);
    }
} // namespace MultiMenu
