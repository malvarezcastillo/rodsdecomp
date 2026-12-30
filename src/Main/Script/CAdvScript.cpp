#include "Script/CAdvScript.hpp"
#include "008_MainEffect/cMainEffect.hpp"
#include "054_FieldMenuMap/cFieldMenuMap.hpp"
#include "Character/JobData.hpp"
#include "Character/cAction.hpp"
#include "Character/cChrParam.hpp"
#include "Effect/EffectManager.hpp"
#include "Graphics/FadeManager.hpp"
#include "Guild/cGuildManager.hpp"
#include "Item/Inventory.hpp"
#include "Item/cItemDatabase.hpp"
#include "Map/CMapScript.hpp"
#include "Map/FieldController.hpp"
#include "Map/FieldCursor.hpp"
#include "Map/cMap.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/ShortcutManager.hpp"
#include "Network/Network.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CFlag.hpp"
#include "Script/CommonScript.hpp"
#include "Skill/SkillManager.hpp"
#include "Sound/SoundManager.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/Pad.hpp"
#include "System/SaveData.hpp"
#include "System/SaveManager.hpp"
#include "System/cTaskManager.hpp"

#include <stdio.h>
#include <string.h>

#pragma thumb on

extern "C" {
int Lua_LoadMesData(lua_State *state);
int Lua_UnloadMesData(lua_State *state);
int Lua_SetMes(lua_State *state);
int Lua_SetMesAsync(lua_State *state);
int Lua_ClearMes(lua_State *state);
int Lua_GetTreasure(lua_State *state);
int Lua_SetBranch(lua_State *state);
int Lua_SetBranchSelect(lua_State *state);
int Lua_GetBranchResult(lua_State *state);
int Lua_RegistTalkInfo(lua_State *state);
int Lua_RegistTalkInfoL(lua_State *state);
int Lua_ClearTalkInfo(lua_State *state);
int Lua_ClearTalkInfoL(lua_State *state);
int Lua_SetUnitNameID(lua_State *state);
int Lua_SetLoadUnitExtraFlag(lua_State *state);
int Lua_Pass(lua_State *state);
int Lua_WaitDecide(lua_State *state);
int Lua_WaitMes(lua_State *state);
int Lua_WaitFrame(lua_State *state);
int Lua_WaitTime(lua_State *state);
int Lua_GoToWorldMap(lua_State *state);
int Lua_ChangeMap(lua_State *state);
int Lua_ChangeMapDefaultPos(lua_State *state);
int Lua_GetMapPos(lua_State *state);
int Lua_ChangeScript(lua_State *state);
int Lua_StartMapMotion(lua_State *state);
int Lua_StopMapMotion(lua_State *state);
int Lua_WaitMapMotion(lua_State *state);
int Lua_DispExtraCharacter(lua_State *state);
int Lua_DeleteAllEnemy(lua_State *state);
int Lua_EnterMultiDungeon(lua_State *state);
int Lua_GetMultiDungeonEnd(lua_State *state);
int Lua_MultiStart(lua_State *state);
int Lua_MultiLotin(lua_State *state);
int Lua_ExitChatMultiDungeon(lua_State *state);
int Lua_EventCameraMode(lua_State *state);
int Lua_CharCameraMode(lua_State *state);
int Lua_SetCameraPos(lua_State *state);
int Lua_GetCameraPos(lua_State *state);
int Lua_ChangeCameraDist(lua_State *state);
int Lua_GetCameraDist(lua_State *state);
int Lua_WaitCameraDist(lua_State *state);
int Lua_MoveCamera(lua_State *state);
int Lua_WaitMoveCamera(lua_State *state);
int Lua_ShakeCamera(lua_State *state);
int Lua_WaitShakeCamera(lua_State *state);
int Lua_LoadUnit(lua_State *state);
int Lua_UnloadUnit(lua_State *state);
int Lua_SearchUnitID(lua_State *state);
int Lua_SetUnitDisp(lua_State *state);
int Lua_SetUnitShadowDisp(lua_State *state);
int Lua_SetUnitFloor(lua_State *state);
int Lua_SetUnitPos(lua_State *state);
int Lua_GetUnitPos(lua_State *state);
int Lua_SetUnitOffset(lua_State *state);
int Lua_GetUnitOffset(lua_State *state);
int Lua_SetUnitDir(lua_State *state);
int Lua_GetUnitDir(lua_State *state);
int Lua_MoveUnit(lua_State *state);
int Lua_WaitMoveUnit(lua_State *state);
int Lua_SetUnitThink(lua_State *state);
int Lua_StartEmotion(lua_State *state);
int Lua_StartAutoEmotion(lua_State *state);
int Lua_EndEmotion(lua_State *state);
int Lua_SetUnitMotion(lua_State *state);
int Lua_WaitUnitMotion(lua_State *state);
int Lua_SetUnitFixMotionFlag(lua_State *state);
int Lua_SetUnitScriptFile(lua_State *state);
int Lua_GetUnitName(lua_State *state);
int Lua_AddTrust(lua_State *state);
int Lua_SetTrustLv(lua_State *state);
int Lua_SetEventMoveSpeedRate(lua_State *state);
int Lua_LoadParts(lua_State *state);
int Lua_UnloadParts(lua_State *state);
int Lua_JobChange(lua_State *state);
int Lua_ChkUnarmAllEquipment(lua_State *state);
int Lua_SetUnitAlpha(lua_State *state);
int Lua_AddBaseExp(lua_State *state);
int Lua_AddJobExp(lua_State *state);
int Lua_SetCursor(lua_State *state);
int Lua_WaitUnitAlpha(lua_State *state);
int Lua_NameEntry(lua_State *state);
int Lua_GuildMenu(lua_State *state);
int Lua_ShopMenuStart(lua_State *state);
int Lua_GetShopGoodwill(lua_State *state);
int Lua_SetShopGoodwill(lua_State *state);
int Lua_TownSmithyMenu(lua_State *state);
int Lua_GetSmithyResult(lua_State *state);
int Lua_SetSmithyMes(lua_State *state);
int Lua_DispMoneyWindow(lua_State *state);
int Lua_EndMoneyWindow(lua_State *state);
int Lua_StartKafraMenu(lua_State *state);
int Lua_CreateEffect(lua_State *state);
int Lua_DeleteEffect(lua_State *state);
int Lua_SPF(lua_State *state);
int Lua_VPF(lua_State *state);
int Lua_Fadein(lua_State *state);
int Lua_Fadeout(lua_State *state);
int Lua_WaitFade(lua_State *state);
int Lua_ResistCallbackFunc(lua_State *state);
int Lua_EraseCallbackFunc(lua_State *state);
int Lua_Set2DEffect(lua_State *state);
int Lua_Wait2DEffect(lua_State *state);
int Lua_StartStaffroll(lua_State *state);
int Lua_GetMainQuestID(lua_State *state);
int Lua_SetMainQuestID(lua_State *state);
int Lua_GetQuestTown(lua_State *state);
int Lua_SetQuestTown(lua_State *state);
int Lua_GetQuestResult(lua_State *state);
int Lua_GetOrderAble(lua_State *state);
int Lua_UpdateOrderAble(lua_State *state);
int Lua_StartQuestView(lua_State *state);
int Lua_StartQuestClearDemo(lua_State *state);
int Lua_AddClearQuestCnt(lua_State *state);
int Lua_SubClearQuestCnt(lua_State *state);
int Lua_OpenTacticsWindow(lua_State *state);
int Lua_GetGuildKafra(lua_State *state);
int Lua_LevelUp(lua_State *state);
int Lua_SetContinueTown(lua_State *state);
int Lua_SetShortcutSlotNo(lua_State *state);
int Lua_BreakUnitEquipment(lua_State *state);
}

static inline s32 Language() {
    return gGameData->mLanguage;
}

static inline cMainEffect *MainEffect() {
    return static_cast<cMainEffect *>(MenuManager::GetInstance()->GetMainMenu());
}

static inline CAdvScript *AdvScript() {
    return CAdvManager::GetInstance()->mScript;
}

static inline CAdvMessage *AdvMessage() {
    return CAdvManager::GetInstance()->mMessage;
}

CAdvScript::CAdvScript() {
    mActive       = 0;
    mState        = READY;
    mWaitId       = 0;
    mWaitTime     = 0;
    mMoveTime     = 0;
    mMoveDuration = 0;
    mCameraPath[0].Set(0, 0, 0);
    mCameraPath[1].Set(0, 0, 0);
    mLoopShake     = false;
    mShakeTime     = 0;
    mShakeStrength = 0;
    memset(mFile, 0, sizeof(mFile));
    memset(mCallback, 0, sizeof(mCallback));
    mInitialMemory = 0;
}

CAdvScript::~CAdvScript() {
    mLua.Close();
}

