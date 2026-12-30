#include "008_MainEffect/cMainEffect.hpp"
#include "054_FieldMenuMap/cFieldMenuMap.hpp"
#include "Character/SharedTables.hpp"
#include "Character/cAction.hpp"
#include "Effect/EffectManager.hpp"
#include "Effect/cPartikun.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/Renderer.hpp"
#include "Graphics/cTexVrm.hpp"
#include "Map/CMapScript.hpp"
#include "Map/FieldController.hpp"
#include "Map/FieldCursor.hpp"
#include "Map/cMap.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/ShortcutManager.hpp"
#include "Network/Network.hpp"
#include "Scene/cBase3DScene.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CAdvScript.hpp"
#include "Script/CFlag.hpp"
#include "Script/CommonScript.hpp"
#include "Skill/AttackManager.hpp"
#include "Skill/SkillManager.hpp"
#include "Sound/SoundManager.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/cTaskID.hpp"
#include "System/cTaskManager.hpp"

#include <stdio.h>
#include <string.h>

#pragma thumb on

class cField : public cBase3DScene {
public:
    class CharacterSize : public cDisplayDirect {
    public:
        /* 24 */

        virtual bool IsTranslucent() const;
        virtual void Draw(DisplayList *manager);
    };

    /* 1D8 */ u8 mUnk_1D8;
    /* 1D9 */ bool mDrawCollision;
    /* 1DA */ bool mDrawMap;
    /* 1DB */ u8 mUnk_1DB;
    /* 1DC */ u8 mUnk_1DC[12];
    /* 1E8 */ Scene3DSettings mSettings;
    /* 36C */ u8 mSettingsIndex;
    /* 370 */ CharacterSize mCharacterSize;
    /* 394 */ bool mDrawCharacterSize;
    /* 395 */ bool mUnk_395;
    /* 398 */ cStrTbl mNames;
    /* 3A8 */ u8 mUnk_3A8;
    /* 3A9 */ u8 mUnk_3A9;
    /* 3AC */

    cField();
    virtual ~cField();
    virtual int Init();
    virtual void InitScene();
    virtual void LoadData();
    void PositionCharacter(int index, int position);
    virtual void Update();
    void UpdateWorld();
    virtual void Draw();
    virtual int Exit();
    virtual void WaitVBlank(int count);
    void UpdateField();
    void UpdateCamera();
    void ApplySceneSettings(bool initialize);
    void UpdateTimers(bool multiplayer);
    void UpdateNetwork(bool local, bool wifi);
    void ReloadMap();
    void ChangeMap();
};

static inline bool IsLocal() {
    bool active = false;
    if (Multiplayer::GetInstance()) {
        active = Multiplayer::GetInstance()->mMode == Multiplayer::MODE_LOCAL;
    }
    return active;
}

static inline bool IsWifi() {
    bool active = false;
    if (Multiplayer::GetInstance()) {
        active = Multiplayer::GetInstance()->mMode == Multiplayer::MODE_WIFI;
    }
    return active;
}

static inline u16 GetLocalId() {
    u16 id = 0;
    if (Multiplayer::GetInstance()) {
        id = Multiplayer::GetInstance()->GetLocalId();
    }
    return id;
}

cField::cField() {
    cTexPixVrmMngr::GetInstance();
    cTexPltVrmMngr::GetInstance();
    Renderer::GetInstance();
    mUnk_3A8                                    = 0;
    mUnk_1D8                                    = 0;
    mDrawCollision                              = false;
    mDrawMap                                    = true;
    mDrawCharacterSize                          = false;
    mSettingsIndex                              = 0;
    mUnk_395                                    = false;
    mUnk_3A9                                    = 0;
    MenuManager::GetInstance()->mButtonsEnabled = true;
    bool active                                 = Multiplayer::IsActive();
    bool local                                  = IsLocal();
    u16 id                                      = 0;
    if (Multiplayer::GetInstance()) {
        id = Multiplayer::GetInstance()->GetLocalId();
    }
    Multiplayer *receiver = Multiplayer::GetInstance();
    Multiplayer *sender   = Multiplayer::GetInstance();
    Network::GetInstance()->Init(!active, local, id, sender->GetSendBuffer(), receiver->GetReceiveBuffer(0));
    CMapScript::GetInstance();
    GetGameData()->mMode = 7;
}

cField::~cField() {
    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 5 || MenuManager::GetInstance()->mKeepSubMenu) {
        MenuManager::GetInstance()->ReleaseMenus(false, true);
    } else {
        if (MenuManager::GetInstance()->GetMainMenu()->mNextMenuId == 37) {
            GXS_SetMasterBrightness(-16);
            GX_SetMasterBrightness(-16);
        }
        MenuManager::GetInstance()->ReleaseMenus(true, true);
    }
    s32 mode = GetGameData()->mMode;
    if (mode != 6 && mode != 9 && mode != 10 && mode != 11 && mode != 8) {
        cMap::GetInstance()->Unload(true);
        SkillManager::GetInstance()->StopAll();
        EffectManager::GetInstance()->RemoveAllEffects();
        gCharacterManager->StorePartyMember(0);
        gCharacterManager->StorePartyMember(1);
        gCharacterManager->StorePartyMember(2);
        gCharacterManager->DeleteAllCharacters();
        AttackManager::GetInstance()->Clear();
        FieldCursor::GetInstance()->Reset();
        MenuManager::GetInstance()->UnloadMenus();
        CMapScript::GetInstance()->DestroyInstance();
        Renderer::GetInstance()->DestroyInstance();
        cTexPixVrmMngr::GetInstance()->DestroyInstance();
        cTexPltVrmMngr::GetInstance()->DestroyInstance();
        GetGameData()->mFieldLoaded = 0;
    } else {
        cMap::GetInstance()->Unload(false);
    }
}

