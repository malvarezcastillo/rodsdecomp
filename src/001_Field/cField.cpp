#include "008_MainEffect/cMainEffect.hpp"
#include "054_FieldMenuMap/cFieldMenuMap.hpp"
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

extern u8 gMapCategories[];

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
    virtual int vfunc_10();
    virtual void vfunc_50();
    virtual void vfunc_54();
    void PositionCharacter(int index, int position);
    virtual void vfunc_14();
    void Update();
    virtual void vfunc_18();
    virtual int vfunc_1C();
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
        active = Multiplayer::GetInstance()->mMode == 1;
    }
    return active;
}

static inline bool IsWifi() {
    bool active = false;
    if (Multiplayer::GetInstance()) {
        active = Multiplayer::GetInstance()->mMode == 2;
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
    mUnk_3A8                              = 0;
    mUnk_1D8                              = 0;
    mDrawCollision                        = false;
    mDrawMap                              = true;
    mDrawCharacterSize                    = false;
    mSettingsIndex                        = 0;
    mUnk_395                              = false;
    mUnk_3A9                              = 0;
    MenuManager::GetInstance()->mUnk_1013 = true;
    bool active                           = Multiplayer::IsActive();
    bool local                            = IsLocal();
    u16 id                                = 0;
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
    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 5 || MenuManager::GetInstance()->mUnk_ED8) {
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
        SkillManager::GetInstance()->func_020998b4();
        EffectManager::GetInstance()->RemoveAllEffects();
        data_020ddb08->func_020559a4(0);
        data_020ddb08->func_020559a4(1);
        data_020ddb08->func_020559a4(2);
        data_020ddb08->DeleteAllCharacters();
        AttackManager::GetInstance()->Clear();
        FieldCursor::GetInstance()->Reset();
        MenuManager::GetInstance()->UnloadMenus();
        CMapScript::GetInstance()->DestroyInstance();
        Renderer::GetInstance()->DestroyInstance();
        cTexPixVrmMngr::GetInstance()->DestroyInstance();
        cTexPltVrmMngr::GetInstance()->DestroyInstance();
        GetGameData()->mUnk_18 = 0;
    } else {
        cMap::GetInstance()->Unload(false);
    }
}

int cField::vfunc_10() {
    this->MakeCurrent();
    GetGameData()->func_02075520();
    if ((MenuManager::GetInstance()->GetSubMenu() && MenuManager::GetInstance()->GetSubMenu()->mMenuId == 5 &&
         MenuManager::GetInstance()->GetMainMenu()->mMenuId == 24) ||
        MenuManager::GetInstance()->mUnk_ED8) {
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
        this->vfunc_50();
        this->vfunc_54();
    } else {
        MenuManager::GetInstance()->InitVram(GX_VRAM_BG_64_E, GX_VRAM_OBJ_16_G, GX_VRAM_SUB_BG_32_H, GX_VRAM_SUB_OBJ_16_I);
        this->InitGraphics();
        this->vfunc_50();
        this->vfunc_54();
    }
    if (!MenuManager::GetInstance()->GetSubMenu() || MenuManager::GetInstance()->mPreviousMainMenuId != 11) {
        FieldCursor::GetInstance()->Init();
    }
    data_020ddbbc->func_02077238();
    data_020ddbbc->func_020782e8();
    BOOL running = CAdvManager::GetInstance()->mScript->IsRunning() ? TRUE : FALSE;
    if (!running) {
        cTaskManager::GetInstance()->mUnk_FA = true;
    } else {
        cTaskManager::GetInstance()->mUnk_FA = false;
    }
    if (MenuManager::GetInstance()->mUnk_ED8) {
        MenuManager::GetInstance()->mUnk_ED8 = false;
    }
    return 0;
}

static const u32 sTextureBlocks[] = {64, 64};
static const u32 sTextureSizes[]  = {0, 1};
static const u32 sPaletteSizes[]  = {0};

void cField::vfunc_50() {
    cBase3DScene::vfunc_50();
    if (!GetGameData()->mUnk_18) {
        this->InitTextureHeaps(1, sTextureSizes, sTextureBlocks);
        this->InitPaletteHeaps(1, sPaletteSizes, sTextureBlocks + 1);
        this->SetTextureHeap(0);
        GetGameData()->InitCamera(GetGameData()->mCamera.mDistance, false);
        Renderer::GetInstance()->SetPolygonRange(2, 62);
        data_020ddbbc->InitTransfers();
    }
}