s32 CAdvScript::Init() {
    mLua.Open();
    lua_settop(mLua.mState, 0);
    CommonScript *common = CommonScript::GetInstance();
    common->Register(&mLua);
    CommonScript::GetInstance()->RegisterMultiDungeon(&mLua);
    mLua.Register("LoadMesData", Lua_LoadMesData);
    mLua.Register("UnloadMesData", Lua_UnloadMesData);
    mLua.Register("SetMes", Lua_SetMes);
    mLua.Register("SetMesAsync", Lua_SetMesAsync);
    mLua.Register("ClearMes", Lua_ClearMes);
    mLua.Register("GetTreasure", Lua_GetTreasure);
    mLua.Register("WaitMes", Lua_WaitMes);
    mLua.Register("SetBranch", Lua_SetBranch);
    mLua.Register("SetBranchSelect", Lua_SetBranchSelect);
    mLua.Register("GetBranchResult", Lua_GetBranchResult);
    mLua.Register("RegistTalkInfo", Lua_RegistTalkInfo);
    mLua.Register("RegistTalkInfoL", Lua_RegistTalkInfoL);
    mLua.Register("ClearTalkInfo", Lua_ClearTalkInfo);
    mLua.Register("ClearTalkInfoL", Lua_ClearTalkInfoL);
    mLua.Register("SetUnitNameID", Lua_SetUnitNameID);
    mLua.Register("SetLoadUnitExtraFlag", Lua_SetLoadUnitExtraFlag);
    mLua.Register("EventCameraMode", Lua_EventCameraMode);
    mLua.Register("CharCameraMode", Lua_CharCameraMode);
    mLua.Register("SetCameraPos", Lua_SetCameraPos);
    mLua.Register("GetCameraPos", Lua_GetCameraPos);
    mLua.Register("ChangeCameraDist", Lua_ChangeCameraDist);
    mLua.Register("GetCameraDist", Lua_GetCameraDist);
    mLua.Register("WaitCameraDist", Lua_WaitCameraDist);
    mLua.Register("MoveCamera", Lua_MoveCamera);
    mLua.Register("WaitMoveCamera", Lua_WaitMoveCamera);
    mLua.Register("ShakeCamera", Lua_ShakeCamera);
    mLua.Register("WaitShakeCamera", Lua_WaitShakeCamera);
    mLua.Register("LoadUnit", Lua_LoadUnit);
    mLua.Register("UnloadUnit", Lua_UnloadUnit);
    mLua.Register("SearchUnitID", Lua_SearchUnitID);
    mLua.Register("SetUnitDisp", Lua_SetUnitDisp);
    mLua.Register("SetUnitShadowDisp", Lua_SetUnitShadowDisp);
    mLua.Register("SetUnitFloor", Lua_SetUnitFloor);
    mLua.Register("SetUnitPos", Lua_SetUnitPos);
    mLua.Register("GetUnitPos", Lua_GetUnitPos);
    mLua.Register("SetUnitOffset", Lua_SetUnitOffset);
    mLua.Register("GetUnitOffset", Lua_GetUnitOffset);
    mLua.Register("SetUnitDir", Lua_SetUnitDir);
    mLua.Register("GetUnitDir", Lua_GetUnitDir);
    mLua.Register("MoveUnit", Lua_MoveUnit);
    mLua.Register("SetUnitThink", Lua_SetUnitThink);
    mLua.Register("WaitMoveUnit", Lua_WaitMoveUnit);
    mLua.Register("StartEmotion", Lua_StartEmotion);
    mLua.Register("StartAutoEmotion", Lua_StartAutoEmotion);
    mLua.Register("EndEmotion", Lua_EndEmotion);
    mLua.Register("SetUnitMotion", Lua_SetUnitMotion);
    mLua.Register("WaitUnitMotion", Lua_WaitUnitMotion);
    mLua.Register("SetUnitFixMotionFlag", Lua_SetUnitFixMotionFlag);
    mLua.Register("SetUnitScriptFile", Lua_SetUnitScriptFile);
    mLua.Register("GetUnitName", Lua_GetUnitName);
    mLua.Register("AddTrust", Lua_AddTrust);
    mLua.Register("SetTrustLv", Lua_SetTrustLv);
    mLua.Register("SetEventMoveSpeedRate", Lua_SetEventMoveSpeedRate);
    mLua.Register("LoadParts", Lua_LoadParts);
    mLua.Register("UnloadParts", Lua_UnloadParts);
    mLua.Register("JobChange", Lua_JobChange);
    mLua.Register("ChkUnarmAllEquipment", Lua_ChkUnarmAllEquipment);
    mLua.Register("SetUnitAlpha", Lua_SetUnitAlpha);
    mLua.Register("WaitUnitAlpha", Lua_WaitUnitAlpha);
    mLua.Register("AddBaseExp", Lua_AddBaseExp);
    mLua.Register("AddJobExp", Lua_AddJobExp);
    mLua.Register("SetCursor", Lua_SetCursor);
    mLua.Register("NameEntry", Lua_NameEntry);
    mLua.Register("GuildMenu", Lua_GuildMenu);
    mLua.Register("ShopMenuStart", Lua_ShopMenuStart);
    mLua.Register("TownSmithyMenu", Lua_TownSmithyMenu);
    mLua.Register("GetShopGoodwill", Lua_GetShopGoodwill);
    mLua.Register("SetShopGoodwill", Lua_SetShopGoodwill);
    mLua.Register("GetSmithyResult", Lua_GetSmithyResult);
    mLua.Register("SetSmithyMes", Lua_SetSmithyMes);
    mLua.Register("DispMoneyWindow", Lua_DispMoneyWindow);
    mLua.Register("EndMoneyWindow", Lua_EndMoneyWindow);
    mLua.Register("StartKafraMenu", Lua_StartKafraMenu);
    mLua.Register("CreateEffect", Lua_CreateEffect);
    mLua.Register("DeleteEffect", Lua_DeleteEffect);
    mLua.Register("GoToWorldMap", Lua_GoToWorldMap);
    mLua.Register("ChangeMap", Lua_ChangeMap);
    mLua.Register("ChangeMapDefaultPos", Lua_ChangeMapDefaultPos);
    mLua.Register("GetMapPos", Lua_GetMapPos);
    mLua.Register("StartMapMotion", Lua_StartMapMotion);
    mLua.Register("StopMapMotion", Lua_StopMapMotion);
    mLua.Register("WaitMapMotion", Lua_WaitMapMotion);
    mLua.Register("DispExtraCharacter", Lua_DispExtraCharacter);
    mLua.Register("DeleteAllEnemy", Lua_DeleteAllEnemy);
    mLua.Register("MultiStart", Lua_MultiStart);
    mLua.Register("MultiLotin", Lua_MultiLotin);
    mLua.Register("EnterMultiDungeon", Lua_EnterMultiDungeon);
    mLua.Register("ExitChatMultiDungeon", Lua_ExitChatMultiDungeon);
    mLua.Register("GetMultiDungeonEnd", Lua_GetMultiDungeonEnd);
    mLua.Register("GetMainQuestID", Lua_GetMainQuestID);
    mLua.Register("SetMainQuestID", Lua_SetMainQuestID);
    mLua.Register("GetQuestTown", Lua_GetQuestTown);
    mLua.Register("SetQuestTown", Lua_SetQuestTown);
    mLua.Register("GetQuestResult", Lua_GetQuestResult);
    mLua.Register("GetOrderAble", Lua_GetOrderAble);
    mLua.Register("UpdateOrderAble", Lua_UpdateOrderAble);
    mLua.Register("StartQuestView", Lua_StartQuestView);
    mLua.Register("StartQuestClearDemo", Lua_StartQuestClearDemo);
    mLua.Register("AddClearQuestCnt", Lua_AddClearQuestCnt);
    mLua.Register("SubClearQuestCnt", Lua_SubClearQuestCnt);
    mLua.Register("SPF", Lua_SPF);
    mLua.Register("VPF", Lua_VPF);
    mLua.Register("Fadein", Lua_Fadein);
    mLua.Register("Fadeout", Lua_Fadeout);
    mLua.Register("WaitFade", Lua_WaitFade);
    mLua.Register("Pass", Lua_Pass);
    mLua.Register("WaitDecide", Lua_WaitDecide);
    mLua.Register("WaitFrame", Lua_WaitFrame);
    mLua.Register("WaitTime", Lua_WaitTime);
    mLua.Register("ChangeScript", Lua_ChangeScript);
    mLua.Register("ResistCallbackFunc", Lua_ResistCallbackFunc);
    mLua.Register("EraseCallbackFunc", Lua_EraseCallbackFunc);
    mLua.Register("Set2DEffect", Lua_Set2DEffect);
    mLua.Register("Wait2DEffect", Lua_Wait2DEffect);
    mLua.Register("StartStaffroll", Lua_StartStaffroll);
    mLua.Register("OpenTacticsWindow", Lua_OpenTacticsWindow);
    mLua.Register("GetGuildKafra", Lua_GetGuildKafra);
    mLua.Register("LevelUp", Lua_LevelUp);
    mLua.Register("SetContinueTown", Lua_SetContinueTown);
    mLua.Register("SetShortcutSlotNo", Lua_SetShortcutSlotNo);
    mLua.Register("BreakUnitEquipment", Lua_BreakUnitEquipment);

    mInitialMemory = mLua.GetMemoryUsage();
    return 0;
}

void CAdvScript::Reset() {
    mActive       = 0;
    mState        = READY;
    mWaitId       = 0;
    mWaitTime     = 0;
    mMoveTime     = 0;
    mMoveDuration = 0;
    mCameraPath[0].Set(0, 0, 0);
    mCameraPath[1].Set(0, 0, 0);
    mLoopShake     = false;
    mShakeTime     = 0;
    mShakeStrength = 0;
    mLua.Close();
    Init();
}