int cField::Init() {
    this->MakeCurrent();
    GetGameData()->UpdateOverlayHeap();
    if ((MenuManager::GetInstance()->GetSubMenu() && MenuManager::GetInstance()->GetSubMenu()->mMenuId == 5 &&
         MenuManager::GetInstance()->GetMainMenu()->mMenuId == 24) ||
        MenuManager::GetInstance()->mKeepSubMenu) {
        GX_ResetBankForTex();
        GX_ResetBankForTexPltt();
        GX_ResetBankForBG();
        GX_ResetBankForOBJ();
        GX_ResetBankForBGExtPltt();
        GX_ResetBankForSubBGExtPltt();
        GX_SetBankForBG(GX_VRAM_BG_64_E);
        GX_SetBankForOBJ(GX_VRAM_OBJ_16_G);
        GX_SetBankForTex(GX_VRAM_TEX_0123_ABCD);
        GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_0_F);
        this->SetGraphicsPower();
        GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
        this->SetGraphicsMode();
        this->InitScene();
        this->LoadData();
    } else {
        MenuManager::GetInstance()->InitVram(GX_VRAM_BG_64_E, GX_VRAM_OBJ_16_G, GX_VRAM_SUB_BG_32_H, GX_VRAM_SUB_OBJ_16_I);
        this->InitGraphics();
        this->InitScene();
        this->LoadData();
    }
    if (!MenuManager::GetInstance()->GetSubMenu() || MenuManager::GetInstance()->mPreviousMainMenuId != 11) {
        FieldCursor::GetInstance()->Init();
    }
    gFieldController->ReceivePackets();
    gFieldController->ReceiveSpawns();
    BOOL running = CAdvManager::GetInstance()->mScript->IsRunning() ? TRUE : FALSE;
    if (!running) {
        cTaskManager::GetInstance()->mHalfFrameRate = true;
    } else {
        cTaskManager::GetInstance()->mHalfFrameRate = false;
    }
    if (MenuManager::GetInstance()->mKeepSubMenu) {
        MenuManager::GetInstance()->mKeepSubMenu = false;
    }
    return 0;
}

static const u32 sTextureBlocks[] = {64, 64};
static const u32 sTextureSizes[]  = {0, 1};
static const u32 sPaletteSizes[]  = {0};

void cField::InitScene() {
    cBase3DScene::InitScene();
    if (!GetGameData()->mFieldLoaded) {
        this->InitTextureHeaps(1, sTextureSizes, sTextureBlocks);
        this->InitPaletteHeaps(1, sPaletteSizes, sTextureBlocks + 1);
        this->SetTextureHeap(0);
        GetGameData()->InitCamera(GetGameData()->mCamera.mDistance, false);
        Renderer::GetInstance()->SetPolygonRange(2, 62);
        gFieldController->InitTransfers();
    }
}

static inline void LoadMap(bool loadScript) {
    const GameData &game = *GetGameData();
    u8 number            = game.mMapNo;
    s8 type              = game.mMapType;
    cMap *map            = cMap::GetInstance();
    map->Load(type, number, loadScript);
}