static inline void LoadMap(bool loadScript) {
    // Fake match: direct field accesses let the compiler defer both loads until after cMap::GetInstance.
    const volatile GameData &game = *GetGameData();
    u8 number                     = game.mMapNo;
    s8 type                       = game.mMapType;
    cMap::GetInstance()->Load(type, number, loadScript);
}

void cField::vfunc_54() {
    if (!GetGameData()->mUnk_18) {
        data_020ddbbc->func_02076bf8(GetLocalId());
        data_020ddbbc->func_02076c08();
        cCharacterManager *characters = data_020ddb08;
        if (!GetGameData()->mUnk_14) {
            characters->func_02054b28(0, 0, true);
            characters->func_02054b28(GetGameData()->mPartyIds[1], 1, true);
            characters->func_02054b28(GetGameData()->mPartyIds[2], 2, true);
            data_020ddbbc->GetUnit()->mUnk_3B0 = 1;
        } else {
            characters->func_0205540c(1);
        }
        if (GetGameData()->mMapType >= 90 && GetGameData()->mMapType <= 94) {
            GetGameData()->mFlags->Clear(87);
            u16 type = 0xff;
            u8 number;
            fx32 x, y, z;
            if (!MenuManager::GetInstance()->mUnk_EDA[1]) {
                LuaScript lua;
                lua.Open();
                lua_settop(lua.mState, 0);
                CommonScript::GetInstance()->Register(&lua);
                int town;
                switch (GetGameData()->mMapType) {
                    case 90:
                        town = 0;
                        break;
                    case 91:
                        town = 1;
                        break;
                    case 92:
                        town = 2;
                        break;
                    case 93:
                        town = 3;
                        break;
                    case 94:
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
                GetGameData()->mUnk_3A  = 0;
                cVecFx32 pos;
                pos.x = x;
                pos.y = y;
                pos.z = z;
                for (u8 i = 0; i < 3; ++i) {
                    cCharacter *character = data_020ddb08->GetCharacter(i);
                    if (character) {
                        character->SetPosition(pos);
                    }
                }
                GetGameData()->SavePartyPositions();
                MenuManager::GetInstance()->mUnk_EDA[0] = 1;
            } else {
                char file[64];
                sprintf(file, "/script/dat/maptype%02d.lbn", (u8) GetGameData()->mMapType);
                CMapScript::GetInstance()->LoadType(file);
                MenuManager::GetInstance()->LoadMessages();
                MenuManager::GetInstance()->LoadMenu(true, 8);
                MenuManager::GetInstance()->LoadMenu(false, 39);
                data_020ddbbc->SetMode(2);
                GetGameData()->mMode = 6;
                return;
            }
        }
        this->ReloadMap();
        if (gMapCategories[(u8) GetGameData()->mMapType] == 4) {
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
        if (MenuManager::GetInstance()->mUnk_EDA[0]) {
            MenuManager::GetInstance()->mUnk_EDA[0] = 0;
            GetGameData()->mUnk_3A                  = -1;
        }
        for (int i = 0; i < 3; ++i) {
            if (GetGameData()->mPartyIds[(u8) i] != -1) {
                this->PositionCharacter(i, GetGameData()->mUnk_3A);
            }
        }
        data_020ddb08->DeleteEnemies();
        data_020ddb08->func_0204ff1c();
        CMapScript::GetInstance()->func_0206506c();
        CMapScript::GetInstance()->func_02064d74();
        cCharacter *camera = GetGameData()->GetCameraCharacter();
        cVecFx32 target;
        target.Set(camera->GetPosition() + data_020ddbbc->mOffset.mValue);
        GetGameData()->mCamera.mTarget.Set(target);
        MenuManager::GetInstance()->LoadFieldMenus(true, true);
        MenuManager::GetInstance()->func_02060a70();
        GetGameData()->mUnk_18 = 1;
    } else {
        GetGameData()->func_02075520();
        LoadMap(false);
        if (MenuManager::GetInstance()->GetPreviousMode() == 1 || MenuManager::GetInstance()->mUnk_ED8) {
            MenuManager::GetInstance()->LoadFieldMenus(false, true);
            MenuManager::GetInstance()->InitMenu(false);
        } else {
            MenuManager::GetInstance()->LoadFieldMenus(true, true);
            MenuManager::GetInstance()->func_02060a70();
        }
        if (!CAdvManager::GetInstance()->mScript->IsRunning() || MenuManager::GetInstance()->GetPreviousMode() == 1) {
            // The original checks map type 6 twice.
            if (GetGameData()->mMapType == 5 || GetGameData()->mMapType == 6 || GetGameData()->mMapType == 6) {
                data_020ddb08->func_0204ff1c();
                CMapScript::GetInstance()->func_02064d74();
            }
        }
    }
    MenuManager::GetInstance()->ClearButtons();
    this->ApplySceneSettings(true);
}

void cField::PositionCharacter(int index, int position) {
    cVecFx32 pos, target;
    cCharacter *character = data_020ddb08->GetCharacter(index);
    pos.Set(position == -1 ? GetGameData()->mPartyPositions[index] : CMapScript::GetInstance()->mPositions[position]);
    character->SetPosition(pos);
    target.Set(character->GetPosition() + data_020ddbbc->mOffset.mValue);
    GetGameData()->mCamera.mTarget.Set(target);
}

static inline void PlayFieldBgm(GameData *game) {
    int bgm = game->mFieldBgm;
    if (bgm != -1) {
        if (bgm != data_020ddbd8->GetBgmId(0)) {
            data_020ddbd8->PlayBgm(bgm, false);
        }
    } else {
        data_020ddbd8->StopBgm(0);
    }
}

static inline void PrepareMenu(int mode) {
    MenuManager::GetInstance()->ClearButtons();
    MenuManager::GetInstance()->SetButtonState(0, 1, 0);
    MenuManager::GetInstance()->mUnk_E9C = 8;
    MenuManager::GetInstance()->SetGuildPage(0);
    MenuManager::GetInstance()->func_0206170c(mode);
}

void cField::vfunc_14() {
    switch (GetGameData()->mMode) {
        case 3:
            this->UpdateField();
            break;
        case 4:
            this->ChangeMap();
            break;
        case 6:
            cTaskID::GetInstance()->mNext = 3;
            mUnk_08                       = 0;
            break;
        case 5:
            cTaskID::GetInstance()->mNext = 4;
            mUnk_08                       = 0;
            break;
        case 14:
            cTaskID::GetInstance()->mNext = 7;
            mUnk_08                       = 0;
            break;
        case 7: {
            char *script = GetGameData()->mScript;
            if (script[0]) {
                CAdvManager::GetInstance()->mScript->Start(script);
                memset(GetGameData()->mScript, 0, sizeof(GetGameData()->mScript));
            } else if (!CAdvManager::GetInstance()->mScript->IsRunning()) {
                if (MenuManager::GetInstance()->mPreviousMainMenuId == 24 || MenuManager::GetInstance()->mUnk_ED8) {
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
            mUnk_08                       = 0;
            break;
        case 9:
            PrepareMenu(1);
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 24;
            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
            data_020ddbbc->SetMode(2);
            cTaskID::GetInstance()->mNext = 3;
            FadeManager::GetInstance()->FadeOut(true, false, 0, 8);
            mUnk_08 = 0;
            break;
        case 10:
        case 15:
            PrepareMenu(27);
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 1;
            MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 28;
            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
            data_020ddbbc->SetMode(2);
            cTaskID::GetInstance()->mNext = 3;
            if (GetGameData()->mMode == 10) {
                FadeManager::GetInstance()->FadeOut(true, true, 0, 8);
            } else {
                FadeManager::GetInstance()->FadeOut(true, true, 1, 1);
            }
            mUnk_08 = 0;
            break;
        case 11:
            PrepareMenu(14);
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 5;
            MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 23;
            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
            data_020ddbbc->SetMode(2);
            cTaskID::GetInstance()->mNext = 3;
            FadeManager::GetInstance()->FadeOut(true, true, 0, 1);
            mUnk_08 = 0;
            break;
    }
    this->UpdateCamera();
    cTaskManager::GetInstance()->mUnk_D8 = 1;
}

void cField::Update() {
    this->UpdateTimers(Multiplayer::IsActive());
    bool local = IsLocal();
    bool wifi  = IsWifi();
    this->UpdateNetwork(local, wifi);
    int count   = cTaskManager::GetInstance()->mUnk_FA ? 2 : 1;
    bool fading = FadeManager::GetInstance()->mFading;
    data_020ddbbc->GetUnit();
    for (int i = 0; i < count; ++i) {
        cMap::GetInstance()->Update(FX32_ONE);
        EffectManager::GetInstance()->Update(FX32_ONE);
        AttackManager::GetInstance()->Update(FX32_ONE);
        SkillManager::GetInstance()->UpdateHits();
        if (!data_020ddbbc->mUnk_F81) {
            if (!fading || CAdvManager::GetInstance()->mScript->IsRunning()) {
                if (i == 0) {
                    data_020ddbbc->func_020770ac(FX32_ONE);
                }
                SkillManager::GetInstance()->CheckTraps();
                data_020ddb08->func_02050760();
                data_020ddb08->func_0204ff80(FX32_ONE);
                if (i == 0) {
                    data_020ddbbc->func_02077238();
                }
            }
            data_020ddb08->Update(FX32_ONE);
            if (i == 0) {
                data_020ddbbc->func_020782e8();
            }
        }
        SkillManager::GetInstance()->Update();
    }
    if (cTaskID::GetInstance()->mNext != 2) {
        data_020ddbbc->SetMode(2);
        mUnk_08 = 0;
    }
    data_020ddb08->func_0204ffa0(count << FX32_SHIFT);
    ShortcutManager::GetInstance()->Update();
    if (GetGameData()->mMode != 6) {
        data_020ddbbc->func_0207998c();
    }
    data_020ddbbc->func_02078378();
    MenuManager::GetInstance()->Update(FX32_ONE);
    GetGameData()->UpdateCameraDistance();
}

void cField::vfunc_18() {
    if (!data_020ddbbc->mUnk_F82) {
        data_020ddb08->func_020506bc();
        if (mDrawCollision) {
            cMap::GetInstance()->DrawCollision();
        }
        if (mDrawMap) {
            cMap::GetInstance()->vfunc_30();
        }
        data_020ddb08->func_020506a0();
        if (mDrawCharacterSize) {
            Renderer::GetInstance()->Add(&mCharacterSize);
            AttackManager::GetInstance();
        }
        EffectManager::GetInstance()->Draw();
        SkillManager::GetInstance()->Draw();
        Renderer::GetInstance()->Draw();
    } else {
        for (int i = 0; i < 3; ++i) {
            cCharacter *character = data_020ddb08->GetCharacter(i + 29);
            if (character) {
                character->vfunc_30();
            }
        }
        Renderer::GetInstance()->Draw();
    }
    MenuManager::GetInstance()->Draw();
}

int cField::vfunc_1C() {
    cTaskManager::GetInstance()->mUnk_FA = false;
    int mode                             = GetGameData()->mMode;
    if (mode != 6 && mode != 8 && mode != 14 && mode != 9 && mode != 10 && mode != 11) {
        data_020ddbd8->StopBgm(15);
        if (mode == 15) {
            GetGameData()->mMode = 10;
        }
    }
    if (!CAdvManager::GetInstance()->mScript->IsRunning() && GetGameData()->mMode != 9 &&
        !MenuManager::GetInstance()->mUnk_ED8 && GetGameData()->mMode != 14) {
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
        cCharacter *character = data_020ddb08->GetCharacter(i);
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
    Network::GetInstance()->func_0207c958();
    if (Multiplayer::GetInstance()) {
        Multiplayer::GetInstance()->func_02080698();
    }
    NNS_GfdDoVramTransfer();
    GX_BeginLoadTex();
    GX_BeginLoadTexPltt();
    data_020ddb08->func_02057260(0);
    EffectManager::GetInstance()->UploadTextures(false);
    cModelResourceManager::UploadAllTextures(false);
    cPartikun::UploadTextures(false);
    GX_EndLoadTex();
    GX_EndLoadTexPltt();
    cModelResourceManager::ClearAllPending(true);
    cPartikun::ClearPending(true);
    if (Multiplayer::GetInstance()) {
        Multiplayer::GetInstance()->func_020806c0();
    }
    MenuManager::GetInstance()->func_02061684(count);
}

void cField::UpdateField() {
    this->Update();
    cVecFx32 position;
    u8 slot               = GetGameData()->mCamera.mUnit;
    cCharacter *character = data_020ddb08->GetCharacter(slot);
    if (!character) {
        // Fake match: without the qualifier the fallback reuses the first manager pointer.
        cCharacterManager *volatile &manager = data_020ddb08;
        character                            = manager->GetCharacter(0);
    }
    if (character) {
        position.Set(character->GetPosition());
    } else {
        position.Set(0, 0, 0);
    }
    cVecFx32 target;
    target.Set(position + data_020ddbbc->mOffset.mValue);
    CMapScript::GetInstance()->func_02064988(target);
    GetGameData()->mCamera.mTarget.Set(target);
    CMapScript::GetInstance()->func_02064a3c(target);
    CMapScript::GetInstance()->func_02064c44(target);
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
    mSettings = data_020b4580[mSettingsIndex];
    this->ApplySettings(&mSettings);
    this->UpdateCamera();
}

void cField::UpdateTimers(bool multiplayer) {
    Network *network   = Network::GetInstance();
    CAdvScript *script = CAdvManager::GetInstance()->mScript;
    if (script->IsRunning()) {
        return;
    }
    if (multiplayer && !network->func_0207cef4()) {
        Multiplayer *multi            = Multiplayer::GetInstance();
        GameData *game                = GetGameData();
        cCharacterManager *characters = data_020ddb08;
        MenuManager::GetInstance();
        int alive = 0;
        for (int i = 0; i < 3; ++i) {
            cCharacter *character = characters->GetCharacter(i);
            if (!character) {
                continue;
            }
            BOOL dead = character->mStats.mSettings.mBits.mUnk_02 ? TRUE : FALSE;
            if (!dead && character->mStats.GetHp()) {
                ++alive;
                break;
            }
        }
        if (!alive) {
            multi->StartTimer(0);
        }
        if (!multi->IsTimerActive(0)) {
            for (u32 i = 0; i < 3; ++i) {
                if (i == GetLocalId()) {
                    continue;
                }
                u32 packet = network->FindPacket(i, 44, NULL);
                if (packet) {
                    multi->SetTimer(0, network->func_0207ecc0(packet));
                }
            }
        }
        if (multi->IsTimerActive(0)) {
            u16 id = GetLocalId();
            network->func_0207ec80(id, multi->GetTimeLeft(0));
            if (multi->CheckTimeout(0)) {
                CAdvManager::GetInstance()->mScript->Start("/script/event/multi_gameover.lbn");
            }
        } else if (game->mFloor && game->mFloor % 5 == 0 && !GetGameData()->func_02074c38()) {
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
    if ((!local && !wifi) || network->func_0207cef4()) {
        return;
    }
    u32 cycle;
    u16 value;
    u16 slot;
    s32 hp;
    u16 player;
    Multiplayer *multi            = Multiplayer::GetInstance();
    GameData *game                = GetGameData();
    cCharacterManager *characters = data_020ddb08;
    MenuManager::GetInstance();
    bool dungeon = game->mMapType != 74;
    multi->GetLocalId();
    s8 id     = game->mDungeonNo;
    u32 phase = sNetworkFrame % 15;
    cycle     = sNetworkFrame / 15;
    if (wifi && dungeon && phase == 0) {
        value = game->func_02074c54();
        s8 x  = game->func_02074c08();
        s8 y  = game->func_02074c20();
        network->func_0207d2b0(multi->GetLocalId(), id, value, x, y);
    } else if (dungeon && phase == 1) {
        CFlag *flags = game->mFlags;
        u16 bits     = (flags->Test(99) << 2) | (flags->Test(97) | (flags->Test(98) << 1));
        network->func_0207d10c(multi->GetLocalId(), id, bits);
    } else if (dungeon && phase >= 2 && phase <= 5) {
        u32 index = phase - 2;
        network->func_0207d1c4(multi->GetLocalId(), id, index, game->mUnk_1A78[index]);
    } else if (phase == 6) {
        u16 sender = multi->GetLocalId();
        network->func_0207d3b8(sender, multi->GetCounters());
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
                    network->func_0207cefc(sender, id, slot, character->mStats.GetHp(), character->mStats.mBase.mSp);
                // The original uses OR here, so every movement state qualifies.
                } else if (character->mEventMoveState != 1 || character->mEventMoveState != 7) {
                    cVecFx32 position = character->GetPosition();
                    network->func_0207d018(multi->GetLocalId(), id, slot, position);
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
            network->func_0207cefc(multi->GetLocalId(), id, slot, hp, sp);
        } else {
            network->func_0207d018(multi->GetLocalId(), id, slot, position);
        }
    }
    if (sNetworkFrame % 5 == 0) {
        MultiplayerEvent *event = Multiplayer::GetInstance()->GetLastEvent();
        if (event) {
            network->func_0207d8dc(event->sequence, event->sender, event->id, event->value1, event->value2, event->arg1,
                                   event->arg2, event->arg3, event->arg4, event->arg5, event->arg6, event->arg7);
        }
        MultiplayerAction *action = Multiplayer::GetInstance()->GetLastAction();
        if (action) {
            switch (action->type) {
                case 0:
                    network->func_0207e01c(action->sequence, action->caster, true, action->arg1, action->arg2, action->arg3,
                                           action->id, action->arg4);
                    break;
                case 1:
                    network->func_0207e0a4(action->sequence, action->caster, true, action->arg1, action->arg2, action->arg3,
                                           action->positions[0], action->arg4);
                    break;
                case 2:
                    network->func_0207e30c(action->sequence, action->caster, true, action->arg1, action->arg2, action->arg3,
                                           action->count, action->positions);
                    break;
                case 3:
                    network->func_0207e17c(action->sequence, action->caster, true, action->arg1, action->arg2, action->arg3,
                                           action->positions[0], action->positions[1], action->positions[2]);
                    break;
                case 4:
                    network->func_0207e424(action->sequence, action->caster, true, action->arg1, action->arg2, action->arg3,
                                           action->positions[0], action->value);
                    break;
            }
        }
    }
    ++sNetworkFrame;
}

void cField::ReloadMap() {
    cMap::GetInstance()->Unload(true);
    GetGameData()->func_02075520();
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
    GameData *game                = GetGameData();
    FieldController *field        = data_020ddbbc;
    cCharacterManager *characters = data_020ddb08;
    u8 oldCategory                = gMapCategories[field->mPreviousMapType];
    u8 category                   = gMapCategories[(u8) game->mMapType];
    if (MenuManager::GetInstance()->GetMainMenu()->mMenuId == 10 &&
        static_cast<cMainEffect *>(MenuManager::GetInstance()->GetMainMenu())->mUnk_26) {
        static_cast<cMainEffect *>(MenuManager::GetInstance()->GetMainMenu())->func_ov008_02155974();
    }
    if (MenuManager::GetInstance()->mUnk_EA8 != -1) {
        MenuManager::GetInstance()->func_020617c8(1);
    }
    SkillManager::GetInstance()->func_020998b4();
    AttackManager::GetInstance()->Clear();
    EffectManager::GetInstance()->RemoveTransientEffects();
    characters->func_0204ff1c();
    characters->DeleteEnemies();
    if (oldCategory != category) {
        characters->func_020559a4(0);
        characters->func_020559a4(1);
        characters->func_020559a4(2);
    }
    previous = MenuManager::GetInstance()->mUnk_1014[2];
    this->ReloadMap();
    FieldCursor::GetInstance()->Reset();
    CMapScript::GetInstance()->func_02064d74();
    if (GetLocalId() == 0) {
        CMapScript::GetInstance()->func_0206506c();
    }
    if (oldCategory != category) {
        characters->func_02054b28(game->mPartyIds[0], 0, true);
        characters->func_02054b28(game->mPartyIds[1], 1, true);
        characters->func_02054b28(game->mPartyIds[2], 2, true);
        if (previous != MenuManager::GetInstance()->mUnk_1014[2] && MenuManager::GetInstance()->GetSubMenu()->mMenuId == 0) {
            static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())->func_ov054_0215eae0();
        }
    }
    if (field->mDefaultPosition) {
        cVecFx32 position(CMapScript::GetInstance()->mPositions[0]);
        SetFieldPosition(field, position);
        field->mDefaultPosition = false;
    }
    game->UpdateDay();
    if (MenuManager::GetInstance()->GetMainMenu()->mMenuId == 10 &&
        static_cast<cMainEffect *>(MenuManager::GetInstance()->GetMainMenu())->mUnk_40) {
        if (MenuManager::GetInstance()->mUnk_EDA[1]) {
            MenuManager::GetInstance()->mUnk_EDA[1] = 0;
            GetGameData()->mFlags->Set(88);
            LuaScript lua;
            lua.Open();
            lua_settop(lua.mState, 0);
            CommonScript::GetInstance()->Register(&lua);
            lua.RunFile("/script/town_menu/game_over.lbn");
            lua.Close();
        }
        game->mFlags->Clear(0xFB0);
        cVecFx32 position(CMapScript::GetInstance()->mPositions[0]);
        SetFieldPosition(field, position);
        static_cast<cMainEffect *>(MenuManager::GetInstance()->GetMainMenu())->func_ov008_02155bf0();
        field->func_0207a414();
        characters->func_020559a4(0);
        characters->func_020559a4(1);
        characters->func_020559a4(2);
        characters->func_02054b28(game->mPartyIds[0], 0, true);
        characters->func_02054b28(game->mPartyIds[1], 1, true);
        characters->func_02054b28(game->mPartyIds[2], 2, true);
    }
    {
        cVecFx32 position(GetFieldPosition(field));
        leader = 0;
        for (int i = 0; i < 3; i++) {
            cAction *character = static_cast<cAction *>(characters->GetCharacter(i));
            if (character) {
                character->SetPosition(position);
                int type = character->GetAppearance().mUnk_00;
                if (type >= 1 && type <= 15) {
                    character->func_020a8db4(leader);
                }
                if (Multiplayer::IsActive()) {
                    if (character->mStats.mSettings.mBits.mUnk_02) {
                        character->func_0204ccd0(1, true);
                    } else {
                        character->vfunc_74();
                    }
                }
                leader = i;
            }
        }
        if (GetGameData()->mFlags->Test(0xFB3)) {
            GetGameData()->mFlags->Clear(0xFB3);
            {
                cCharacter *character = data_020ddb08->GetCharacter(1);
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
                cCharacter *character = data_020ddb08->GetCharacter(2);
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
        u16 id                 = GetLocalId();
        const cVecFx32 &offset = field->mOffset.mValue;
        cCharacter *camera     = characters->GetCharacter(id);
        target.Set(camera->GetPosition() + offset);
        CMapScript::GetInstance()->func_02064988(target);
        game->mCamera.mTarget.Set(target);
        this->UpdateCamera();
        if (strlen(game->mScript)) {
            CAdvManager::GetInstance()->mScript->Start(game->mScript);
            memset(game->mScript, 0, sizeof(game->mScript));
        } else if (!CAdvManager::GetInstance()->mScript->IsRunning()) {
            bool sub = MenuManager::GetInstance()->mUnk_1017;
            FadeManager::GetInstance()->FadeIn(true, sub, 8);
        }
        PlayFieldBgm(game);
        s8 type = game->mMapType;
        if (type >= 67 && type <= 69) {
            cFieldMenuMap *map = static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu());
            memset(map->mUnk_4C68, 0, sizeof(map->mUnk_4C68));
            map->mUnk_4ECC = 0;
            map->mUnk_4ECD = 0;
            map->mRedraw   = true;
            s8 gimmick     = game->mGimmick;
            if (gimmick > 0 && gimmick < 8) {
                if (!game->func_020749a8()) {
                    static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())->ShowMessage(20, NULL, 0);
                    static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())->ShowMessage(21, NULL, 0);
                }
            } else {
                static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())->ShowMessage(21, NULL, 0);
            }
        }
    }
    game->func_02074c44();
    game->mMode         = 3;
    game->mChangingTask = false;
    game->mUnk_1C       = 0;
}

void CreateField() {
    cTaskManager::GetInstance()->mNextTask = new(0, NULL, 0) cField();
}