void CAdvScript::Update() {
    if (!IsRunning()) {
        return;
    }
    GameData *game = gGameData;
    s32 frames     = cTaskManager::GetInstance()->mHalfFrameRate ? 2 : 1;
    if (mCallback[0]) {
        mLua.Call(1, mCallback, NULL);
        if (mLua.GetInt(1) == 0) {
            memset(mCallback, 0, sizeof(mCallback));
        }
        lua_pop(mLua.mState, 1);
    }
    if (mMoveTime > 0) {
        mMoveTime -= frames << 12;
        if (mMoveTime <= 0) {
            mMoveTime = 0;
        }
        fx32 t = FX_Div(mMoveDuration - mMoveTime, mMoveDuration);
        cVecFx32 position;
        position.x = mCameraPath[0].x + FX_MulInline(mCameraPath[1].x - mCameraPath[0].x, t);
        position.y = mCameraPath[0].y + FX_MulInline(mCameraPath[1].y - mCameraPath[0].y, t);
        position.z = mCameraPath[0].z + FX_MulInline(mCameraPath[1].z - mCameraPath[0].z, t);
        gGameData->mCamera.mPosition.Set(position);
    }
    if (mShakeTime > 0) {
        cVecFx32 shake;
        mShakeTime -= frames << 12;
        if (mShakeTime <= 0) {
            mShakeTime = 0;
            shake.Set(0, 0, 0);
        } else {
            // Original bug: while the shake is active, the timer is decremented twice.
            mShakeTime -= frames << 12;
            if (!mLoopShake) {
                if (mShakeTime <= 0) {
                    mShakeTime = 0;
                }
            } else if (mShakeTime <= FX32_CONST(60)) {
                mShakeTime += FX32_CONST(60);
            }
            fx32 x      = FX_SinIdx((u16) FX_MulInline(mShakeTime, 0x5555));
            fx32 y      = FX_CosIdx((u16) FX_MulInline(mShakeTime, 0x3333));
            fx32 factor = mShakeTime > FX32_CONST(0.2) ? FX32_ONE : FX_MulInline(mShakeTime, FX32_CONST(0.2));
            shake.x     = FX_MulInline(x, FX32_CONST(0.2));
            shake.y     = FX_MulInline(y, FX32_CONST(0.2));
            shake.x     = FX_MulInline(shake.x, mShakeStrength);
            shake.y     = FX_MulInline(shake.y, mShakeStrength);
            shake.x     = FX_MulInline(shake.x, factor);
            shake.y     = FX_MulInline(shake.y, factor);
            shake.z     = shake.x;
            shake.x     = FX_MulInline(shake.x, FX32_CONST(0.25));
            shake.z     = FX_MulInline(shake.z, FX32_CONST(0.1));
        }
        gGameData->mCamera.mShake.Set(shake);
    }
    bool resume = false;
    switch (mState) {
        case READY:
            resume = true;
            break;
        case WAIT_DECIDE:
            if (gPadPressed & PAD_BUTTON_A) {
                resume = true;
            }
            break;
        case WAIT_MESSAGE:
            if (!AdvMessage()->IsMessageOpen()) {
                resume = true;
            }
            break;
        case WAIT_TIME:
            mWaitTime -= frames << 12;
            if (mWaitTime <= 0) {
                resume = true;
            }
            break;
        case WAIT_FADE:
            if (!FadeManager::GetInstance()->mFading) {
                resume = true;
            }
            break;
        case WAIT_BRIGHTNESS:
            if (!FadeManager::GetInstance()->IsFaded()) {
                resume = true;
            }
            break;
        case WAIT_CAMERA_DISTANCE:
            if (!gGameData->mCamera.mChangingDistance) {
                resume = true;
            }
            break;
        case WAIT_CAMERA_MOVE:
            if (!mMoveTime) {
                resume = true;
            }
            break;
        case WAIT_CAMERA_SHAKE:
            if (!mShakeTime) {
                resume = true;
            }
            break;
        case WAIT_UNIT_MOVE:
            if (gCharacterManager->GetCharacter(mWaitId)->mEventMoveState != 1) {
                resume = true;
            }
            break;
        case WAIT_MAP_CHANGE:
            if (!game->mChangingTask) {
                resume = true;
            }
            break;
        case CHANGE_SCRIPT:
            lua_gc(mLua.mState, LUA_GCCOLLECT, 0);
            s32 initial = mInitialMemory;
            s32 usage   = mLua.GetMemoryUsage();
            if (usage != initial) {
                mLua.Close();
                Init();
            }
            mState = READY;
            strcpy(CAdvManager::GetInstance()->mScriptFile, mFile);
            mLua.LoadFile(mFile);
            return;
        case WAIT_MAP_MOTION: {
            cMap *map = cMap::GetInstance();
            if (!map->GetModel(mWaitId)->mPlaying) {
                resume = true;
            }
            break;
        }
        case WAIT_UNIT_MOTION:
            if (!gCharacterManager->GetCharacter(mWaitId)->vfunc_98()) {
                resume = true;
            }
            break;
        case WAIT_NAME_ENTRY:
            if (!game->mNameEntryType) {
                mState = WAIT_MAP_CHANGE;
            }
            break;
        case WAIT_GUILD_MENU:
            if (!MenuManager::GetInstance()->GetMode()) {
                mState = WAIT_MAP_CHANGE;
            }
            break;
        case WAIT_SHOP_MENU:
            if (game->mMode != 6) {
                mState = WAIT_MAP_CHANGE;
            }
            break;
        case WAIT_MULTI_START:
            if (game->mMode != 6) {
                mState = WAIT_MAP_CHANGE;
            }
            break;
        case WAIT_MULTI_LOTIN:
            if (game->mMode != 6) {
                mState = WAIT_MAP_CHANGE;
            }
            break;
        case WAIT_BRANCH:
            if (MainEffect()->mBranch == -1) {
                resume = true;
            }
            break;
        case WAIT_QUEST_VIEW:
            if (game->mMode != 6 && game->mMode != 7) {
                resume = true;
            }
            break;
        case WAIT_UNIT_ALPHA: {
            cCharacter *character = gCharacterManager->GetCharacter(mWaitId);
            if (character->mAlphaTime == character->mAlphaDuration) {
                resume = true;
            }
            break;
        }
        case WAIT_2D_EFFECT:
            if (MainEffect()->mEffectId == -1) {
                resume = true;
            }
            break;
    }
    if (resume) {
        mState = READY;
        lua_resume(mLua.mState, 0);
    }
}

void CAdvScript::Start(const char *file) {
    cTaskManager::GetInstance()->mHalfFrameRate = false;
    for (s32 i = 0; i < 3; i++) {
        cCharacter *character = gCharacterManager->GetCharacter(i);
        if (character) {
            character->Stand();
        }
        s32 map = gGameData->mMapType;
        if ((map < 67 || map > 69) && map != 74) {
            gGameData->SaveConditions(i);
        }
    }
    for (s32 i = 0; i < 13; i++) {
        cCell3DCharacter *character = static_cast<cCell3DCharacter *>(gCharacterManager->GetCharacter(i));
        if (character) {
            character->ClearDamageNumbers();
        }
    }
    SkillManager::GetInstance()->StopAll();
    EffectManager::GetInstance()->RemoveSkillEffects();
    memset(mCallback, 0, sizeof(mCallback));
    strcpy(CAdvManager::GetInstance()->mScriptFile, file);
    mLua.LoadFile(file);
    mActive = 1;
    MenuManager::GetInstance()->CancelSkill(true);
}

void CAdvScript::WaitDecide() {
    mState = WAIT_DECIDE;
}

void CAdvScript::MoveCamera(fx32 duration, fx32 x, fx32 y, fx32 z) {
    mMoveDuration = duration;
    mMoveTime     = mMoveDuration;
    mCameraPath[0].Set(gGameData->mCamera.mPosition);
    mCameraPath[1].Set(x, y, z);
}

void CAdvScript::ShakeCamera(fx32 duration, fx32 strength) {
    if (duration >= 0) {
        mLoopShake = false;
        mShakeTime = duration;
    } else {
        mLoopShake = true;
        mShakeTime = FX32_CONST(2);
    }
    mShakeStrength = strength;
}

int Lua_LoadMesData(lua_State *state) {
    LuaScript lua(state);
    const char *name = lua.GetString(1);
    AdvMessage()->LoadMesData(name);
    return 0;
}

int Lua_UnloadMesData(lua_State *state) {
    LuaScript lua(state);
    AdvMessage()->UnloadMesData();
    return 0;
}

int Lua_SetMes(lua_State *state) {
    LuaScript lua(state);
    s32 arg = lua.GetCount() == 2 ? lua.GetInt(2) : 0;
    s32 id  = lua.GetInt(1);
    AdvMessage()->SetMes(id, arg);
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_MESSAGE;
    return lua.Yield();
}

int Lua_SetMesAsync(lua_State *state) {
    LuaScript lua(state);
    s32 arg = lua.GetCount() == 2 ? lua.GetInt(2) : 0;
    s32 id  = lua.GetInt(1);
    AdvMessage()->SetMes(id, arg);
    return 0;
}

int Lua_ClearMes(lua_State *state) {
    LuaScript lua(state);
    AdvMessage()->ClearMes();
    return 0;
}

int Lua_GetTreasure(lua_State *state) {
    LuaScript lua(state);
    s32 count     = lua.GetCount();
    ItemType type = (ItemType) lua.GetInt(1);
    s32 id        = lua.GetInt(2);
    s32 quantity  = lua.GetInt(3);
    bool show     = count == 3 ? true : lua.GetBool(4);
    if (show) {
        MainEffect()->ShowTreasure(type, id, quantity);
        CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_MESSAGE;
        return lua.Yield();
    }
    const char *name = cItemDatabase::GetInstance()->GetItem(type, id)->GetName();
    if (Inventory::GetInstance()->AddItem(type, id, quantity, true, true)) {
        static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())->ShowMessage(2, name, 0);
    } else {
        static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())->ShowMessage(10, name, 0);
    }
    return 0;
}

int Lua_SetBranch(lua_State *state) {
    LuaScript lua(state);
    s32 branch            = lua.GetInt(1);
    MainEffect()->mBranch = branch;
    return 0;
}

int Lua_SetBranchSelect(lua_State *state) {
    LuaScript lua(state);
    switch (lua.GetInt(1)) {
        case 0:
            MainEffect()->mBranch = 2;
            MainEffect()->SetBranchSelect(2);
            break;
        case 1:
            MainEffect()->mBranch = 3;
            MainEffect()->SetBranchSelect(3);
            break;
        case 2:
            MainEffect()->mBranch = 4;
            MainEffect()->SetBranchSelect(4);
            break;
    }
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_BRANCH;
    return lua.Yield();
}

int Lua_GetBranchResult(lua_State *state) {
    LuaScript lua(state);
    lua.PushInt(MainEffect()->mBranchResult);
    return 1;
}

int Lua_RegistTalkInfo(lua_State *state) {
    LuaScript lua(state);
    s32 count        = lua.GetCount();
    const char *name = lua.GetString(1);
    s32 id           = (s32) lua_tonumber(lua.mState, 2);
    fx32 offsetY     = count < 3 ? FX32_CONST(104) : lua.GetFixed(3);
    fx32 offsetX     = count < 4 ? 0 : lua.GetFixed(4);

    CAdvManager::GetInstance()->mMessage->RegisterTalkInfo(name, id, offsetY, offsetX);
    return 0;
}