void cField::LoadData() {
    if (!GetGameData()->mFieldLoaded) {
        gFieldController->SetUnitSlot(GetLocalId());
        gFieldController->ResetOffset();
        cCharacterManager *characters = gCharacterManager;
        if (!GetGameData()->mMultiplayerMode) {
            characters->AddPartyMember(0, 0, true);
            characters->AddPartyMember(GetGameData()->mPartyIds[1], 1, true);
            characters->AddPartyMember(GetGameData()->mPartyIds[2], 2, true);
            gFieldController->GetUnit()->mManual = 1;
        } else {
            characters->CreateNetworkParty(1);
        }
        if (GetGameData()->mMapType >= GameData::MAP_GEFFEN_MENU &&
            GetGameData()->mMapType <= GameData::MAP_LIGHTHALZEN_MENU) {
            GetGameData()->mFlags->Clear(GameData::FLAG_FIELD_INTRO_SHOWN);
            u16 type = 0xff;
            u8 number;
            fx32 x, y, z;
            if (!MenuManager::GetInstance()->mContinued) {
                LuaScript lua;
                lua.Open();
                lua_settop(lua.mState, 0);
                CommonScript::GetInstance()->Register(&lua);
                int town;
                switch (GetGameData()->mMapType) {
                    case GameData::MAP_GEFFEN_MENU:
                        town = 0;
                        break;
                    case GameData::MAP_MOROCC_MENU:
                        town = 1;
                        break;
                    case GameData::MAP_PRONTERA_MENU:
                        town = 2;
                        break;
                    case GameData::MAP_JUNO_MENU:
                        town = 3;
                        break;
                    case GameData::MAP_LIGHTHALZEN_MENU:
                        town = 4;
                        break;
                }
                char file[64];
                sprintf(file, "/script/town_menu/town_event_0%d.lbn", town);
                lua.RunFile(file);
                type   = lua.GetIntField("%s%s", "TownEventTbl", "MapType");
                number = lua.GetIntField("%s%s", "TownEventTbl", "MapNo");
                x      = lua.GetFixedField("%s%s", "TownEventTbl", "PosX");
                y      = lua.GetFixedField("%s%s", "TownEventTbl", "PosY");
                z      = lua.GetFixedField("%s%s", "TownEventTbl", "PosZ");
                lua.Close();
            }
            if (type != 0xff) {
                GetGameData()->mMapType = type;
                GetGameData()->mMapNo   = number;
                GetGameData()->mPosNo   = 0;
                cVecFx32 pos;
                pos.x = x;
                pos.y = y;
                pos.z = z;
                for (u8 i = 0; i < 3; ++i) {
                    cCharacter *character = gCharacterManager->GetCharacter(i);
                    if (character) {
                        character->SetPosition(pos);
                    }
                }
                GetGameData()->SavePartyPositions();
                MenuManager::GetInstance()->mHasEventPosition = 1;
            } else {
                char file[64];
                sprintf(file, "/script/dat/maptype%02d.lbn", (u8) GetGameData()->mMapType);
                CMapScript::GetInstance()->LoadType(file);
                MenuManager::GetInstance()->LoadMessages();
                MenuManager::GetInstance()->LoadMenu(true, 8);
                MenuManager::GetInstance()->LoadMenu(false, 39);
                gFieldController->SetMode(FieldController::MODE_MENU);
                GetGameData()->mMode = 6;
                return;
            }
        }
        this->ReloadMap();
        if (gMapCategories[(u8) GetGameData()->mMapType] == GameData::CATEGORY_JOB_GUILD) {
            int value = CMapScript::GetInstance()->mMapPoint;
            u8 type   = GetGameData()->mMapType;
            switch (MenuManager::GetInstance()->mShopTown) {
                case 0:
                    type = 0;
                    break;
                case 1:
                    type = 1;
                    break;
                case 2:
                    type = 2;
                    break;
                case 3:
                    type = 3;
                    break;
                case 4:
                    type = 4;
                    break;
                case -1:
                    type = 2;
                    break;
            }
            char file[64];
            sprintf(file, "/script/dat/maptype%02d.lbn", type);
            CMapScript::GetInstance()->LoadType(file);
            CMapScript::GetInstance()->mMapPoint = value;
        }
        if (MenuManager::GetInstance()->mHasEventPosition) {
            MenuManager::GetInstance()->mHasEventPosition = 0;
            GetGameData()->mPosNo                         = -1;
        }
        for (int i = 0; i < 3; ++i) {
            if (GetGameData()->mPartyIds[(u8) i] != -1) {
                this->PositionCharacter(i, GetGameData()->mPosNo);
            }
        }
        gCharacterManager->DeleteEnemies();
        gCharacterManager->DeleteNpcs();
        CMapScript::GetInstance()->SpawnEnemies();
        CMapScript::GetInstance()->LoadNpcs();
        cCharacter *camera = GetGameData()->GetCameraCharacter();
        cVecFx32 target;
        target.Set(camera->GetPosition() + gFieldController->mOffset.mValue);
        GetGameData()->mCamera.mTarget.Set(target);
        MenuManager::GetInstance()->LoadFieldMenus(true, true);
        MenuManager::GetInstance()->InitMenus();
        GetGameData()->mFieldLoaded = 1;
    } else {
        GetGameData()->UpdateOverlayHeap();
        LoadMap(false);
        if (MenuManager::GetInstance()->GetPreviousMode() == 1 || MenuManager::GetInstance()->mKeepSubMenu) {
            MenuManager::GetInstance()->LoadFieldMenus(false, true);
            MenuManager::GetInstance()->InitMenu(false);
        } else {
            MenuManager::GetInstance()->LoadFieldMenus(true, true);
            MenuManager::GetInstance()->InitMenus();
        }
        if (!CAdvManager::GetInstance()->mScript->IsRunning() || MenuManager::GetInstance()->GetPreviousMode() == 1) {
            // Original bug: this checks map type 6 twice.
            if (GetGameData()->mMapType == GameData::MAP_GUILD_1 || GetGameData()->mMapType == GameData::MAP_GUILD_2 ||
                GetGameData()->mMapType == GameData::MAP_GUILD_2) {
                gCharacterManager->DeleteNpcs();
                CMapScript::GetInstance()->LoadNpcs();
            }
        }
    }
    MenuManager::GetInstance()->ClearButtons();
    this->ApplySceneSettings(true);
}

void cField::PositionCharacter(int index, int position) {
    cVecFx32 pos, target;
    cCharacter *character = gCharacterManager->GetCharacter(index);
    pos.Set(position == -1 ? GetGameData()->mPartyPositions[index] : CMapScript::GetInstance()->mPositions[position]);
    character->SetPosition(pos);
    target.Set(character->GetPosition() + gFieldController->mOffset.mValue);
    GetGameData()->mCamera.mTarget.Set(target);
}

static inline void PlayFieldBgm(GameData *game) {
    int bgm = game->mFieldBgm;
    if (bgm != -1) {
        if (bgm != gSoundManager->GetBgmId(0)) {
            gSoundManager->PlayBgm(bgm, false);
        }
    } else {
        gSoundManager->StopBgm(0);
    }
}

static inline void PrepareMenu(int mode) {
    MenuManager::GetInstance()->ClearButtons();
    MenuManager::GetInstance()->SetButtonState(0, 1, 0);
    MenuManager::GetInstance()->mTransition = 8;
    MenuManager::GetInstance()->SetGuildPage(0);
    MenuManager::GetInstance()->SetMode(mode);
}

void cField::Update() {
    switch (GetGameData()->mMode) {
        case 3:
            this->UpdateField();
            break;
        case 4:
            this->ChangeMap();
            break;
        case 6:
            cTaskID::GetInstance()->mNext = 3;
            mRunning                      = 0;
            break;
        case 5:
            cTaskID::GetInstance()->mNext = 4;
            mRunning                      = 0;
            break;
        case 14:
            cTaskID::GetInstance()->mNext = 7;
            mRunning                      = 0;
            break;
        case 7: {
            char *script = GetGameData()->mScript;
            if (script[0]) {
                CAdvManager::GetInstance()->mScript->Start(script);
                memset(GetGameData()->mScript, 0, sizeof(GetGameData()->mScript));
            } else if (!CAdvManager::GetInstance()->mScript->IsRunning()) {
                if (MenuManager::GetInstance()->mPreviousMainMenuId == 24 || MenuManager::GetInstance()->mKeepSubMenu) {
                    FadeManager::GetInstance()->FadeIn(true, false, 8);
                } else {
                    FadeManager::GetInstance()->FadeIn(true, true, 8);
                }
            }
            GetGameData()->mMode                              = 3;
            MenuManager::GetInstance()->GetSubMenu()->mState  = 5;
            MenuManager::GetInstance()->GetMainMenu()->mState = 5;
            PlayFieldBgm(GetGameData());
            break;
        }
        case 8:
            cTaskID::GetInstance()->mNext = 5;
            mRunning                      = 0;
            break;
        case 9:
            PrepareMenu(1);
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 24;
            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
            gFieldController->SetMode(FieldController::MODE_MENU);
            cTaskID::GetInstance()->mNext = 3;
            FadeManager::GetInstance()->FadeOut(true, false, 0, 8);
            mRunning = 0;
            break;
        case 10:
        case 15:
            PrepareMenu(27);
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 1;
            MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 28;
            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
            gFieldController->SetMode(FieldController::MODE_MENU);
            cTaskID::GetInstance()->mNext = 3;
            if (GetGameData()->mMode == 10) {
                FadeManager::GetInstance()->FadeOut(true, true, 0, 8);
            } else {
                FadeManager::GetInstance()->FadeOut(true, true, 1, 1);
            }
            mRunning = 0;
            break;
        case 11:
            PrepareMenu(14);
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 5;
            MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 23;
            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
            gFieldController->SetMode(FieldController::MODE_MENU);
            cTaskID::GetInstance()->mNext = 3;
            FadeManager::GetInstance()->FadeOut(true, true, 0, 1);
            mRunning = 0;
            break;
    }
    this->UpdateCamera();
    cTaskManager::GetInstance()->mTaskUpdated = 1;
}

void cField::UpdateWorld() {
    this->UpdateTimers(Multiplayer::IsActive());
    bool local = IsLocal();
    bool wifi  = IsWifi();
    this->UpdateNetwork(local, wifi);
    int count   = cTaskManager::GetInstance()->mHalfFrameRate ? 2 : 1;
    bool fading = FadeManager::GetInstance()->mFading;
    gFieldController->GetUnit();
    for (int i = 0; i < count; ++i) {
        cMap::GetInstance()->Update(FX32_ONE);
        EffectManager::GetInstance()->Update(FX32_ONE);
        AttackManager::GetInstance()->Update(FX32_ONE);
        SkillManager::GetInstance()->UpdateHits();
        if (!gFieldController->mPaused) {
            if (!fading || CAdvManager::GetInstance()->mScript->IsRunning()) {
                if (i == 0) {
                    gFieldController->Update(FX32_ONE);
                }
                SkillManager::GetInstance()->CheckTraps();
                gCharacterManager->CheckAttacks();
                gCharacterManager->UpdateEvents(FX32_ONE);
                if (i == 0) {
                    gFieldController->ReceivePackets();
                }
            }
            gCharacterManager->Update(FX32_ONE);
            if (i == 0) {
                gFieldController->ReceiveSpawns();
            }
        }
        SkillManager::GetInstance()->Update();
    }
    if (cTaskID::GetInstance()->mNext != 2) {
        gFieldController->SetMode(FieldController::MODE_MENU);
        mRunning = 0;
    }
    gCharacterManager->MoveCharacters(count << FX32_SHIFT);
    ShortcutManager::GetInstance()->Update();
    if (GetGameData()->mMode != 6) {
        gFieldController->CheckAreas();
    }
    gFieldController->UpdateDungeonSync();
    MenuManager::GetInstance()->Update(FX32_ONE);
    GetGameData()->UpdateCameraDistance();
}