int Lua_RegistTalkInfoL(lua_State *state) {
    LuaScript lua(state);
    s32 count = lua.GetCount();
    const char *names[3];
    names[0]             = lua.GetString(1);
    names[1]             = lua.GetString(2);
    names[2]             = lua.GetString(3);
    s32 id               = lua.GetInt(4);
    fx32 offsetY         = count < 5 ? FX32_CONST(104) : lua.GetFixed(5);
    fx32 offsetX         = count < 6 ? 0 : lua.GetFixed(6);
    s32 language         = Language();
    CAdvManager *manager = CAdvManager::GetInstance();
    manager->mMessage->RegisterTalkInfo(names[language], id, offsetY, offsetX);
    return 0;
}

int Lua_ClearTalkInfo(lua_State *state) {
    LuaScript lua(state);
    if (!lua.GetCount()) {
        AdvMessage()->ClearTalkInfo();
    } else {
        const char *name = lua.GetString(1);
        CAdvManager::GetInstance()->mMessage->RegisterTalkInfo(name, -1, FX32_CONST(100), 0);
    }
    return 0;
}

int Lua_ClearTalkInfoL(lua_State *state) {
    LuaScript lua(state);
    s32 count = lua.GetCount();
    const char *names[3];
    names[0] = lua.GetString(1);
    names[1] = lua.GetString(2);
    names[2] = lua.GetString(3);
    if (count == 3) {
        s32 language         = gGameData->mLanguage;
        CAdvManager *manager = CAdvManager::GetInstance();
        manager->mMessage->RegisterTalkInfo(names[language], -1, FX32_CONST(100), 0);
    }
    return 0;
}

int Lua_SetUnitNameID(lua_State *state) {
    LuaScript lua(state);
    s32 id                    = lua.GetInt(1);
    AdvMessage()->mUnitNameId = id;
    return 0;
}

int Lua_SetLoadUnitExtraFlag(lua_State *state) {
    LuaScript lua(state);
    gGameData->mLoadUnitExtra = lua.GetBool(1);
    return 0;
}

int Lua_Pass(lua_State *state) {
    LuaScript lua(state);
    return lua.Yield();
}

int Lua_WaitDecide(lua_State *state) {
    LuaScript lua(state);
    AdvScript()->WaitDecide();
    return lua.Yield();
}

int Lua_WaitMes(lua_State *state) {
    LuaScript lua(state);
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_MESSAGE;
    return lua.Yield();
}

int Lua_WaitFrame(lua_State *state) {
    LuaScript lua(state);
    fx32 time          = lua.GetFixed(1);
    CAdvScript *script = AdvScript();
    script->mState     = CAdvScript::WAIT_TIME;
    script->mWaitTime  = time;
    return lua.Yield();
}

int Lua_WaitTime(lua_State *state) {
    LuaScript lua(state);
    fx32 time          = FX32_CONST(60 * lua_tonumber(lua.mState, 1));
    CAdvScript *script = AdvScript();
    script->mState     = CAdvScript::WAIT_TIME;
    script->mWaitTime  = time;
    return lua.Yield();
}

int Lua_GoToWorldMap(lua_State *state) {
    LuaScript lua(state);
    gFieldController->ChangeMap(GameData::MAP_WORLD, 0, 0, 0);
    gGameData->mMapPoint                        = lua.GetInt(1);
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_MAP_CHANGE;
    return lua.Yield();
}

int Lua_ChangeMap(lua_State *state) {
    LuaScript lua(state);
    s32 position = lua.GetInt(3);
    s32 number   = lua.GetInt(2);
    s32 type     = lua.GetInt(1);
    gFieldController->ChangeMap(type, number, position, 0);
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_MAP_CHANGE;
    return lua.Yield();
}

int Lua_ChangeMapDefaultPos(lua_State *state) {
    LuaScript lua(state);
    s32 position = lua.GetInt(3);
    s32 number   = lua.GetInt(2);
    s32 type     = lua.GetInt(1);
    gFieldController->ChangeMap(type, number, position, 0);
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_MAP_CHANGE;
    gFieldController->mDefaultPosition          = true;
    return lua.Yield();
}

int Lua_GetMapPos(lua_State *state) {
    LuaScript lua(state);
    s32 id            = lua.GetInt(1);
    VecFx32 *position = &CMapScript::GetInstance()->mPositions[id];
    lua.PushFloat(FX_FX32_TO_F32(position->x));
    lua.PushFloat(FX_FX32_TO_F32(position->y));
    lua.PushFloat(FX_FX32_TO_F32(position->z));
    return 3;
}

int Lua_ChangeScript(lua_State *state) {
    LuaScript lua(state);
    const char *name   = lua.GetString(1);
    CAdvScript *script = AdvScript();
    strcpy(script->mFile, name);
    script->mState = CAdvScript::CHANGE_SCRIPT;
    return 0;
}

int Lua_StartMapMotion(lua_State *state) {
    LuaScript lua(state);
    s32 id = lua.GetInt(1);
    cMap::GetInstance()->StartMotion(id);
    return 0;
}

int Lua_StopMapMotion(lua_State *state) {
    LuaScript lua(state);
    s32 id = lua.GetInt(1);
    cMap::GetInstance()->StopMotion(id);
    return 0;
}

int Lua_WaitMapMotion(lua_State *state) {
    LuaScript lua(state);
    s32 id             = lua.GetInt(1);
    CAdvScript *script = AdvScript();
    script->mState     = CAdvScript::WAIT_MAP_MOTION;
    script->mWaitId    = id;
    // Original bug: without lua.Yield(), the script continues at once. The other functions that wait return it.
    return 0;
}

int Lua_DispExtraCharacter(lua_State *state) {
    LuaScript lua(state);
    bool show = lua.GetBool(1);
    for (s32 i = 3; i < 32; ++i) {
        cCharacter *character = gCharacterManager->GetCharacter(i);
        if (character) {
            if (show) {
                character->ClearFlag(cCharacter::FLAG_HIDDEN);
                if (!(character->mStats.mSettings.mEnemyFlags & 0x20)) {
                    character->ClearFlag(cCharacter::FLAG_SHADOW_HIDDEN);
                }
            } else {
                character->mFlags = (character->mFlags & ~1) | 1;
                character->SetFlag(cCharacter::FLAG_SHADOW_HIDDEN);
            }
        }
    }
    return 0;
}

int Lua_DeleteAllEnemy(lua_State *state) {
    LuaScript lua(state);
    for (s32 i = 3; i < 13; ++i) {
        gCharacterManager->DeleteCharacter(i);
    }
    CMapScript::GetInstance()->mSpawned = 0;
    gGameData->mFlags->Set(GameData::FLAG_NO_SPAWNS);
    return 0;
}

static inline s32 LocalId() {
    s32 id = 0;
    if (Multiplayer::GetInstance()) {
        id = Multiplayer::GetInstance()->GetLocalId();
    }
    return id;
}

static inline void ChangeDungeonMap(GameData *game, FieldController *field) {
    MenuManager::GetInstance()->RefreshFieldMenus();
    game->mDungeonNo = game->mStart;
    field->ChangeMap(game->mDungeonType, game->mAreas[game->mDungeonNo], 0, 0);
    MenuManager::GetInstance()->GetSubMenu()->mState  = 5;
    MenuManager::GetInstance()->GetMainMenu()->mState = 5;
    CAdvManager::GetInstance()->mScript->mState       = CAdvScript::WAIT_MAP_CHANGE;
}

int Lua_EnterMultiDungeon(lua_State *state) {
    LuaScript lua(state);
    GameData *game         = gGameData;
    FieldController *field = gFieldController;
    BOOL multi             = false;
    if (Multiplayer::GetInstance()) {
        multi = true;
        if (Multiplayer::GetInstance()->mMode != Multiplayer::MODE_LOCAL &&
            Multiplayer::GetInstance()->mMode != Multiplayer::MODE_WIFI) {
            multi = false;
        }
    }
    if (!multi) {
        if (game->mFlags->Test(GameData::FLAG_RETURN_TO_TOWER_LOBBY)) {
            field->SetUnitSlot(0);
            field->ResetOffset();
            game->mCamera.mUnit = 0;
            game->mCamera.mMode = 0;
            game->ResetMultiDungeon();
            cVecFx32 origin(0, 0, 0);
            gCharacterManager->GetCharacter(0)->MoveTo(origin);
            field->ChangeMap(GameData::MAP_TOWER_LOBBY, 0, -1, 0);
            MenuManager::GetInstance()->GetSubMenu()->mState  = 5;
            MenuManager::GetInstance()->GetMainMenu()->mState = 5;
            if (gGameData->GetDungeonSyncPhase()) {
                gGameData->SetDungeonSyncPhase(GameData::DUNGEON_SYNC_NONE);
            }
            game->mFlags->Clear(GameData::FLAG_RETURN_TO_TOWER_LOBBY);
        } else {
            cMap::CreateMultiDungeon();
            gCharacterManager->CreateLocalParty();
            ChangeDungeonMap(game, field);
        }
    } else {
        field->SetUnitSlot(LocalId());
        field->ResetOffset();
        game->mCamera.mUnit = LocalId();
        game->mCamera.mMode = 0;
        gCharacterManager->CreateNetworkParty(1);
        ChangeDungeonMap(game, field);
    }
    return lua.Yield();
}

int Lua_GetMultiDungeonEnd(lua_State *state) {
    LuaScript lua(state);
    s8 floor = gGameData->mFloor;
    if (floor == 127) {
        lua.PushInt(1);
        return 1;
    }
    if (floor == 126) {
        lua.PushInt(2);
        return 1;
    }
    lua.PushInt(0);
    return 1;
}