void cField::Draw() {
    if (!gFieldController->mHideWorld) {
        gCharacterManager->DrawShadows();
        if (mDrawCollision) {
            cMap::GetInstance()->DrawCollision();
        }
        if (mDrawMap) {
            cMap::GetInstance()->Draw();
        }
        gCharacterManager->Draw();
        if (mDrawCharacterSize) {
            Renderer::GetInstance()->Add(&mCharacterSize);
            AttackManager::GetInstance();
        }
        EffectManager::GetInstance()->Draw();
        SkillManager::GetInstance()->Draw();
        Renderer::GetInstance()->Draw();
    } else {
        for (int i = 0; i < 3; ++i) {
            cCharacter *character = gCharacterManager->GetCharacter(i + 29);
            if (character) {
                character->Draw();
            }
        }
        Renderer::GetInstance()->Draw();
    }
    MenuManager::GetInstance()->Draw();
}

int cField::Exit() {
    cTaskManager::GetInstance()->mHalfFrameRate = false;
    int mode                                    = GetGameData()->mMode;
    if (mode != 6 && mode != 8 && mode != 14 && mode != 9 && mode != 10 && mode != 11) {
        gSoundManager->StopBgm(15);
        if (mode == 15) {
            GetGameData()->mMode = 10;
        }
    }
    if (!CAdvManager::GetInstance()->mScript->IsRunning() && GetGameData()->mMode != 9 &&
        !MenuManager::GetInstance()->mKeepSubMenu && GetGameData()->mMode != 14) {
        FadeManager::GetInstance()->FadeOut(true, true, 0, 8);
    }
    return 0;
}

bool cField::CharacterSize::IsTranslucent() const {
    return true;
}

void cField::CharacterSize::Draw(DisplayList *manager) {
    G3_PushMtx();
    G3_LoadMtx43(NNS_G3dGlbGetCameraMtx());
    for (int i = 0; i < 32; ++i) {
        cCharacter *character = gCharacterManager->GetCharacter(i);
        if (character) {
            Cylinder cylinder = character->GetCylinder();
            G3_PushMtx();
            G3_TexImageParam(GX_TEXFMT_NONE, GX_TEXGEN_NONE, GX_TEXSIZE_S8, GX_TEXSIZE_T8, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE,
                             GX_TEXPLTTCOLOR0_TRNS, 0);
            G3_PolygonAttr(GX_LIGHTMASK_0, GX_POLYGONMODE_MODULATE, GX_CULL_BACK, 2, 15, GX_POLYGON_ATTR_MISC_NONE);
            cylinder.Draw(GX_RGB(15, 15, 31), true);
            G3_PopMtx(1);
            G3_PushMtx();
            G3_PolygonAttr(GX_LIGHTMASK_0, GX_POLYGONMODE_MODULATE, GX_CULL_BACK, 2, 0, GX_POLYGON_ATTR_MISC_NONE);
            cylinder.Draw(GX_RGB(10, 10, 24), true);
            G3_PopMtx(1);
        }
    }
    G3_PopMtx(1);
}

void cField::WaitVBlank(int count) {
    NNS_G2dUpdateCellTransferStateManager();
    cTaskManager::GetInstance()->SwapBuffersAndWaitVBlank();
    Network::GetInstance()->FillSendBuffer();
    if (Multiplayer::GetInstance()) {
        Multiplayer::GetInstance()->StepSharing();
    }
    NNS_GfdDoVramTransfer();
    GX_BeginLoadTex();
    GX_BeginLoadTexPltt();
    gCharacterManager->UploadTextures(0);
    EffectManager::GetInstance()->UploadTextures(false);
    cModelResourceManager::UploadAllTextures(false);
    cPartikun::UploadTextures(false);
    GX_EndLoadTex();
    GX_EndLoadTexPltt();
    cModelResourceManager::ClearAllPending(true);
    cPartikun::ClearPending(true);
    if (Multiplayer::GetInstance()) {
        Multiplayer::GetInstance()->SendWifi();
    }
    MenuManager::GetInstance()->VBlank(count);
}

void cField::UpdateField() {
    this->UpdateWorld();
    cVecFx32 position;
    u8 slot               = GetGameData()->mCamera.mUnit;
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    if (!character) {
        cCharacterManager &manager = *gCharacterManager;
        character                  = manager.GetCharacter(0);
    }
    if (character) {
        position.Set(character->GetPosition());
    } else {
        position.Set(0, 0, 0);
    }
    cVecFx32 target;
    target.Set(position + gFieldController->mOffset.mValue);
    CMapScript::GetInstance()->ClampCamera(target);
    GetGameData()->mCamera.mTarget.Set(target);
    CMapScript::GetInstance()->UpdateAreaEffects(target);
    CMapScript::GetInstance()->UpdateEffects(target);
}

void cField::UpdateCamera() {
    Renderer *renderer = Renderer::GetInstance();
    cVecFx32 position;
    switch (GetGameData()->mCamera.mMode) {
        case 0:
            position.Set(GetGameData()->mCamera.mTarget);
            break;
        case 1:
            position.Set(GetGameData()->mCamera.mPosition);
            break;
    }
    position.Add(GetGameData()->mCamera.mShake);
    renderer->LookAtScene(position);
}

void cField::ApplySceneSettings(bool initialize) {
    mSettings = gScene3DSettings[mSettingsIndex];
    this->ApplySettings(&mSettings);
    this->UpdateCamera();
}

void cField::UpdateTimers(bool multiplayer) {
    u32 j;
    u16 id;
    Network *network = Network::GetInstance();
    if (CAdvManager::GetInstance()->mScript->IsRunning()) {
        return;
    }
    if (multiplayer && !network->WasSent()) {
        Multiplayer *multi            = Multiplayer::GetInstance();
        GameData *game                = GetGameData();
        cCharacterManager *characters = gCharacterManager;
        MenuManager::GetInstance();
        int alive = 0;
        for (int i = 0; i < 3; ++i) {
            cCharacter *character = characters->GetCharacter(i);
            if (!character) {
                continue;
            }
            if (character->IsDead() == false && character->mStats.GetHp()) {
                ++alive;
                break;
            }
        }
        if (!alive) {
            multi->StartTimer(0);
        }
        if (!multi->IsTimerActive(0)) {
            for (j = 0; j < 3; ++j) {
                if (j == GetLocalId()) {
                    continue;
                }
                u32 packet = network->FindPacket(j, Network::PACKET_GAME_OVER_TIME_LEFT, NULL);
                if (packet) {
                    multi->SetTimer(0, network->ReadGameOverTimeLeft(packet));
                }
            }
        }
        if (multi->IsTimerActive(0)) {
            id = GetLocalId();
            network->SendGameOverTimeLeft(id, multi->GetTimeLeft(0));
            if (multi->CheckTimeout(0)) {
                CAdvManager::GetInstance()->mScript->Start("/script/event/multi_gameover.lbn");
            }
        } else if (game->mFloor && game->mFloor % 5 == 0 && !GetGameData()->GetDungeonSyncPhase()) {
            if (GetGameData()->mEnemies[4][0] == -1) {
                multi->StartTimer(1);
            }
            if (multi->CheckTimeout(1)) {
                CAdvManager::GetInstance()->mScript->Start("/script/event/multi_boss.lbn");
            }
        }
    }
}

static u32 sNetworkFrame;