int Lua_MultiStart(lua_State *state) {
    LuaScript lua(state);
    GameData *game = gGameData;
    MenuManager::GetInstance();
    switch (lua.GetInt(1)) {
        case 0:
            game->mFloor = 0;
            MenuManager::GetInstance()->ChangeMenus(45, 7);
            game->mMultiplayerMode = Multiplayer::MODE_LOCAL;
            game->CopyPartyIds();
            break;
        case 1: {
            game->mFloor           = 0;
            game->mMultiplayerMode = Multiplayer::MODE_WIFI;
            game->CopyPartyIds();
            u8 slot = game->mSaveSlot;
            // Original bug: both exits release this with the array deallocator, but it is not an array.
            SaveData *buffer = new(0, NULL, 0) SaveData;
            memset(buffer, 0, sizeof(SaveData));
            game->mSaveData = buffer;
            s32 request     = slot == 0 ? 3 : 5;
            SaveManager::GetInstance()->Start(request);
            while (SaveManager::GetInstance()->mOperation != SaveManager::IDLE) {
                SaveManager::GetInstance()->Update();
            }
            SaveManager::Result result = SaveManager::GetInstance()->mResult;
            if (result == SaveManager::SUCCESS || result == SaveManager::INVALID) {
                MenuManager::GetInstance()->SetMode(28);
            } else if (result == SaveManager::EMPTY) {
                MenuManager::GetInstance()->SetMode(29);
            } else {
                MenuManager::GetInstance()->mReturnMenuId = 51;
                MenuManager::GetInstance()->mFieldTextId  = 17;
                if (buffer) {
                    delete[] buffer;
                }
                MenuManager::GetInstance()->ChangeMenus(28, 7);
                break;
            }
            MenuManager::GetInstance()->mItemId       = slot;
            MenuManager::GetInstance()->mReturnMenuId = 51;
            MenuManager::GetInstance()->mFieldTextId  = 17;
            if (buffer) {
                delete[] buffer;
            }
            MenuManager::GetInstance()->ChangeMenus(25, 7);
            break;
        }
        case 2:
            MenuManager::GetInstance()->ChangeMenus(49, 7);
            break;
        case 3:
            MenuManager::GetInstance()->ChangeMenus(50, 7);
            break;
        case 4:
            gCharacterManager->SaveUnit(0);
            gCharacterManager->CreateNetworkUnit(0);
            gCharacterManager->CopyLeaderAbilities(0);
            game->CopyPartyIds();
            gCharacterManager->CreateLocalParty();
            game->mFloor = 0;
            MenuManager::GetInstance()->ChangeMenus(46, 7);
            break;
        case 5: {
            cCharacterManager *manager = gCharacterManager;
            Multiplayer::GetInstance();
            for (s32 i = 0; i < 3; i++) {
                cCharacter *character = manager->GetCharacter(i);
                if (character && character->mStats.mSettings.mBits.mDead) {
                    character->mStats.SetDead(true);
                    character->Revive(character->mStats.GetMaxHp(), true);
                }
            }
            MenuManager::GetInstance()->ChangeMenus(59, 7);
            break;
        }
        case 6:
            MenuManager::GetInstance()->ChangeMenus(48, 7);
            break;
    }
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_MULTI_START;
    return lua.Yield();
}

int Lua_MultiLotin(lua_State *state) {
    LuaScript lua(state);
    MenuManager::GetInstance()->ChangeMenus(47, 7);
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_MULTI_LOTIN;
    return lua.Yield();
}

int Lua_ExitChatMultiDungeon(lua_State *state) {
    LuaScript lua(state);
    gGameData->mFloor = 0;
    s32 id            = LocalId();
    gCharacterManager->RestoreParty(id);
    MenuManager::GetInstance()->RefreshFieldMenus();
    Multiplayer::GetInstance()->DisconnectWifi();
    MenuManager::GetInstance()->mFieldTextId = 18;
    MenuManager::GetInstance()->ChangeMenus(56, 7);
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_MULTI_START;
    return lua.Yield();
}

int Lua_EventCameraMode(lua_State *state) {
    LuaScript lua(state);
    gGameData->mCamera.mMode = 1;
    return 0;
}

int Lua_CharCameraMode(lua_State *state) {
    LuaScript lua(state);
    gGameData->mCamera.mUnit = lua.GetInt(1);
    gGameData->mCamera.mMode = 0;
    return 0;
}

int Lua_SetCameraPos(lua_State *state) {
    LuaScript lua(state);
    VecFx32 pos;
    pos.x = lua.GetFixed(1);
    pos.y = lua.GetFixed(2);
    pos.z = lua.GetFixed(3);
    gGameData->mCamera.mPosition.Set(pos);
    return 0;
}

int Lua_GetCameraPos(lua_State *state) {
    LuaScript lua(state);
    VecFx32 pos = gGameData->mCamera.mPosition;
    lua.PushFloat(FX_FX32_TO_F32(pos.x));
    lua.PushFloat(FX_FX32_TO_F32(pos.y));
    lua.PushFloat(FX_FX32_TO_F32(pos.z));
    return 3;
}

int Lua_ChangeCameraDist(lua_State *state) {
    LuaScript lua(state);
    s32 count = lua.GetCount();
    if (count == 1) {
        u16 distance = lua.GetInt(1);
        gGameData->ChangeCameraDistance(distance, 0);
    } else if (count == 2) {
        s32 arg      = lua.GetInt(2);
        u16 distance = lua.GetInt(1);
        gGameData->ChangeCameraDistance(distance, arg);
    }
    return 0;
}

int Lua_GetCameraDist(lua_State *state) {
    LuaScript lua(state);
    lua.PushInt(gGameData->mCamera.mDistance);
    return 1;
}

int Lua_WaitCameraDist(lua_State *state) {
    LuaScript lua(state);
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_CAMERA_DISTANCE;
    return lua.Yield();
}

int Lua_MoveCamera(lua_State *state) {
    LuaScript lua(state);
    s32 count     = lua.GetCount();
    fx32 duration = lua.GetFixed(1);
    fx32 x        = lua.GetFixed(2);
    fx32 y        = lua.GetFixed(3);
    fx32 z        = lua.GetFixed(4);
    bool relative = count == 4 ? false : lua.GetBool(5);
    if (relative) {
        VecFx32 pos = gGameData->mCamera.mPosition;
        x += pos.x;
        y += pos.y;
        z += pos.z;
    }
    CAdvManager::GetInstance()->mScript->MoveCamera(duration, x, y, z);
    return 0;
}

int Lua_WaitMoveCamera(lua_State *state) {
    LuaScript lua(state);
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_CAMERA_MOVE;
    return lua.Yield();
}

int Lua_ShakeCamera(lua_State *state) {
    LuaScript lua(state);
    AdvScript()->ShakeCamera(lua.GetFixed(1), lua.GetFixed(2));
    return 0;
}

int Lua_WaitShakeCamera(lua_State *state) {
    LuaScript lua(state);
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_CAMERA_SHAKE;
    return lua.Yield();
}

int Lua_LoadUnit(lua_State *state) {
    LuaScript lua(state);
    s32 count = lua.GetCount();
    s32 type  = lua.GetInt(1);
    u8 id     = lua.GetInt(2);
    s32 slot;
    if (count == 2) {
        slot = gCharacterManager->LoadUnit(type, id, 2, NULL);
    } else if (count == 3) {
        s32 arg = lua.GetInt(3);
        slot    = gCharacterManager->LoadUnit(type, id, arg, NULL);
    } else if (count == 4) {
        CharacterAppearance appearance;
        appearance.mUnitId     = static_cast<CharacterAppearance::UnitId>(lua.GetInt(1));
        appearance.mJob        = lua.GetInt(2);
        appearance.mHead       = lua.GetInt(3);
        appearance.mPalette    = lua.GetInt(4);
        appearance.mWeapon     = 0xFFFF;
        appearance.mHeadgear   = 0xFFFF;
        appearance.mShield     = 0xFFFF;
        appearance.mSize       = 1;
        appearance.mWeaponType = 0;
        slot                   = gCharacterManager->LoadUnit(type, id, 2, &appearance);
    } else {
        CharacterAppearance appearance;
        appearance.mJob        = lua.GetInt(2);
        appearance.mHead       = lua.GetInt(3);
        appearance.mPalette    = lua.GetInt(4);
        s32 arg                = lua.GetInt(5);
        appearance.mWeapon     = 0xFFFF;
        appearance.mHeadgear   = 0xFFFF;
        appearance.mShield     = 0xFFFF;
        appearance.mSize       = 1;
        appearance.mWeaponType = 0;
        slot                   = gCharacterManager->LoadUnit(type, id, arg, &appearance);
    }
    lua.PushInt(slot);
    return 1;
}

int Lua_UnloadUnit(lua_State *state) {
    LuaScript lua(state);
    u8 slot = lua.GetInt(1);
    gCharacterManager->DeleteCharacter(slot);
    return 0;
}

int Lua_SearchUnitID(lua_State *state) {
    LuaScript lua(state);
    s32 count = lua.GetCount();
    if (count == 1) {
        s32 type                   = lua.GetInt(1);
        s32 slot                   = -1;
        cCharacterManager *manager = gCharacterManager;
        for (s32 i = 0; i < 32; ++i) {
            cCharacter *character = manager->GetCharacter(i);
            if (character) {
                CharacterAppearance appearance = character->GetAppearance();
                if (appearance.mUnitId == type) {
                    slot = i;
                    break;
                }
            }
        }
        lua.PushInt(slot);
        return 1;
    }
    s32 type  = lua.GetInt(1);
    s32 job   = lua.GetInt(2);
    s32 limit = count > 2 ? lua.GetInt(3) : 1;
    s32 found = 0;
    for (s32 i = 0; i < 32; ++i) {
        cCharacter *character = gCharacterManager->GetCharacter(i);
        if (character) {
            CharacterAppearance appearance = character->GetAppearance();
            if (appearance.mUnitId == type && appearance.mJob == job) {
                lua.PushInt(i);
                if (++found >= limit) {
                    break;
                }
            }
        }
    }
    for (; found < limit; ++found) {
        lua.PushInt(-1);
    }
    return limit;
}

int Lua_SetUnitDisp(lua_State *state) {
    LuaScript lua(state);
    s32 slot                                             = lua.GetInt(1);
    bool enabled                                         = lua.GetBool(2);
    gCharacterManager->GetCharacter(slot)->mBits.mHidden = !enabled;
    if (enabled == true || !(gCharacterManager->GetCharacter(slot)->mStats.mSettings.mEnemyFlags & 0x20)) {
        gCharacterManager->GetCharacter(slot)->mBits.mShadowHidden = !enabled;
    }
    return 0;
}

int Lua_SetUnitShadowDisp(lua_State *state) {
    LuaScript lua(state);
    s32 slot              = lua.GetInt(1);
    bool enabled          = lua.GetBool(2);
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    if (enabled == true || !(character->mStats.mSettings.mEnemyFlags & 0x20)) {
        gCharacterManager->GetCharacter(slot)->mBits.mShadowHidden = !enabled;
    }
    return 0;
}

int Lua_SetUnitFloor(lua_State *state) {
    LuaScript lua(state);
    s32 slot                                                = lua.GetInt(1);
    bool enabled                                            = lua.GetBool(2);
    gCharacterManager->GetCharacter(slot)->mBits.mNoFloor   = !enabled;
    gCharacterManager->GetCharacter(slot)->mBits.mNoGravity = !enabled;
    return 0;
}

int Lua_SetUnitPos(lua_State *state) {
    LuaScript lua(state);
    cVecFx32 pos;
    s32 slot = lua.GetInt(1);
    if (slot == -1) {
        slot = LocalId();
    }
    pos.x = lua.GetFixed(2);
    pos.y = lua.GetFixed(3);
    pos.z = lua.GetFixed(4);
    gCharacterManager->GetCharacter(slot)->MoveTo(pos);
    return 0;
}

int Lua_GetUnitPos(lua_State *state) {
    LuaScript lua(state);
    VecFx32 pos = gCharacterManager->GetCharacter(lua.GetInt(1))->GetPosition();
    lua.PushFloat(FX_FX32_TO_F32(pos.x));
    lua.PushFloat(FX_FX32_TO_F32(pos.y));
    lua.PushFloat(FX_FX32_TO_F32(pos.z));
    return 3;
}

int Lua_SetUnitOffset(lua_State *state) {
    LuaScript lua(state);
    cVecFx32 pos;
    s32 slot = lua.GetInt(1);
    if (slot == -1) {
        slot = LocalId();
    }
    pos.x                 = lua.GetFixed(2);
    pos.y                 = lua.GetFixed(3);
    pos.z                 = lua.GetFixed(4);
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    character->mOffset.x  = pos.x;
    character->mOffset.y  = pos.y;
    character->mOffset.z  = pos.z;
    return 0;
}

int Lua_GetUnitOffset(lua_State *state) {
    LuaScript lua(state);
    VecFx32 pos = gCharacterManager->GetCharacter(lua.GetInt(1))->mOffset;
    lua.PushFloat(FX_FX32_TO_F32(pos.x));
    lua.PushFloat(FX_FX32_TO_F32(pos.y));
    lua.PushFloat(FX_FX32_TO_F32(pos.z));
    return 3;
}

int Lua_SetUnitDir(lua_State *state) {
    LuaScript lua(state);
    u16 direction = lua.GetInt(2);
    u16 angle     = 0;
    switch (direction) {
        case 0:
            angle = 0xE000;
            break;
        case 1:
            angle = 0x2000;
            break;
        case 2:
            angle = 0x6000;
            break;
        case 3:
            angle = 0xA000;
            break;
        case 4:
            angle = 0x8000;
            break;
        case 5:
            angle = 0x0000;
            break;
        case 6:
            angle = 0x4000;
            break;
        case 7:
            angle = 0xC000;
            break;
    }
    gCharacterManager->GetCharacter(lua.GetInt(1))->SetDirection(angle);
    return 0;
}

int Lua_GetUnitDir(lua_State *state) {
    LuaScript lua(state);
    s32 slot = lua.GetInt(1);
    s32 direction;
    if (slot == LocalId()) {
        direction = cCharacter::Direction8(gCharacterManager->GetCharacter(slot)->mDirection);
    } else {
        direction = cCharacter::Direction4(gCharacterManager->GetCharacter(slot)->mDirection);
    }
    lua.PushInt(direction);
    return 1;
}

int Lua_MoveUnit(lua_State *state) {
    LuaScript lua(state);
    s32 count = lua.GetCount();
    s32 slot  = lua.GetInt(1);
    cVecFx32 pos;
    pos.x         = lua.GetFixed(2);
    pos.y         = lua.GetFixed(3);
    pos.z         = lua.GetFixed(4);
    bool relative = count == 4 ? false : lua.GetBool(5);
    if (relative) {
        pos.Add(gCharacterManager->GetCharacter(slot)->GetPosition());
    }
    cCharacter *character      = gCharacterManager->GetCharacter(slot);
    character->mEventMoveState = 1;
    if (character->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY) {
        character->mUnk_3AC = 0;
        static_cast<cAction *>(character)->Move(pos, FX32_CONST(10), false, true, false);
    } else {
        Network::GetInstance()->SendMove(slot, pos);
    }
    return 0;
}

int Lua_WaitMoveUnit(lua_State *state) {
    LuaScript lua(state);
    s32 slot           = lua.GetInt(1);
    CAdvScript *script = AdvScript();
    script->mState     = CAdvScript::WAIT_UNIT_MOVE;
    script->mWaitId    = slot;
    return lua.Yield();
}

int Lua_SetUnitThink(lua_State *state) {
    LuaScript lua(state);
    s32 value = lua.GetInt(2);
    dynamic_cast<cAction *>(gCharacterManager->GetCharacter(lua.GetInt(1)))->SetThink(value);
    return 0;
}

int Lua_StartEmotion(lua_State *state) {
    LuaScript lua(state);
    s32 count = lua.GetCount();
    if (count == 2) {
        static_cast<cCell3DCharacter *>(gCharacterManager->GetCharacter(lua.GetInt(1)))
            ->StartEmotion(lua.GetInt(2), 0, 0, 0, 0, 1);
    } else if (count == 3) {
        static_cast<cCell3DCharacter *>(gCharacterManager->GetCharacter(lua.GetInt(1)))
            ->StartEmotion(lua.GetInt(2), 0, lua.GetFixed(3) / 256, 0, 0, 1);
    } else if (count == 4) {
        static_cast<cCell3DCharacter *>(gCharacterManager->GetCharacter(lua.GetInt(1)))
            ->StartEmotion(lua.GetInt(2), 0, lua.GetFixed(3) / 256, 0, lua.GetBool(4), 1);
    } else {
        static_cast<cCell3DCharacter *>(gCharacterManager->GetCharacter(lua.GetInt(1)))
            ->StartEmotion(lua.GetInt(2), 0, lua.GetFixed(3) / 256, lua.GetFixed(5) / 256, lua.GetBool(4), 1);
    }
    return 0;
}

int Lua_StartAutoEmotion(lua_State *state) {
    LuaScript lua(state);
    s32 count = lua.GetCount();
    if (count == 3) {
        static_cast<cCell3DCharacter *>(gCharacterManager->GetCharacter(lua.GetInt(1)))
            ->StartEmotion(lua.GetInt(2), lua.GetFixed(3) * 60, 0, 0, 0, 1);
    } else if (count == 4) {
        static_cast<cCell3DCharacter *>(gCharacterManager->GetCharacter(lua.GetInt(1)))
            ->StartEmotion(lua.GetInt(2), lua.GetFixed(3) * 60, lua.GetFixed(4) / 256, 0, 0, 1);
    } else if (count == 5) {
        static_cast<cCell3DCharacter *>(gCharacterManager->GetCharacter(lua.GetInt(1)))
            ->StartEmotion(lua.GetInt(2), lua.GetFixed(3) * 60, lua.GetFixed(4) / 256, 0, lua.GetBool(5), 1);
    } else {
        static_cast<cCell3DCharacter *>(gCharacterManager->GetCharacter(lua.GetInt(1)))
            ->StartEmotion(lua.GetInt(2), lua.GetFixed(3) * 60, lua.GetFixed(4) / 256, lua.GetFixed(6) / 256, lua.GetBool(5),
                           1);
    }
    return 0;
}

int Lua_EndEmotion(lua_State *state) {
    LuaScript lua(state);
    static_cast<cCell3DCharacter *>(gCharacterManager->GetCharacter(lua.GetInt(1)))->EndEmotion();
    return 0;
}

int Lua_SetUnitMotion(lua_State *state) {
    LuaScript lua(state);
    const s32 motions[]   = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18};
    s32 motion            = motions[lua.GetInt(2)];
    cCharacter *character = gCharacterManager->GetCharacter(lua.GetInt(1));
    if (character->GetAppearance().mKind == CharacterAppearance::KIND_NPC && character->GetAppearance().mJob == 58 &&
        motion == 14) {
        gSoundManager->PlaySound(44, -1);
    }
    if (character->GetAppearance().mKind == CharacterAppearance::KIND_HUMAN_NPC ||
        character->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER) {
        if (character->GetAppearance().mWeapon == 0xFFFF) {
            if (motion == cCharacter::MOTION_ATTACK_2) {
                motion = cCharacter::MOTION_ATTACK_1;
            }
        } else if (!character->IsMotionLoaded(motion, 4)) {
            if (motion == cCharacter::MOTION_ATTACK_1) {
                motion = cCharacter::MOTION_ATTACK_2;
            } else if (motion == cCharacter::MOTION_ATTACK_2) {
                motion = cCharacter::MOTION_ATTACK_1;
            }
        }
    }
    gCharacterManager->GetCharacter(lua.GetInt(1))->ClearFlag(cCharacter::FLAG_FIX_MOTION);
    gCharacterManager->GetCharacter(lua.GetInt(1))->PlayMotion(motion, FX32_ONE);
    gCharacterManager->GetCharacter(lua.GetInt(1))->SetFlag(cCharacter::FLAG_FIX_MOTION);
    return 0;
}

int Lua_WaitUnitMotion(lua_State *state) {
    LuaScript lua(state);
    s32 slot           = lua.GetInt(1);
    CAdvScript *script = AdvScript();
    script->mState     = CAdvScript::WAIT_UNIT_MOTION;
    script->mWaitId    = slot;
    return lua.Yield();
}