void cField::UpdateNetwork(bool local, bool wifi) {
    Network *network = Network::GetInstance();
    if ((!local && !wifi) || network->WasSent()) {
        return;
    }
    u32 cycle;
    u16 value;
    u16 slot;
    s32 hp;
    u16 player;
    Multiplayer *multi            = Multiplayer::GetInstance();
    GameData *game                = GetGameData();
    cCharacterManager *characters = gCharacterManager;
    MenuManager::GetInstance();
    bool dungeon = game->mMapType != GameData::MAP_TOWER_CHAT;
    multi->GetLocalId();
    s8 id     = game->mDungeonNo;
    u32 phase = sNetworkFrame % 15;
    cycle     = sNetworkFrame / 15;
    if (wifi && dungeon && phase == 0) {
        value           = game->GetMapCount();
        s8 number       = game->GetNextDungeonNo();
        s8 nextPosition = game->GetNextPosition();
        network->SendLastMapChange(multi->GetLocalId(), id, value, number, nextPosition);
    } else if (dungeon && phase == 1) {
        CFlag *flags = game->mFlags;
        u16 bits     = (flags->Test(GameData::FLAG_SWITCHES + 2) << 2) |
                   (flags->Test(GameData::FLAG_SWITCHES) | (flags->Test(GameData::FLAG_SWITCHES + 1) << 1));
        network->SendGimmickFlags(multi->GetLocalId(), id, bits);
    } else if (dungeon && phase >= 2 && phase <= 5) {
        u32 index = phase - 2;
        network->SendGimmickData(multi->GetLocalId(), id, index, game->mGimmickData[index]);
    } else if (phase == 6) {
        u16 sender = multi->GetLocalId();
        network->SendMessageCounters(sender, multi->GetCounters());
    } else if (phase >= 12 && phase < 15) {
        u16 slot              = phase - 12;
        cCharacter *character = characters->GetCharacter(slot);
        if (character) {
            player = 0;
            if (Multiplayer::GetInstance()) {
                player = Multiplayer::GetInstance()->GetLocalId();
            }
            if (slot == player) {
                if (!(cycle & 1)) {
                    u16 sender = multi->GetLocalId();
                    network->SendHpSp(sender, id, slot, character->mStats.GetHp(), character->mStats.mBase.mSp);
                // Original bug: with OR instead of AND, every movement state qualifies.
                } else if (character->mEventMoveState != 1 || character->mEventMoveState != 7) {
                    cVecFx32 position = character->GetPosition();
                    network->SendPosition(multi->GetLocalId(), id, slot, position);
                }
            }
        }
    } else if (phase >= 7 && phase < 12 && GetLocalId() == 0) {
        slot                  = phase - 4;
        cCharacter *character = characters->GetCharacter(slot);
        hp                    = -1;
        s32 sp                = 0;
        cVecFx32 position(0, 0, 0);
        if (character) {
            if (character->mStats.GetHp() > 0) {
                hp = character->mStats.GetHp();
            }
            sp       = character->mStats.mBase.mSp;
            position = character->GetPosition();
        }
        if (!(cycle & 1)) {
            network->SendHpSp(multi->GetLocalId(), id, slot, hp, sp);
        } else {
            network->SendPosition(multi->GetLocalId(), id, slot, position);
        }
    }
    if (sNetworkFrame % 5 == 0) {
        MultiplayerEvent *event = Multiplayer::GetInstance()->GetLastEvent();
        if (event) {
            network->SendEvent(event->sequence, event->source, event->target, event->type, event->flags, event->amount,
                               event->direction, event->distance, event->condition, event->duration, event->hp, event->sp);
        }
        MultiplayerAction *action = Multiplayer::GetInstance()->GetLastAction();
        if (action) {
            switch (action->type) {
                case 0:
                    network->SendTargetSkill(action->sequence, action->caster, true, action->skill, action->level,
                                             action->tier, action->target, action->charge);
                    break;
                case 1:
                    network->SendPositionSkill(action->sequence, action->caster, true, action->skill, action->level,
                                               action->tier, action->positions[0], action->charge);
                    break;
                case 2:
                    network->SendPointsSkill(action->sequence, action->caster, true, action->skill, action->level,
                                             action->tier, action->count, action->positions);
                    break;
                case 3:
                    network->SendLineSkill(action->sequence, action->caster, true, action->skill, action->level, action->tier,
                                           action->positions[0], action->positions[1], action->positions[2]);
                    break;
                case 4:
                    network->SendCircleSkill(action->sequence, action->caster, true, action->skill, action->level,
                                             action->tier, action->positions[0], action->radius);
                    break;
            }
        }
    }
    ++sNetworkFrame;
}

void cField::ReloadMap() {
    cMap::GetInstance()->Unload(true);
    GetGameData()->UpdateOverlayHeap();
    LoadMap(true);
}

static inline VecFx32 GetFieldPosition(FieldController *field) {
    return field->mPosition;
}

static inline void SetFieldPosition(FieldController *field, VecFx32 position) {
    field->mPosition.Set(position);
}

void cField::ChangeMap() {
    if (FadeManager::GetInstance()->mFading) {
        return;
    }
    u8 previous;
    int leader;
    GameData &game                = *gGameData;
    FieldController *field        = gFieldController;
    cCharacterManager *characters = gCharacterManager;
    u8 oldCategory                = gMapCategories[field->mPreviousMapType];
    u8 category                   = gMapCategories[(u8) game.mMapType];
    if (MenuManager::GetInstance()->GetMainMenu()->mMenuId == 10 &&
        static_cast<cMainEffect *>(MenuManager::GetInstance()->GetMainMenu())->mTacticsWindow) {
        static_cast<cMainEffect *>(MenuManager::GetInstance()->GetMainMenu())->CloseTacticsWindow();
    }
    if (MenuManager::GetInstance()->mActiveSkill != -1) {
        MenuManager::GetInstance()->CancelShortcutSkill(1);
    }
    SkillManager::GetInstance()->StopAll();
    AttackManager::GetInstance()->Clear();
    EffectManager::GetInstance()->RemoveTransientEffects();
    characters->DeleteNpcs();
    characters->DeleteEnemies();
    if (oldCategory != category) {
        characters->StorePartyMember(0);
        characters->StorePartyMember(1);
        characters->StorePartyMember(2);
        previous = MenuManager::GetInstance()->mTownIcons;
    }
    this->ReloadMap();
    FieldCursor::GetInstance()->Reset();
    CMapScript::GetInstance()->LoadNpcs();
    if (GetLocalId() == 0) {
        CMapScript::GetInstance()->SpawnEnemies();
    }
    if (oldCategory != category) {
        characters->AddPartyMember(game.mPartyIds[0], 0, true);
        characters->AddPartyMember(game.mPartyIds[1], 1, true);
        characters->AddPartyMember(game.mPartyIds[2], 2, true);
        if (previous != MenuManager::GetInstance()->mTownIcons && MenuManager::GetInstance()->GetSubMenu()->mMenuId == 0) {
            static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())->ReloadIcons();
        }
    }
    if (field->mDefaultPosition) {
        cVecFx32 position(CMapScript::GetInstance()->mPositions[0]);
        SetFieldPosition(field, position);
        field->mDefaultPosition = false;
    }
    game.UpdateDay();
    if (MenuManager::GetInstance()->GetMainMenu()->mMenuId == 10 &&
        static_cast<cMainEffect *>(MenuManager::GetInstance()->GetMainMenu())->mGameOver) {
        if (MenuManager::GetInstance()->mContinued) {
            MenuManager::GetInstance()->mContinued = 0;
            GetGameData()->mFlags->Set(GameData::FLAG_RETURN_TO_TOWN_MENU);
            LuaScript lua;
            lua.Open();
            lua_settop(lua.mState, 0);
            CommonScript::GetInstance()->Register(&lua);
            lua.RunFile("/script/town_menu/game_over.lbn");
            lua.Close();
        }
        game.mFlags->Clear(GameData::FLAG_CONTINUING);
        cVecFx32 position(CMapScript::GetInstance()->mPositions[0]);
        SetFieldPosition(field, position);
        static_cast<cMainEffect *>(MenuManager::GetInstance()->GetMainMenu())->HideGameOver();
        field->RestoreParty();
        characters->StorePartyMember(0);
        characters->StorePartyMember(1);
        characters->StorePartyMember(2);
        characters->AddPartyMember(game.mPartyIds[0], 0, true);
        characters->AddPartyMember(game.mPartyIds[1], 1, true);
        characters->AddPartyMember(game.mPartyIds[2], 2, true);
    }
    {
        cVecFx32 position(GetFieldPosition(field));
        leader = 0;
        for (int i = 0; i < 3; i++) {
            cAction *character = static_cast<cAction *>(characters->GetCharacter(i));
            if (character) {
                character->SetPosition(position);
                int type = character->GetAppearance().mUnitId;
                if (type >= 1 && type <= 15) {
                    character->PlaceBehind(leader);
                }
                if (Multiplayer::IsActive()) {
                    if (character->mStats.mSettings.mBits.mDead) {
                        character->Revive(1, true);
                    } else {
                        character->Stand();
                    }
                }
                leader = i;
            }
        }
        if (GetGameData()->mFlags->Test(GameData::FLAG_FLY_WING_USED)) {
            GetGameData()->mFlags->Clear(GameData::FLAG_FLY_WING_USED);
            {
                cCharacter *character = gCharacterManager->GetCharacter(1);
                if (character) {
                    cVecFx32 pos;
                    pos = position;
                    pos.x -= FX32_CONST(0.15);
                    pos.z -= FX32_CONST(0.15);
                    character->SetPosition(pos);
                    character->SetDirection(0x2000);
                }
            }
            {
                cCharacter *character = gCharacterManager->GetCharacter(2);
                if (character) {
                    cVecFx32 pos;
                    pos = position;
                    pos.x += FX32_CONST(0.15);
                    pos.z -= FX32_CONST(0.15);
                    character->SetPosition(pos);
                    character->SetDirection(0xE000);
                }
            }
        }
    }
    {
        cVecFx32 target;
        u16 id = 0;
        if (Multiplayer::GetInstance()) {
            id = Multiplayer::GetInstance()->GetLocalId();
        }
        const cVecFx32 &offset = field->mOffset.mValue;
        cCharacter *camera     = characters->GetCharacter(id);
        target.Set(camera->GetPosition() + offset);
        CMapScript::GetInstance()->ClampCamera(target);
        game.mCamera.mTarget.Set(target);
        this->UpdateCamera();
        if (strlen(game.mScript)) {
            CAdvManager::GetInstance()->mScript->Start(game.mScript);
            memset(game.mScript, 0, sizeof(game.mScript));
        } else if (!CAdvManager::GetInstance()->mScript->IsRunning()) {
            bool sub = MenuManager::GetInstance()->mFadeSubScreen;
            FadeManager::GetInstance()->FadeIn(true, sub, 8);
        }
        PlayFieldBgm(&game);
        s8 type = game.mMapType;
        if (type >= GameData::MAP_TOWER_LOW && type <= GameData::MAP_TOWER_HIGH) {
            cFieldMenuMap *map = static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu());
            memset(map->mMessages, 0, sizeof(map->mMessages));
            map->mFirstMessage = 0;
            map->mMessageCount = 0;
            map->mRedraw       = true;
            s8 gimmick         = game.mGimmick;
            if (gimmick > 0 && gimmick < 8) {
                if (!game.IsGimmickCleared()) {
                    static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())->ShowMessage(20, NULL, 0);
                    static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())->ShowMessage(21, NULL, 0);
                }
            } else {
                static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())->ShowMessage(21, NULL, 0);
            }
        }
    }
    game.IncrementMapCount();
    game.mMode         = 3;
    game.mChangingTask = false;
    game.mExitRequest  = 0;
}

void CreateField() {
    cTaskManager::GetInstance()->mNextTask = new(0, NULL, 0) cField();
}