int Lua_SetUnitFixMotionFlag(lua_State *state) {
    LuaScript lua(state);
    bool fix                                                         = lua.GetBool(2);
    gCharacterManager->GetCharacter(lua.GetInt(1))->mBits.mFixMotion = fix;
    return 0;
}

int Lua_SetUnitScriptFile(lua_State *state) {
    LuaScript lua(state);
    const char *name = lua.GetString(2);
    strcpy(gCharacterManager->GetCharacter(lua.GetInt(1))->mScriptFile, name);
    return 0;
}

int Lua_GetUnitName(lua_State *state) {
    LuaScript lua(state);
    lua_pushstring(lua.mState, gCharacterManager->GetCharacter(lua.GetInt(1))->mName);
    return 1;
}

int Lua_AddTrust(lua_State *state) {
    LuaScript lua(state);
    cCharacter *character = gCharacterManager->GetCharacter(lua.GetInt(1));
    s32 value             = lua.GetInt(2);
    CharacterStats *stats = &character->mStats;
    stats->SetTrust(stats->mSettings.mTrust + value);
    return 0;
}

int Lua_SetTrustLv(lua_State *state) {
    LuaScript lua(state);
    cCharacter *character = gCharacterManager->GetCharacter(lua.GetInt(1));
    s32 value             = lua.GetInt(2);
    character->mStats.SetTrustLevel(value);
    return 0;
}

int Lua_SetEventMoveSpeedRate(lua_State *state) {
    LuaScript lua(state);
    fx32 rate                                                           = lua.GetFixed(2);
    gCharacterManager->GetCharacter(lua.GetInt(1))->mEventMoveSpeedRate = rate;
    return 0;
}

int Lua_LoadParts(lua_State *state) {
    LuaScript lua(state);
    s32 arg = lua.GetInt(3);
    s32 id  = lua.GetInt(2);
    gCharacterManager->GetCharacter(lua.GetInt(1))->LoadParts(id, arg);
    return 0;
}

int Lua_UnloadParts(lua_State *state) {
    LuaScript lua(state);
    s32 arg = lua.GetInt(2);
    gCharacterManager->GetCharacter(lua.GetInt(1))->UnloadParts(arg);
    return 0;
}

int Lua_JobChange(lua_State *state) {
    LuaScript lua(state);
    s32 job  = lua.GetInt(2);
    s32 slot = lua.GetInt(1);
    gCharacterManager->JobChange(slot, job);
    return 0;
}

int Lua_ChkUnarmAllEquipment(lua_State *state) {
    LuaScript lua(state);
    s32 slot = lua.GetInt(1);
    lua.PushBool(Inventory::GetInstance()->CanUnequipAll(slot));
    return 1;
}

int Lua_SetUnitAlpha(lua_State *state) {
    LuaScript lua(state);
    s32 count             = lua.GetCount();
    u8 alpha              = (lua.GetFixed(2) * 31) >> FX32_SHIFT;
    cCharacter *character = gCharacterManager->GetCharacter(lua.GetInt(1));
    if (count == 2) {
        character->mTargetAlpha   = alpha;
        character->mAlphaDuration = 0;
        character->mAlphaTime     = 0;
        character->mStartAlpha    = character->GetAlpha();
    } else {
        fx32 duration             = lua.GetFixed(3);
        character->mTargetAlpha   = alpha;
        character->mAlphaDuration = duration * 60;
        character->mAlphaTime     = 0;
        character->mStartAlpha    = character->GetAlpha();
    }
    return 0;
}

int Lua_AddBaseExp(lua_State *state) {
    LuaScript lua(state);
    s32 count             = lua.GetCount();
    cCharacter *character = gCharacterManager->GetCharacter(lua.GetInt(1));
    if (character) {
        s32 amount = lua.GetInt(2);
        if (count == 2) {
            gCharacterManager->AddExp(character->GetId(), amount, false, true);
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        } else if (count == 3) {
            bool arg = lua.GetBool(3);
            gCharacterManager->AddExp(character->GetId(), amount, false, arg);
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        }
    }
    return 0;
}

int Lua_AddJobExp(lua_State *state) {
    LuaScript lua(state);
    s32 count             = lua.GetCount();
    cCharacter *character = gCharacterManager->GetCharacter(lua.GetInt(1));
    if (character) {
        s32 amount = lua.GetInt(2);
        if (count == 2) {
            gCharacterManager->AddExp(character->GetId(), amount, true, true);
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        } else if (count == 3) {
            bool arg = lua.GetBool(3);
            gCharacterManager->AddExp(character->GetId(), amount, true, arg);
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        }
    }
    return 0;
}

int Lua_SetCursor(lua_State *state) {
    LuaScript lua(state);
    s32 count      = lua.GetCount();
    GameData *game = GetGameData();
    if (count == 1) {
        s32 slot = lua.GetInt(1);
        if (slot != -1) {
            FieldCursor::GetInstance()->SetUnit(slot, 5, true);
            game->mFlags->Set(GameData::FLAG_SCRIPT_CURSOR);
        } else {
            FieldCursor::GetInstance()->Reset();
            game->mFlags->Clear(GameData::FLAG_SCRIPT_CURSOR);
        }
    } else {
        u8 x = lua.GetInt(1);
        u8 y = lua.GetInt(2);
        s32 sequence;
        if (count == 3) {
            switch (lua.GetInt(3)) {
                case 0:
                default:
                    sequence = 6;
                    break;
                case 1:
                    sequence = 4;
                    break;
                case 2:
                    sequence = 7;
                    break;
            }
        } else {
            sequence = 6;
        }
        FieldCursor::GetInstance()->SetPosition(x, y, sequence);
        game->mFlags->Set(GameData::FLAG_SCRIPT_CURSOR);
    }
    return 0;
}

int Lua_WaitUnitAlpha(lua_State *state) {
    LuaScript lua(state);
    s32 slot           = lua.GetInt(1);
    CAdvScript *script = AdvScript();
    script->mState     = CAdvScript::WAIT_UNIT_ALPHA;
    script->mWaitId    = slot;
    return lua.Yield();
}

int Lua_NameEntry(lua_State *state) {
    LuaScript lua(state);
    gGameData->mNameEntryType                   = lua.GetInt(1) + 1;
    gGameData->mMode                            = 8;
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_NAME_ENTRY;
    return lua.Yield();
}

int Lua_GuildMenu(lua_State *state) {
    LuaScript lua(state);
    s32 id = lua.GetInt(1);
    if (id == 0) {
        gGameData->mMode = 9;
    } else if (id == 1) {
        gGameData->mMode = 10;
    } else if (id == 2) {
        gGameData->mMode = 11;
    } else if (id == 3) {
        gGameData->mMode = 15;
    }
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_GUILD_MENU;
    return lua.Yield();
}

int Lua_ShopMenuStart(lua_State *state) {
    LuaScript lua(state);
    s32 type = lua.GetInt(1);
    s32 menu = 43;
    switch (type) {
        case 0:
            menu = 43;
            break;
        case 1:
            menu = 42;
            break;
        case 2:
            menu = 41;
            break;
        case 3:
            menu = 40;
            break;
    }
    MenuManager::GetInstance()->ChangeMenus(menu, 6);
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_SHOP_MENU;
    return lua.Yield();
}

int Lua_GetShopGoodwill(lua_State *state) {
    LuaScript lua(state);
    s32 type = lua.GetInt(1);
    s32 town = lua.GetInt(2);
    s32 value;
    if (type == 0) {
        value = gGameData->GetShopGoodwill(town);
    } else {
        value = gGameData->GetShopGoodwill2(town);
    }
    lua.PushInt(value);
    return 1;
}

int Lua_SetShopGoodwill(lua_State *state) {
    LuaScript lua(state);
    s32 type   = lua.GetInt(1);
    s32 town   = lua.GetInt(2);
    s32 level  = lua.GetInt(3);
    s32 amount = lua.GetInt(4);
    if (type == 0) {
        gGameData->SetShopGoodwill(town, level, amount);
    } else {
        gGameData->SetShopGoodwill2(town, level, amount);
    }
    return 0;
}

int Lua_TownSmithyMenu(lua_State *state) {
    LuaScript lua(state);
    MenuManager::GetInstance()->ChangeMenus(44, 1);
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_SHOP_MENU;
    return lua.Yield();
}

int Lua_GetSmithyResult(lua_State *state) {
    LuaScript lua(state);
    lua.PushInt(MenuManager::GetInstance()->mSmithyResult);
    return 1;
}

int Lua_SetSmithyMes(lua_State *state) {
    LuaScript lua(state);
    MainEffect()->SetSmithyMes();
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_MESSAGE;
    return lua.Yield();
}

int Lua_DispMoneyWindow(lua_State *state) {
    LuaScript lua(state);
    MainEffect()->ShowMoneyWindow();
    return 1;
}

int Lua_EndMoneyWindow(lua_State *state) {
    LuaScript lua(state);
    MainEffect()->HideMoneyWindow();
    return 1;
}

int Lua_StartKafraMenu(lua_State *state) {
    LuaScript lua(state);
    MenuManager::GetInstance()->ChangeMenus(39, 8);
    return 0;
}

int Lua_CreateEffect(lua_State *state) {
    LuaScript lua(state);
    s32 count = lua.GetCount();
    cVecFx32 pos;
    pos.x      = lua.GetFixed(1);
    pos.y      = lua.GetFixed(2);
    pos.z      = lua.GetFixed(3);
    s32 type   = lua.GetInt(4);
    u16 id     = lua.GetInt(5);
    bool flag  = count == 6 || count == 7 ? lua.GetBool(6) : false;
    fx32 scale = count == 7 ? lua.GetFixed(7) : FX32_ONE;
    EffectParams params;
    params.mType        = type;
    params.mModelType   = 0;
    params.mId          = 0;
    params.mAlpha       = 31;
    params.mColor       = 0x7FFF;
    params.mRotationX   = 0;
    params.mRotationY   = 0;
    params.mRotationZ   = 0;
    params.mScale       = scale;
    params.mDepthOffset = 0;
    params.mSpeed       = FX32_ONE;
    params.mStartFrame  = 0;
    params.mFlags       = 0;
    lua.PushInt(EffectManager::GetInstance()->CreateEffect(&params, pos, flag, type, id));
    return 1;
}

int Lua_DeleteEffect(lua_State *state) {
    LuaScript lua(state);
    s32 id = lua.GetInt(1);
    EffectManager::GetInstance()->RemoveEffect(id);
    return 0;
}

int Lua_SPF(lua_State *state) {
    LuaScript lua(state);
    lua.PushFloat((1.0f / 60.0f) * (cTaskManager::GetInstance()->mHalfFrameRate ? 2.0f : 1.0f));
    return 1;
}

int Lua_VPF(lua_State *state) {
    LuaScript lua(state);
    lua.PushFloat(cTaskManager::GetInstance()->mHalfFrameRate ? 2.0f : 1.0f);
    return 1;
}

int Lua_Fadein(lua_State *state) {
    LuaScript lua(state);
    s32 count    = lua.GetCount();
    bool main    = lua.GetBool(1);
    bool sub     = lua.GetBool(2);
    s32 duration = count == 3 ? lua.GetInt(3) : 8;
    FadeManager::GetInstance()->FadeIn(main, sub, duration);
    return 0;
}

int Lua_Fadeout(lua_State *state) {
    LuaScript lua(state);
    s32 count    = lua.GetCount();
    bool main    = lua.GetBool(1);
    bool sub     = lua.GetBool(2);
    s32 white    = count >= 3 ? lua.GetInt(3) : 0;
    s32 duration = count >= 4 ? lua.GetInt(4) : 8;
    FadeManager::GetInstance()->FadeOut(main, sub, white, duration);
    return 0;
}

int Lua_WaitFade(lua_State *state) {
    LuaScript lua(state);
    if (!lua.GetCount()) {
        CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_FADE;
    } else if (!lua.GetBool(1)) {
        CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_FADE;
    } else {
        CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_BRIGHTNESS;
    }
    return lua.Yield();
}

int Lua_ResistCallbackFunc(lua_State *state) {
    LuaScript lua(state);
    const char *name = lua.GetString(1);
    strcpy(AdvScript()->mCallback, name);
    return 0;
}

int Lua_EraseCallbackFunc(lua_State *state) {
    LuaScript lua(state);
    memset(AdvScript()->mCallback, 0, sizeof(AdvScript()->mCallback));
    return 0;
}

int Lua_Set2DEffect(lua_State *state) {
    LuaScript lua(state);
    if (lua.GetBool(1)) {
        s32 id = lua.GetInt(2);
        MainEffect()->Start2DEffect(id);
    } else {
        MainEffect()->Stop2DEffect();
    }
    return 0;
}

int Lua_Wait2DEffect(lua_State *state) {
    LuaScript lua(state);
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_2D_EFFECT;
    return lua.Yield();
}

int Lua_StartStaffroll(lua_State *state) {
    LuaScript lua(state);
    gGameData->mMode = 14;
    return 0;
}

int Lua_GetMainQuestID(lua_State *state) {
    LuaScript lua(state);
    lua.PushInt(cGuildManager::GetInstance()->mMainQuestId);
    return 1;
}

int Lua_SetMainQuestID(lua_State *state) {
    LuaScript lua(state);
    s32 value                                  = lua.GetInt(1);
    cGuildManager::GetInstance()->mMainQuestId = value;
    return 0;
}

int Lua_GetQuestTown(lua_State *state) {
    LuaScript lua(state);
    lua.PushInt(cGuildManager::GetInstance()->mQuestTown);
    return 1;
}

int Lua_SetQuestTown(lua_State *state) {
    LuaScript lua(state);
    s32 value                                = lua.GetInt(1);
    cGuildManager::GetInstance()->mQuestTown = value;
    return 0;
}

int Lua_GetQuestResult(lua_State *state) {
    LuaScript lua(state);
    lua.PushInt(cGuildManager::GetInstance()->GetQuestResult());
    return 1;
}

int Lua_GetOrderAble(lua_State *state) {
    LuaScript lua(state);
    s32 town = lua.GetInt(1);
    s8 value = cGuildManager::GetInstance()->mOrderAble[(s16) town];
    if (value == 2) {
        value = 1;
    }
    lua.PushInt(value);
    return 1;
}

int Lua_UpdateOrderAble(lua_State *state) {
    LuaScript lua(state);
    s32 town = lua.GetInt(1);
    cGuildManager::GetInstance()->UpdateOrderAble(town);
    return 0;
}

int Lua_StartQuestView(lua_State *state) {
    LuaScript lua(state);
    switch (lua.GetInt(1)) {
        case 6:
            MenuManager::GetInstance()->SetMode(0);
            MenuManager::GetInstance()->mQuestView = 0;
            break;
        case 7:
            MenuManager::GetInstance()->SetMode(9);
            MenuManager::GetInstance()->mQuestView = 1;
            break;
        case 0:
            MenuManager::GetInstance()->SetMode(9);
            MenuManager::GetInstance()->mQuestView = 2;
            break;
        case 1:
            MenuManager::GetInstance()->SetMode(9);
            MenuManager::GetInstance()->mQuestView = 3;
            break;
        case 2:
            MenuManager::GetInstance()->SetMode(9);
            MenuManager::GetInstance()->mQuestView = 4;
            break;
        case 3:
            MenuManager::GetInstance()->SetMode(9);
            MenuManager::GetInstance()->mQuestView = 5;
            break;
        case 4:
            MenuManager::GetInstance()->SetMode(9);
            MenuManager::GetInstance()->mQuestView = 6;
            break;
        case 5:
            MenuManager::GetInstance()->SetMode(9);
            MenuManager::GetInstance()->mQuestView = 7;
            break;
    }
    MenuManager::GetInstance()->mTransition                = 8;
    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 4;
    MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 22;
    MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
    FieldController *field                                 = gFieldController;
    if (field->mMode) {
        field->DeselectCharacter();
    }
    field->mMode                                = FieldController::MODE_MENU;
    gGameData->mMode                            = 6;
    CAdvManager::GetInstance()->mScript->mState = CAdvScript::WAIT_QUEST_VIEW;
    return 0;
}

int Lua_StartQuestClearDemo(lua_State *state) {
    LuaScript lua(state);
    cGuildManager::GetInstance()->StartQuestClearDemo();
    return 0;
}

int Lua_AddClearQuestCnt(lua_State *state) {
    ++cGuildManager::GetInstance()->mClearQuestCount;
    return 0;
}

int Lua_SubClearQuestCnt(lua_State *state) {
    --cGuildManager::GetInstance()->mClearQuestCount;
    return 0;
}

int Lua_OpenTacticsWindow(lua_State *state) {
    LuaScript lua(state);
    MainEffect()->CloseTacticsWindow();
    s32 id = lua.GetInt(1);
    if (id != -1) {
        MainEffect()->OpenTacticsWindow(id);
    }
    return 0;
}

int Lua_GetGuildKafra(lua_State *state) {
    LuaScript lua(state);
    s32 id = cGuildManager::GetInstance()->mKafra != 5 ? cGuildManager::GetInstance()->mKafra : 51;
    lua.PushInt(id + 18);
    return 1;
}

int Lua_LevelUp(lua_State *state) {
    LuaScript lua(state);
    s32 slot              = lua.GetInt(1);
    s32 count             = lua.GetInt(2);
    s32 type              = lua.GetInt(3);
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    if (type == 0) {
        for (s32 i = 0; i < count; ++i) {
            u8 level   = character->mStats.GetBaseLevel();
            u32 amount = cChrParam::GetInstance()->GetBaseExp(level);
            gCharacterManager->AddExp(character->GetId(), amount, false, false);
        }
        character->mStats.SetBaseExp(0);
    } else {
        for (s32 i = 0; i < count; ++i) {
            s32 level  = character->mStats.GetJobLevel();
            s32 job    = character->mJob;
            u32 amount = cChrParam::GetInstance()->GetJobExp(job, level);
            gCharacterManager->AddExp(character->GetId(), amount, true, false);
        }
        character->mStats.SetJobExp(0);
    }
    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
    return 0;
}

int Lua_SetContinueTown(lua_State *state) {
    LuaScript lua(state);
    gGameData->mContinueTown = lua.GetInt(1);
    return 0;
}

int Lua_SetShortcutSlotNo(lua_State *state) {
    LuaScript lua(state);
    s32 page = lua.GetInt(1);
    s32 slot = 0;
    ShortcutManager::GetInstance()->SetPage(page);
    if (lua.GetCount() == 2) {
        slot = lua.GetInt(2);
    }
    ShortcutManager::GetInstance()->SetSlot(slot);
    if (MainEffect()->mMenuId == 10) {
        MainEffect()->func_ov008_02155488();
        MainEffect()->ReloadIcons();
    }
    return 0;
}

int Lua_BreakUnitEquipment(lua_State *state) {
    LuaScript lua(state);
    lua.GetCount();
    s32 id         = lua.GetInt(1);
    EquipSlot slot = (EquipSlot) lua.GetInt(2);
    CharacterAppearance appearance;
    gGameData->GetUnit(id)->GetAppearance(&appearance);
    Inventory::GetInstance()->BreakEquipment(id, slot);
    switch (slot) {
        case SLOT_RIGHT_HAND:
        case SLOT_LEFT_HAND: {
            ItemType right;
            s32 rightId;
            ItemType left;
            s32 leftId;
            Inventory::GetInstance()->GetEquippedItem(id, SLOT_RIGHT_HAND, &right, &rightId);
            Inventory::GetInstance()->GetEquippedItem(id, SLOT_LEFT_HAND, &left, &leftId);
            gJobData.SetWeaponAppearance(appearance.mJob, left, leftId, right, &appearance);
            break;
        }
        case SLOT_HELMET:
            appearance.mHeadgear = 0xFFFF;
            break;
    }
    Inventory::GetInstance()->UpdateBonuses(id, NULL);
    gGameData->GetUnit(id)->SetAppearance(appearance);
    return 0;
}
