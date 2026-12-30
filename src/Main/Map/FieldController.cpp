#include "Map/FieldController.hpp"
#include "008_MainEffect/cMainEffect.hpp"
#include "054_FieldMenuMap/cFieldMenuMap.hpp"
#include "Character/SharedTables.hpp"
#include "Character/cAction.hpp"
#include "Character/cEnemyData.hpp"
#include "Effect/EffectManager.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/Renderer.hpp"
#include "Item/Inventory.hpp"
#include "Map/CMapScript.hpp"
#include "Map/FieldCursor.hpp"
#include "Map/cMap.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/ShortcutManager.hpp"
#include "Network/Network.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CAdvScript.hpp"
#include "Script/CFlag.hpp"
#include "Script/CommonScript.hpp"
#include "Skill/AttackManager.hpp"
#include "Skill/SkillManager.hpp"
#include "Sound/SoundManager.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/Pad.hpp"
#include "System/Random.hpp"

#include <nnsys/g3d.h>
#include <stdio.h>
#include <stdlib.h>

#pragma thumb on

FieldController *gFieldController;

static inline Network *GetNetwork() {
    return Network::GetInstance();
}

FieldController::FieldController() {
    mUnitSlot          = 255;
    mMode              = MODE_FIELD;
    mPaused            = 0;
    mHideWorld         = 0;
    mItemTarget        = 255;
    mCharacter         = -1;
    mPickingItemTarget = 0;
    mDefaultPosition   = false;
    mChoosingMessage   = 0;
    mMenuEnabled       = true;
    mIgnoreMoves       = true;
    mMessageIndex      = 0;
}

FieldController *FieldController::GetInstance() {
    if (!gFieldController) {
        gFieldController = new(0, NULL, 0) FieldController;
    }
    return gFieldController;
}

void FieldController::InitTransfers() {
    NNS_GfdInitVramTransferManager(mVramTasks, 64);
    NNS_G2dInitCellTransferStateManager(mTransfers, 60, NNS_GfdRegisterNewVramTransferTask);
}

cCharacter *FieldController::GetUnit() {
    if (mUnitSlot != 255) {
        return gCharacterManager->GetCharacter(mUnitSlot);
    }
    return NULL;
}

void FieldController::SetUnitSlot(u8 slot) {
    if (mUnitSlot != slot) {
        mUnitSlot = slot;
    }
}

void FieldController::ResetOffset() {
    cVecFx32 offset;
    offset.Set(0, 0, -FX32_CONST(0.25));
    mOffset.Start(offset, 0);
    mOffset.Update(FX32_ONE);
}

cCharacter *FieldController::PickCharacter(u16 x, u16 y, cCharacter *ignore, bool flag) {
    for (s32 i = 0; i < 32; ++i) {
        cCharacter *character = this->PickSlot(x, y, i, flag);
        if (character && ignore != character) {
            return character;
        }
    }
    return NULL;
}

cCharacter *FieldController::PickEnemyFirst(u16 x, u16 y, cCharacter *ignore, bool flag) {
    for (s32 i = 3; i < 32; ++i) {
        cCharacter *character = this->PickSlot(x, y, i, flag);
        if (character && ignore != character) {
            return character;
        }
    }
    for (s32 i = 0; i < 3; ++i) {
        cCharacter *character = this->PickSlot(x, y, i, flag);
        if (character && ignore != character) {
            return character;
        }
    }
    return NULL;
}

cCharacter *FieldController::PickSlot(u16 x, u16 y, u8 slot, bool includeHidden) {
    cVecFx32 pos;
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    if (!character) {
        return NULL;
    }
    if (character->mBits.mNotSelectable) {
        return NULL;
    }
    if (character->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY && character->mBits.mHidden) {
        return NULL;
    }
    if (!includeHidden && character->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER && character->mBits.mHidden) {
        return NULL;
    }
    int left, top, right, bottom;
    fx32 radius = character->vfunc_34();
    pos         = character->GetPosition();
    pos.x -= radius;
    fx32 height = character->mFloatHeight;
    fx32 size   = character->vfunc_3C();
    pos.y += size + height;
    pos.z -= radius;
    NNS_G3dWorldPosToScrPos(&pos, &left, &top);
    pos = character->GetPosition();
    pos.x += radius;
    if (character->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY &&
        (character->GetAppearance().mUnitId == 9 || character->GetAppearance().mUnitId == 8)) {
        pos.y += character->mFloatHeight;
    }
    pos.z += radius;
    NNS_G3dWorldPosToScrPos(&pos, &right, &bottom);

    // Original bug: this reads the target ID at +1364 from this, beyond the end of the controller.
    if (((cAction *) this)->mTargetId == character->mId) {
        left -= 10;
        if (left < 0) {
            left = 0;
        }
        right += 10;
    } else if (character->IsDead() == true) {
        left -= 20;
        if (left < 0) {
            left = 0;
        }
        right += 20;
    }
    if (left <= x && x <= right && top <= y && y <= bottom) {
        return character;
    }
    return NULL;
}

void FieldController::ScreenToWorld(s32 x, s32 y, cVecFx32 *position, u16 scale) {
    GameData *game = GetGameData();
    if (!scale) {
        scale = FX_FX32_TO_F32(
            FX_MulInline(FX_Div(Renderer::GetInstance()->mDistance, game->mCamera.mBaseDistance), FX32_CONST(100)));
    }
    position->Set(game->mCamera.mTarget);
    cVecFx32 offset;
    VecFx32 nearPoint;
    NNS_G3dScrPosToWorldLine(x, y, &nearPoint, NULL);
    VecFx32 focus  = *NNS_G3dGlbGetCameraTarget() - nearPoint;
    VecFx32 target = *position - nearPoint;
    fx32 ratio     = FX_Div(focus.y, target.y);
    offset.x       = FX_MulInline(ratio, (x - 128) << 4);
    offset.y       = 0;
    offset.z       = FX_MulInline(ratio, (y - 96) << 4);
    offset.x       = FX_MulInline(offset.x, FX_Div(scale, 100));
    u16 pitch      = Renderer::GetInstance()->mPitch;
    fx32 tangent   = FX_Div(FX_SinIdx(pitch), FX_CosIdx(pitch));
    offset.z       = FX_MulInline(offset.z, FX_MulInline(tangent, tangent) - FX32_ONE);
    offset.z       = FX_MulInline(offset.z, FX_Div(scale, 100));
    position->x += offset.x;
    position->y += offset.y;
    position->z += offset.z;
}

void FieldController::Update(fx32 elapsed) {
    cCharacterManager *manager = gCharacterManager;
    cCharacter *character      = manager->GetCharacter(Multiplayer::GetLocalPlayerId());
    if (character) {
        s32 action = this->func_02077204(character, character->mMotionSet);
        MenuTouch touch;
        GetTouch(&touch);
        if (GetGameData()->mMode != 4 && !GetGameData()->GetDungeonSyncPhase()) {
            if (character->IsDead() == false) {
                if (!GetGameData()->mFlags->Test(GameData::FLAG_NO_FIELD_INPUT)) {
                    this->HandlePadInput(character, action);
                    this->HandleTouch(character, &touch);
                }
            } else {
                this->HandleGameOverTouch(character, &touch);
            }
        }
    } else {
        MenuTouch touch;
        GetTouch(&touch);
        if (!GetGameData()->mFlags->Test(GameData::FLAG_NO_FIELD_INPUT)) {
            this->HandleMessageTouch(NULL, &touch);
        }
    }
    for (u8 i = 0; i < 3; ++i) {
        cCharacter *unit = manager->GetCharacter(i);
        if (unit) {
            if (unit->mActive == 1) {
                unit->mSkipFlags &= ~1;
                unit->UpdateThink(elapsed);
            } else {
                unit->mSkipFlags = (unit->mSkipFlags & ~1) | 1;
            }
        }
    }
    for (s32 i = 3; i < 13; ++i) {
        cCharacter *unit = manager->GetCharacter(i);
        if (unit) {
            unit->UpdateThink(elapsed);
        }
    }
}

s32 FieldController::func_02077204(cCharacter *, s32 state) {
    u16 pressed = gPadPressed;
    u16 held    = gPadHeld;
    switch (mMode) {
        case MODE_FIELD:
        case MODE_SKILL:
            switch (state) {
                case 1:
                    return 4;
                case 0:
                    return 2;
            }
    }
    return 0;
}

static inline cFieldMenuMap *MapMenu() {
    return static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu());
}

static inline void FinishGimmick(cCharacter *unit, u32 count) {
    // The first comparison is redundant but the original has it.
    if (GetGameData()->mGimmickData[1] >= count - 1 && GetGameData()->mGimmickData[1] == count - 1) {
        GetGameData()->mGimmickData[1] = count;
        unit->PlayMotion(14, FX32_ONE);
        unit->SetFlag(cCharacter::FLAG_FIX_MOTION);
        gSoundManager->PlaySound(57, -1);
        if (GetGameData()->mGimmickData[0] == count) {
            GetGameData()->mFlags->Set(GameData::FLAG_SWITCHES);
            MapMenu()->ShowMessage(22, NULL, 0);
        }
    }
}

// Fake match: a plain GetGameData() gives the pointer another place on the stack in ReceivePackets. The constant local
// variable has no other purpose.
static inline GameData *GetGame() {
    GameData *const game = gGameData;
    return game;
}

static inline Multiplayer *GetMultiplayer() {
    return Multiplayer::GetInstance();
}

static inline void ClearConditions(cCharacter *unit) {
    CharacterStats *stats = &unit->mStats;
    for (s32 i = 0; i < cCondition::COUNT; ++i) {
        stats->mConditions.RequestRemoval(i);
    }
}

void FieldController::ReceivePackets() {
    const u32 firstPeerUnit       = 16;
    cCharacterManager *manager    = gCharacterManager;
    cCharacterManager::Node *node = manager->BuildList();
    cVecFx32 position;
    Network *network   = Network::GetInstance();
    GameData *game     = GetGame();
    Multiplayer *multi = GetMultiplayer();
    if (game->GetDungeonSyncPhase()) {
        return;
    }
    if (Multiplayer::IsActive()) {
        MenuManager::GetInstance();
        u16 connected = game->mConnectedPlayers;
        for (u32 peer = 0; peer < 3; ++peer) {
            if (multi->IsConnected(peer) && peer != multi->GetLocalId()) {
                s8 room = game->GetDungeonNo();
                s8 remote;
                u32 packet = network->FindPacket(peer, Network::PACKET_HP_SP);
                if (packet) {
                    u16 slot;
                    u32 hp, sp;
                    network->ReadHpSp(packet, &remote, &slot, &hp, &sp);
                    cCharacter *unit = manager->GetCharacter(slot);
                    if (unit && remote == room) {
                        if (slot >= 3) {
                            if (hp == (u32) -1) {
                                if (unit->IsDead() == false) {
                                    unit->mStats.SetHp(0);
                                    unit->Die(0, cCharacter::MOTION_DEAD);
                                    unit->mHitCooldown = FX32_CONST(10);
                                    unit->SetFlag(cCharacter::FLAG_FIX_MOTION);
                                    ClearConditions(unit);
                                    if (unit->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY) {
                                        cEnemyData::GetInstance()->PlaySound(1, (u8) unit->GetAppearance().mJob);
                                    }
                                }
                            } else {
                                if (hp != unit->mStats.GetHp()) {
                                    unit->mStats.SetHp(hp);
                                }
                                if (sp != unit->mStats.mBase.mSp) {
                                    unit->mStats.SetSp(sp);
                                }
                            }
                        } else {
                            if (hp != unit->mStats.GetHp()) {
                                if ((s32) hp > 0 && unit->mStats.GetHp() == 0) {
                                    unit->mStats.SetDead(true);
                                    unit->Revive(hp, true);
                                } else {
                                    unit->mStats.SetHp(hp);
                                    MenuManager::GetInstance()->RedrawFieldMenu();
                                }
                            }
                            if (sp != unit->mStats.mBase.mSp) {
                                unit->mStats.SetSp(sp);
                                MenuManager::GetInstance()->RedrawFieldMenu();
                            }
                            if (unit->mStats.GetHp() == 0 && unit->IsDead() == false) {
                                unit->Die(0, cCharacter::MOTION_DEAD);
                                unit->mHitCooldown = FX32_CONST(10);
                                unit->SetFlag(cCharacter::FLAG_FIX_MOTION);
                                ClearConditions(unit);
                            }
                        }
                    }
                }
                packet = network->FindPacket(peer, Network::PACKET_POSITION);
                if (packet) {
                    u16 slot;
                    cVecFx32 pos;
                    network->ReadPosition(packet, &remote, &slot, &pos);
                    cCharacter *unit = manager->GetCharacter(slot);
                    if (unit && remote == room) {
                        unit->MoveTo(pos);
                    }
                }
                packet = network->FindPacket(peer, Network::PACKET_LAST_MAP_CHANGE);
                if (packet) {
                    u16 current = game->GetMapCount();
                    u16 mapCount;
                    s8 number, position;
                    network->ReadLastMapChange(packet, &remote, &mapCount, &number, &position);
                    if (remote != room && current < mapCount) {
                        GetGameData()->mDungeonNo = number;
                        GameData *dungeon         = GetGameData();
                        this->ChangeMap(dungeon->mDungeonType, dungeon->mAreas[dungeon->mDungeonNo], position, 0);
                    }
                }
                packet = network->FindPacket(peer, Network::PACKET_MESSAGE_COUNTERS);
                if (packet) {
                    u16 sequence = network->ReadMessageCounter(packet, Multiplayer::GetLocalPlayerId());
                    if (sequence < multi->GetCounter(Multiplayer::GetLocalPlayerId()) ||
                        sequence - multi->GetCounter(Multiplayer::GetLocalPlayerId()) > 32767) {
                        u16 local       = Multiplayer::GetLocalPlayerId();
                        u16 id          = Multiplayer::GetLocalPlayerId();
                        Network *sender = Network::GetInstance();
                        u16 count       = multi->GetCounter(id);
                        sender->SendMessage(local, false, count, multi->GetMessage());
                    }
                }
                packet = network->FindPacket(peer, Network::PACKET_GIMMICK_FLAGS);
                if (packet) {
                    u16 bits;
                    u32 limit = 0;
                    u32 member;
                    network->ReadGimmickFlags(packet, &remote, &bits);
                    if (remote == room) {
                        bool first = (bits & 1) != 0;
                        if (first && first != game->mFlags->Test(GameData::FLAG_SWITCHES)) {
                            member = 0;
                            limit  = 32;
                        }
                        bool second = (bits & 2) != 0;
                        if (second && second != game->mFlags->Test(GameData::FLAG_SWITCHES + 1)) {
                            member = 1;
                            limit  = 32;
                        }
                        bool third = (bits & 4) != 0;
                        if (third && third != game->mFlags->Test(GameData::FLAG_SWITCHES + 2)) {
                            member = 2;
                            limit  = 32;
                        }
                    }
                    for (u32 j = 0; j < limit; ++j) {
                        cCharacter *unit = manager->GetCharacter(j + 3);
                        if (unit && unit->mInteraction.mTag == 0xFDFD00) {
                            switch (unit->mInteraction.mType) {
                                case 0:
                                    if (!GetGameData()->mFlags->Test(member + GameData::FLAG_SWITCHES)) {
                                        s32 flags = 0, members = 0;
                                        GetGameData()->mFlags->Set(member + GameData::FLAG_SWITCHES);
                                        for (s32 i = 0; i < 3; ++i) {
                                            if (GetGameData()->mFlags->Test(GameData::FLAG_SWITCHES + i)) {
                                                ++flags;
                                            }
                                            if (GetGameData()->mPartyIds[(u8) i] != -1) {
                                                ++members;
                                            }
                                        }
                                        if (flags == members) {
                                            unit->PlayMotion(14, FX32_ONE);
                                            unit->SetFlag(cCharacter::FLAG_FIX_MOTION);
                                            MapMenu()->ShowMessage(22, NULL, 0);
                                            gSoundManager->PlaySound(58, -1);
                                        }
                                    }
                                    break;
                                case 1: {
                                    u32 flags = 0;
                                    if (!GetGameData()->IsGimmickCleared()) {
                                        for (s32 j = 0; j < GetGameData()->mGimmickData[0]; ++j) {
                                            if (GetGameData()->mGimmickData[j + 1] == GetGameData()->mDungeonNo &&
                                                !GetGameData()->mFlags->Test(GameData::FLAG_SWITCHES + j)) {
                                                GetGameData()->mFlags->Set(GameData::FLAG_SWITCHES + j);
                                                unit->PlayMotion(14, FX32_ONE);
                                                unit->SetFlag(cCharacter::FLAG_FIX_MOTION);
                                                gSoundManager->PlaySound(57, -1);
                                            }
                                            if (GetGameData()->mFlags->Test(GameData::FLAG_SWITCHES + j)) {
                                                ++flags;
                                            }
                                        }
                                        if (flags == GetGameData()->mGimmickData[0] && GetGameData()->IsGimmickCleared()) {
                                            MapMenu()->ShowMessage(22, NULL, 0);
                                        }
                                    }
                                    break;
                                }
                            }
                            break;
                        }
                    }
                }
                packet = network->FindPacket(peer, Network::PACKET_GIMMICK_DATA);
                if (packet) {
                    u16 index;
                    u32 value;
                    network->ReadGimmickData(packet, &remote, &index, &value);
                    if (remote == room && value != game->mGimmickData[index]) {
                        for (u32 j = 0; j < 32; ++j) {
                            cCharacter *unit = manager->GetCharacter(j);
                            if (unit && unit->mInteraction.mTag == 0xFDFD00) {
                                switch (unit->mInteraction.mType) {
                                    case 2:
                                        FinishGimmick(unit, 1);
                                        break;
                                    case 3:
                                        FinishGimmick(unit, 2);
                                        break;
                                    case 4:
                                        FinishGimmick(unit, 3);
                                        break;
                                }
                                break;
                            }
                        }
                    }
                }
            }
            if (GetGameData()->mMapType == GameData::MAP_TOWER_CHAT && peer != Multiplayer::GetLocalPlayerId() &&
                (connected & (1 << peer)) && !multi->IsConnected(peer)) {
                connected &= ~(u16) (1 << peer);
                game->mConnectedPlayers = connected;
                cFieldMenuMap *map      = MapMenu();
                map->ShowMessage(23, game->GetUnit(peer + firstPeerUnit)->mName, 0);
                cCharacterManager *characters = gCharacterManager;
                if (characters->GetCharacter(peer)) {
                    if (characters->GetCharacter(peer)) {
                        Inventory *inventory = Inventory::GetInstance();
                        inventory->RemoveBonuses(characters->GetCharacter(peer)->GetAppearance().mUnitId);
                    }
                    characters->DeleteCharacter(peer);
                    game->mPartyIds[(u8) peer] = -1;
                }
            }
        }
    }
    for (; node; node = node->mNext) {
        cAction *unit = static_cast<cAction *>(node->mCharacter);
        u16 id        = unit->GetId();
        u32 index     = 0;
        u32 packet;
        do {
            packet = network->FindPacket(id, Network::PACKET_EVENT, &index);
            if (!packet) {
                break;
            }
            u8 sequence = network->ReadEventSequence(packet);
            if (Multiplayer::IsActive() && !Multiplayer::GetInstance()->RecordEvent(id, sequence)) {
                continue;
            }
            u16 target    = network->ReadEventTarget(packet);
            u16 type      = network->ReadEventType(packet);
            s16 amount    = network->ReadEventAmount(packet);
            s16 condition = network->ReadEventCondition(packet);
            s16 duration  = network->ReadEventDuration(packet);
            s16 hp        = network->ReadEventHp(packet);
            s16 sp        = network->ReadEventSp(packet);
            u16 flags     = network->ReadEventFlags(packet);
            manager->ApplyEvent(id, target, type, flags, amount, condition, duration, hp, sp);
            u16 distance = network->ReadEventDistance(packet);
            if (distance) {
                cCharacter *hit = manager->GetCharacter(target);
                if (hit && hit->mMotion == cCharacter::MOTION_HIT) {
                    cVecFx32 delta(0, 0, 0);
                    delta.z   = ((distance << FX32_SHIFT) / 1000) / 256;
                    u16 angle = network->ReadEventDirection(packet) - hit->mDirection;
                    RotateY(hit->mKnockback, delta.x, delta.y, delta.z, angle);
                    hit->ClearFlag(cCharacter::FLAG_NO_WALL_COLLISION);
                    hit->ClearFlag(cCharacter::FLAG_NO_FLOOR);
                    hit->ClearFlag(cCharacter::FLAG_NO_GRAVITY);
                    hit->SetFlag(cCharacter::FLAG_KNOCKED_BACK);
                }
            }
        } while (index < 32);

        packet = network->FindPacket(id, Network::PACKET_MESSAGE);
        if (packet) {
            bool display   = false;
            bool immediate = false;
            u16 sequence   = 0;
            char text[60], message[36];
            network->ReadMessage(packet, &immediate, &sequence, message);
            if (id == Multiplayer::GetLocalPlayerId()) {
                if (immediate) {
                    display = true;
                }
            } else if (sequence != multi->GetCounter(id)) {
                display = true;
                multi->SetCounter(id, sequence);
            }
            if (display) {
                sprintf(text, "%s:%s", GetGameData()->GetUnit(id + firstPeerUnit)->mName, message);
                MapMenu()->ShowMessage(1, text, 0);
            }
        }

        if ((CAdvManager::GetInstance()->mScript->IsRunning() ||
             (unit->mManual == 1 && !FadeManager::GetInstance()->mFading)) &&
            unit->IsDead() == false && !mIgnoreMoves) {
            packet = network->FindPacket(id, Network::PACKET_MOVE);
            if (packet && unit->mEventMoveState != 8) {
                unit->vfunc_58(1);
                if (unit->mManual == 1) {
                    unit->SetManualAction(0);
                }
                if (unit->mStats.mConditions.IsActive(cCondition::CONFUSION)) {
                    unit->Retreat(network->ReadMove(packet), 10);
                } else {
                    unit->Move(network->ReadMove(packet), FX32_CONST(10), true, true, false);
                }
                unit->ClearFlag(cCharacter::FLAG_BATTLE_STANCE);
                unit->mUnk_3AC        = 0;
                unit->mEventMoveState = 1;
            }
        }
        if (id < 3) {
            packet = network->FindPacket(id, Network::PACKET_REGEN);
            if (packet) {
                s32 hp = network->ReadRegenHp(packet);
                if (hp > 0) {
                    s32 current = unit->mStats.GetHp();
                    unit->mStats.SetHp(current + hp);
                    MenuManager::GetInstance()->RedrawFieldMenu();
                }
                s32 sp = network->ReadRegenSp(packet);
                if (sp > 0) {
                    unit->mStats.SetSp(unit->mStats.mBase.mSp + sp);
                    MenuManager::GetInstance()->RedrawFieldMenu();
                }
            }
        }
        if (unit->mManual == 1) {
            if (unit->IsDead() != false || CAdvManager::GetInstance()->mScript->IsRunning()) {
                continue;
            }
            packet = network->FindPacket(id, Network::PACKET_ATTACK);
            if (packet) {
                if (Inventory::GetInstance()->HasArrows(unit->GetAppearance().mUnitId)) {
                    if (unit->mEventMoveState == 2 || unit->mEventMoveState == 0) {
                        if (unit->mComboTime > 0) {
                            if (unit->mComboCount < 4) {
                                ++unit->mComboCount;
                            }
                        } else {
                            unit->mComboCount = 0;
                        }
                        // Original bug: after the first attack, mComboCount is 0 and the index below is -1.
                        fx32 normal[4] = {FX32_CONST(30), FX32_CONST(24), FX32_CONST(24), FX32_CONST(24)};
                        fx32 heavy[4]  = {FX32_CONST(48), FX32_CONST(36), FX32_CONST(24), FX32_CONST(24)};
                        fx32 duration  = 0;
                        Equipment item = *Inventory::GetInstance()->GetEquippedData(unit->GetAppearance().mUnitId, 0);
                        switch (item.mType) {
                            case ITEM_KNIFE:
                            case ITEM_1H_SWORD:
                            case ITEM_1H_SPEAR:
                            case ITEM_1H_AX:
                            case ITEM_CLUB:
                            case ITEM_ROD:
                            case ITEM_KATAR:
                            case ITEM_BOOK:
                            case ITEM_TYPE_COUNT:
                                duration = normal[unit->mComboCount - 1];
                                break;
                            case ITEM_2H_SWORD:
                            case ITEM_2H_SPEAR:
                            case ITEM_2H_AX:
                            case ITEM_BOW:
                                duration = heavy[unit->mComboCount - 1];
                                break;
                        }
                        unit->mComboTime = duration;
                    }
                    unit->vfunc_58(1);
                    fx32 speed = manager->GetAttackRange(unit->GetAppearance().mWeaponType, unit->mPerson, &unit->mAbilities);
                    fx32 other = manager->GetRetreatRange(unit->GetAppearance().mWeaponType, unit->mPerson, &unit->mAbilities);
                    unit->SetManualAction(2);
                    unit->MoveToTarget(network->ReadAttackTarget(packet), speed, other, false);
                    unit->mEventMoveState = 2;
                } else {
                    unit->ClearFlag(cCharacter::FLAG_BATTLE_STANCE);
                }
            }
            packet = network->FindPacket(id, Network::PACKET_INTERACT);
            if (packet) {
                unit->vfunc_58(1);
                unit->SetManualAction(1);
                Multiplayer::GetLocalPlayerId();
                unit->MoveToTarget(network->ReadInteractTarget(packet), FX32_CONST(110), false);
            }
            this->ReceiveSkill(unit);
            this->ReceiveItemUse(unit);
        } else if (unit->mManual == 0) {
            packet = network->FindPacket(id, Network::PACKET_COMMAND);
            if (packet) {
                u16 type      = network->ReadCommandType(packet);
                u16 target    = network->ReadCommandTarget(packet);
                u16 skill     = network->ReadCommandSkill(packet);
                u16 level     = network->ReadCommandLevel(packet);
                fx32 duration = network->ReadCommandDuration(packet);
                unit->QueueCommand(type, (u8) target, skill, level, duration);
            }
            packet = network->FindPacket(id, Network::PACKET_IDLE);
            if (packet) {
                fx32 duration         = network->ReadIdleDuration(packet);
                unit->mEventMoveState = 0;
                unit->QueueMove(0, 0, duration);
            }
            packet = network->FindPacket(id, Network::PACKET_WALK);
            if (packet) {
                u16 angle             = network->ReadWalkAngle(packet);
                fx32 duration         = network->ReadWalkDuration(packet);
                unit->mEventMoveState = 1;
                unit->QueueMove(11, angle, duration);
            }
        }
    }
    mIgnoreMoves = false;
}

void FieldController::ReceiveSpawns() {
    u32 i;
    Network *network = Network::GetInstance();
    if (GetGameData()->GetDungeonSyncPhase()) {
        return;
    }
    for (i = 0;; ++i) {
        u32 packet = network->FindPacket(i, Network::PACKET_SPAWN, NULL);
        if (!packet) {
            break;
        }
        u8 position = network->ReadSpawnPosition(packet);
        u8 enemy    = network->ReadSpawnEnemy(packet);
        CMapScript::GetInstance()->SpawnEnemy(position, enemy);
    }
    for (i = 0;; ++i) {
        u32 packet = network->FindPacket(i, Network::PACKET_SUMMON, NULL);
        if (!packet) {
            break;
        }
        u8 position = network->ReadSummonPosition(packet);
        u8 enemy    = network->ReadSummonEnemy(packet);
        CMapScript::GetInstance()->SpawnSummon(position, enemy);
    }
}

void FieldController::UpdateDungeonSync() {
    GameData *game             = GetGameData();
    cCharacterManager *manager = gCharacterManager;
    Network *network           = Network::GetInstance();
    if (game->mChangingTask) {
        return;
    }
    if (game->GetDungeonSyncPhase()) {
        if (game->mMultiplayerMode) {
            for (u32 i = 0; i < 3; ++i) {
                if (manager->GetCharacter(i) && !Multiplayer::GetInstance()->IsConnected(i)) {
                    cMap::CreateMultiDungeon();
                    GetGameData()->SetDungeonSyncPhase(GameData::DUNGEON_SYNC_NONE);
                    mReadyBitmap = 0;
                    mUnk_FA8     = 0;
                    mWaitTime    = 501;
                    GetGameData()->mFlags->SetRange(GameData::FLAG_SWITCHES, 3, false);
                    GetGameData()->mDungeonNo = GetGameData()->mStart;
                    GameData *dungeon         = GetGameData();
                    this->ChangeMap(dungeon->mDungeonType, dungeon->mAreas[dungeon->mDungeonNo], 0, 0);
                    MenuManager::GetInstance()->GetMainMenu()->ResetButtons();
                    break;
                }
            }
        }
    } else {
        for (s32 i = 0; i < 3; ++i) {
            u32 packet = network->FindPacket(i, Network::PACKET_MAP_CHANGE, NULL);
            if (packet) {
                s8 floor = game->mFloor;
                if (floor != (s16) network->ReadMapChangeFloor(packet)) {
                    break;
                }
                u16 number       = network->ReadMapChangeNumber(packet);
                u16 position     = network->ReadMapChangePosition(packet);
                game->mDungeonNo = number;
                s32 map          = game->mAreas[game->mDungeonNo];
                for (u32 j = 0; j < 3; ++j) {
                    cAction *unit = static_cast<cAction *>(gCharacterManager->GetCharacter(j));
                    if (unit) {
                        unit->CancelAction();
                    }
                }
                this->ChangeMap(game->mDungeonType, map, position, 0);
                break;
            }
        }
    }
    switch (game->GetDungeonSyncPhase()) {
        case GameData::DUNGEON_SYNC_NONE:
            if (!Multiplayer::GetLocalPlayerId()) {
                for (u32 i = 0; i < 3; ++i) {
                    if (Multiplayer::GetInstance()->IsConnected(i) &&
                        GetNetwork()->FindPacket(i, Network::PACKET_DUNGEON_REQUEST, NULL)) {
                        cMap::CreateMultiDungeon();
                        game->SetDungeonSyncPhase(GameData::DUNGEON_SYNC_LAYOUT);
                        this->BeginDungeonSync(true);
                        break;
                    }
                }
            } else if (GetNetwork()->FindPacket(0, Network::PACKET_DUNGEON_LAYOUT, NULL)) {
                game->SetDungeonSyncPhase(GameData::DUNGEON_SYNC_LAYOUT);
                this->BeginDungeonSync(true);
            }
            break;
        case GameData::DUNGEON_SYNC_REQUESTED:
            if (Multiplayer::GetLocalPlayerId()) {
                if (GetNetwork()->FindPacket(0, Network::PACKET_DUNGEON_LAYOUT, NULL)) {
                    game->SetDungeonSyncPhase(GameData::DUNGEON_SYNC_LAYOUT);
                    this->BeginDungeonSync(false);
                }
                u16 local = Multiplayer::GetLocalPlayerId();
                GetNetwork()->SendDungeonRequest(local);
            }
            break;
        case GameData::DUNGEON_SYNC_LAYOUT:
            this->SyncDungeonLayout();
            break;
        case GameData::DUNGEON_SYNC_FIRST_ENEMY_BLOCK:
            this->SyncFirstEnemyBlock();
            break;
        case GameData::DUNGEON_SYNC_SECOND_ENEMY_BLOCK:
            this->SyncSecondEnemyBlock();
            break;
        case 5:
            break;
    }
}

static inline bool RecordSkill(cCharacter *character, u8 sequence) {
    u8 id              = character->GetId();
    Multiplayer *multi = Multiplayer::GetInstance();
    return multi->RecordAction(id, sequence);
}

void FieldController::ReceiveSkill(cCharacter *character) {
    Network *network = Network::GetInstance();
    if (!GetGameData()->mMultiplayerMode || character->GetId() >= 3 || character->GetId() == Multiplayer::GetLocalPlayerId()) {
        return;
    }
    u16 skill, level;
    u32 packet, type;
    bool flag;
    u16 target         = 0;
    cVecFx32 points[4] = {cVecFx32(0)};
    u32 count          = 0;
    u16 value          = 0;
    fx32 scale         = 0;
    if (network->FindSkillPacket(character->GetId(), &packet, &type, &flag)) {
        u8 sequence = network->ReadSkillSequence(packet);
        if ((!Multiplayer::IsActive() || RecordSkill(character, sequence)) && network->func_0207e578(packet)) {
            switch (type) {
                case Network::PACKET_TARGET_SKILL:
                    value = network->ReadSkillCharge(packet);
                case Network::PACKET_TARGET_SKILL_NO_CHARGE:
                    target = network->ReadSkillTarget(packet);
                    break;
                case Network::PACKET_POSITION_SKILL:
                    value = network->ReadSkillCharge(packet);
                case Network::PACKET_POSITION_SKILL_NO_CHARGE:
                    count     = 1;
                    points[0] = network->ReadSkillPosition(packet);
                    break;
                case Network::PACKET_LINE_SKILL:
                    count = 3;
                    for (u32 i = 0; i < 3; ++i) {
                        points[i] = network->ReadSkillLinePoint(packet, i);
                    }
                    break;
                case Network::PACKET_POINTS_SKILL:
                    count = network->ReadSkillPointCount(packet);
                    for (u32 i = 0; i < count; ++i) {
                        points[i] = network->ReadSkillPoint(packet, i);
                    }
                    break;
                case Network::PACKET_CIRCLE_SKILL:
                    count     = 1;
                    points[0] = network->ReadSkillCenter(packet);
                    scale     = FX_Div(network->ReadSkillRadius(packet), FX32_CONST(1000));
                    break;
            }
            skill                = network->ReadSkillId(packet);
            level                = network->ReadSkillLevel(packet);
            u8 tier              = network->ReadSkillTier(packet);
            u8 slot              = character->GetId();
            SkillManager *skills = SkillManager::GetInstance();
            skills->StartSkill(skill, level, slot, target, points, count, value, scale, tier);
        }
    }
}

static inline cMainEffect *MainEffect() {
    return static_cast<cMainEffect *>(MenuManager::GetInstance()->GetMainMenu());
}

void FieldController::ReceiveItemUse(cCharacter *character) {
    u32 slot;
    Network *network           = Network::GetInstance();
    Inventory *inventory       = Inventory::GetInstance();
    ShortcutManager *shortcuts = ShortcutManager::GetInstance();
    slot                       = character->GetId();
    u32 packet                 = network->FindPacket(slot, Network::PACKET_ITEM_USE, NULL);
    if (packet) {
        u16 target = network->ReadItemUseTarget(packet);
        u16 item   = network->ReadItemUseItem(packet);
        u16 rate   = network->ReadItemUseRate(packet);
        inventory->UseItem(target, rate, item, true, NULL, NULL);
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        if (slot == Multiplayer::GetLocalPlayerId() && item != 16) {
            if (inventory->GetQuantity(ITEM_CONSUMPTION, item, 1) == 1) {
                shortcuts->Clear();
                cMainEffect *menu = MainEffect();
                u8 page           = shortcuts->GetCurrentPage();
                menu->ClearShortcut(page, shortcuts->GetCurrentSlot());
            }
            inventory->RemoveItem(ITEM_CONSUMPTION, item, 1, 1);
        }
        if (item != 21) {
            gSoundManager->PlaySound(5, -1);
        }
    }
}

void FieldController::HandleTouch(cCharacter *character, MenuTouch *touch) {
    switch (mMode) {
        case MODE_FIELD:
            if (!CAdvManager::GetInstance()->mScript->IsRunning()) {
                this->HandleFieldTouch(character, touch);
            }
            break;
        case MODE_MENU:
            this->HandleMenuTouch(character, touch);
            break;
        case MODE_SKILL:
            this->HandleSkillTouch(character, touch);
            break;
        case MODE_MESSAGE:
            this->HandleMessageTouch(character, touch);
            break;
        case MODE_TACTICS:
            this->HandleTacticsTouch(character, touch);
            break;
        case MODE_ITEM:
            this->HandleItemTouch(character, touch);
            break;
        case MODE_GAME_OVER:
            this->HandleGameOverTouch(character, touch);
            break;
        case MODE_BRANCH:
            this->HandleBranchTouch(character, touch);
            break;
    }
}

static inline void CheckMenuButton(MenuTouch *touch) {
    u8 button = MenuManager::GetInstance()->mPressedButton;
    if (MainEffect()->CancelButton(touch, button)) {
        MainEffect()->ResetButtons();
    }
}

static inline bool UseDefaultMessages(Multiplayer *multi) {
    bool wifi = false;
    if (Multiplayer::GetInstance()) {
        wifi = Multiplayer::GetInstance()->mMode == Multiplayer::MODE_WIFI;
    }
    bool useDefault = false;
    if (wifi && multi->GetWifi()->mMatchMode == 0) {
        useDefault = true;
    }
    return useDefault;
}

static inline void SendQuickMessage(Network *network, Multiplayer *multi, u16 slot, const char *text) {
    network->SendMessage(slot, true, multi->IncrementCounter(), text);
}

void FieldController::HandlePadInput(cCharacter *character, s32) {
    if (CAdvManager::GetInstance()->mScript->IsRunning()) {
        return;
    }
    Network *network   = Network::GetInstance();
    Multiplayer *multi = Multiplayer::GetInstance();
    GameData *game     = GetGameData();
    if (!mChoosingMessage) {
        if (Multiplayer::IsActive()) {
            if (gPadPressed & PAD_BUTTON_START) {
                mChoosingMessage = true;
            } else if (gPadPressed & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y)) {
                u8 index;
                if (gPadPressed & PAD_BUTTON_A) {
                    index = game->mMessageButtons[0];
                } else if (gPadPressed & PAD_BUTTON_B) {
                    index = game->mMessageButtons[1];
                } else if (gPadPressed & PAD_BUTTON_X) {
                    index = game->mMessageButtons[2];
                } else if (gPadPressed & PAD_BUTTON_Y) {
                    index = game->mMessageButtons[3];
                }
                const char *text;
                if (UseDefaultMessages(multi)) {
                    text = game->GetDefaultMessage(index);
                } else {
                    text = game->mQuickMessages[index];
                }
                multi->SetMessage(text);
                SendQuickMessage(network, multi, character->GetId(), text);
            }
        }
        if (game->mMapType >= GameData::MAP_TOWER_LOW && game->mMapType <= GameData::MAP_TOWER_HIGH &&
            (gPadPressed & (PAD_BUTTON_L | PAD_BUTTON_R))) {
            MapMenu()->ToggleMessages();
        }
        if (game->mChangingTask || character->mBits.mInputLocked || GetGameData()->mFlags->Test(GameData::FLAG_NO_MOVING)) {
            return;
        }
        bool moving  = false;
        cVecFx32 pos = character->GetPosition();
        if (!CAdvManager::GetInstance()->mScript->IsRunning()) {
            if (gPadHeld & PAD_KEY_UP) {
                pos.z -= FX32_CONST(0.25);
                moving = true;
            }
            if (gPadHeld & PAD_KEY_DOWN) {
                pos.z += FX32_CONST(0.25);
                moving = true;
            }
            if (gPadHeld & PAD_KEY_LEFT) {
                pos.x -= FX32_CONST(0.25);
                moving = true;
            }
            if (gPadHeld & PAD_KEY_RIGHT) {
                pos.x += FX32_CONST(0.25);
                moving = true;
            }
        }
        if (moving) {
            if (mMode == MODE_SKILL) {
                MenuManager::GetInstance()->CancelShortcutSkill(1);
            }
            MainEffect()->ResetButtons();
            FieldCursor::GetInstance()->Reset();
            GetNetwork()->SendMove(character->GetId(), pos);
        }
    } else if (game->mMultiplayerMode) {
        if (gPadPressed & PAD_KEY_UP) {
            mMessageIndex = (mMessageIndex + 11) % 12;
        } else if (gPadPressed & PAD_KEY_DOWN) {
            mMessageIndex = (mMessageIndex + 13) % 12;
        } else if (gPadPressed & PAD_BUTTON_A) {
            const char *text;
            if (UseDefaultMessages(multi)) {
                text = game->GetDefaultMessage(mMessageIndex);
            } else {
                text = game->mQuickMessages[mMessageIndex];
            }
            multi->SetMessage(text);
            SendQuickMessage(network, multi, character->GetId(), text);
            mChoosingMessage = false;
        } else if (gPadPressed & PAD_BUTTON_START) {
            mChoosingMessage   = false;
            MapMenu()->mRedraw = true;
        }
    } else {
        mChoosingMessage   = false;
        MapMenu()->mRedraw = true;
    }
}

struct TouchAction {
    enum Type {
        Move,
        Attack,
        Interact,
        None
    };
    /* 00 */ Type mType;
    /* 04 */ u8 mCursor;
    /* 08 */ s32 mTargetType;
    /* 0C */ u8 mTarget;
    /* 10 */ cVecFx32 mPosition;
    /* 20 */
};

void FieldController::HandleFieldTouch(cCharacter *character, MenuTouch *touch) {
    Network *network = Network::GetInstance();
    TouchAction action;
    action.mType   = TouchAction::None;
    action.mCursor = 0;
    action.mTarget = 255;
    action.mPosition.Set(0, 0, 0);
    if (MenuManager::GetInstance()->mButtonsEnabled) {
        u8 result = MainEffect()->HandleTouch(touch, 0);
        if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
            FieldCursor::GetInstance()->mEnabled = false;
            if (!result) {
                MainEffect()->ResetButtons();
                FieldCursor::GetInstance()->mEnabled = true;
            }
        }
        CheckMenuButton(touch);
        if (GetGameData()->mMode == 6) {
            if (character->mEventMoveState == 1) {
                static_cast<cAction *>(character)->CancelMove(1);
            }
            return;
        }
    }
    if (FieldCursor::GetInstance()->mEnabled && !(gPadHeld & PAD_PLUS_KEY_MASK) &&
        ((touch->flags & MenuTouch::Down) || FieldCursor::GetInstance()->mTouchActive)) {
        if (!character || character->mBits.mInputLocked) {
            return;
        }
        cCharacter *target = NULL;
        cVecFx32 pos;
        u8 x, y;
        FieldCursor::GetInstance()->GetTouch(&x, &y);
        if (FieldCursor::GetInstance()->mTouchActive) {
            this->ScreenToWorld(x, y, &pos, 0);
        } else {
            this->ScreenToWorld(touch->x, touch->y, &pos, 0);
        }
        if (!FieldCursor::GetInstance()->mTouchActive) {
            target = this->PickEnemyFirst(touch->x, touch->y, character, false);
        }
        if (target && !(touch->flags & MenuTouch::Held)) {
            if (target->mMotion != cCharacter::MOTION_DEAD) {
                pos.Set(target->GetPosition());
                switch (target->GetAppearance().mKind) {
                    case CharacterAppearance::KIND_ENEMY: {
                        cAction *ally;
                        if (mCharacter != -1 &&
                            (ally = static_cast<cAction *>(gCharacterManager->GetCharacter(mCharacter))) != NULL) {
                            ally->mOrderedTarget = target->GetId();
                            FieldCursor::GetInstance()->Reset();
                        } else {
                            u8 id               = target->GetId();
                            FieldCursor *cursor = FieldCursor::GetInstance();
                            cursor->SetUnit(id, 2, true);
                            character->mTarget = target;
                            action.mCursor     = 2;
                            action.mType       = TouchAction::Attack;
                            action.mTargetType = 0;
                            action.mTarget     = target->GetId();
                        }
                        mCharacter = -1;
                        break;
                    }
                    case CharacterAppearance::KIND_PLAYER:
                        if (!Multiplayer::IsActive() && target->GetId() != 0) {
                            this->DeselectCharacter();
                            if (target->mSkillId == 255) {
                                u8 id               = target->GetId();
                                FieldCursor *cursor = FieldCursor::GetInstance();
                                cursor->SetUnit(id, 5, true);
                                cAction *ally = static_cast<cAction *>(target);
                                ally->SetThink(cAction::THINK_ORDERED);
                                ally->mOrderedTarget = 255;
                                mCharacter           = target->GetId();
                            }
                        }
                        break;
                    case CharacterAppearance::KIND_NPC:
                    case CharacterAppearance::KIND_HUMAN_NPC: {
                        this->DeselectCharacter();
                        u8 id               = target->GetId();
                        FieldCursor *cursor = FieldCursor::GetInstance();
                        cursor->SetUnit(id, 3, true);
                        action.mType       = TouchAction::Interact;
                        action.mCursor     = 1;
                        action.mTargetType = 0;
                        action.mTarget     = target->GetId();
                        break;
                    }
                }
            } else {
                target = NULL;
            }
        }
        if (!target) {
            this->DeselectCharacter();
            if (!(touch->flags & MenuTouch::Held) && (touch->flags & MenuTouch::Down)) {
                FieldCursor::GetInstance()->ClearTouch();
            }
            s32 dx = abs(touch->x - touch->previousX);
            s32 dy = abs(touch->y - touch->previousY);
            if (dx < 3 && dy < 3) {
                if (!FieldCursor::GetInstance()->mTouchActive) {
                    ++FieldCursor::GetInstance()->mHoldTime;
                    if (FieldCursor::GetInstance()->mHoldTime >= 30) {
                        FieldCursor::GetInstance()->SetTouch(touch->x, touch->y);
                    }
                } else {
                    dx = abs(touch->x - x);
                    dy = abs(touch->y - y);
                    if (dx >= 3 && dy >= 3) {
                        FieldCursor::GetInstance()->ClearTouch();
                    }
                }
            } else {
                FieldCursor::GetInstance()->ClearTouch();
            }
            if (!FieldCursor::GetInstance()->mTouchActive) {
                if (!(touch->flags & MenuTouch::Held) || FieldCursor::GetInstance()->mSequence != 0) {
                    FieldCursor::GetInstance()->SetPosition(pos, 0, true);
                } else {
                    FieldCursor::GetInstance()->SetPosition(pos, 0, false);
                }
            } else {
                FieldCursor::GetInstance()->SetPosition(pos, 0, false);
            }
            action.mType       = TouchAction::Move;
            action.mCursor     = 0;
            action.mTargetType = 1;
            action.mPosition.Set(pos);
        }
        if (!CAdvManager::GetInstance()->mScript->IsRunning()) {
            switch (action.mType) {
                case TouchAction::Move:
                    if (!GetGameData()->mFlags->Test(GameData::FLAG_NO_MOVING) &&
                        VEC_Distance(&character->GetPosition(), &action.mPosition) > FX32_CONST(0.1)) {
                        network->SendMove(character->GetId(), action.mPosition);
                    }
                    break;
                case TouchAction::Attack:
                    if (!GetGameData()->mFlags->Test(GameData::FLAG_NO_ATTACKING) && GetGameData()->mGimmick != 10) {
                        network->SendAttack(character->GetId(), action.mTarget);
                    }
                    break;
                case TouchAction::Interact:
                    network->SendInteract(character->GetId(), action.mTarget);
                    break;
            }
        }
    }
}

void FieldController::HandleMenuTouch(cCharacter *, MenuTouch *touch) {
    MenuManager *manager = MenuManager::GetInstance();
    cFieldMenuMode *menu = MenuManager::GetInstance()->GetMainMenu();
    if (menu->mMenuId == 0) {
        if (menu->mState == 6) {
            this->SetMode(MODE_FIELD);
            mPaused    = 0;
            mHideWorld = 0;
        }
    } else if (menu->mState == 5 && !MenuManager::GetInstance()->IsFieldMenuFading()) {
        u8 result = menu->HandleTouch(touch, 0);
        if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held) && !result) {
            menu->ResetButtons();
        }
        menu->CancelButton(touch, MenuManager::GetInstance()->mPressedButton);
    }
}

void FieldController::HandleSkillTouch(cCharacter *, MenuTouch *touch) {
    if (!MainEffect()->HandleTouch(touch, 0)) {
        SkillManager::GetInstance()->UpdateTargeting();
    }
}

void FieldController::HandleMessageTouch(cCharacter *, MenuTouch *touch) {
    if (MainEffect()->mPrinting && MainEffect()->GetCharDelay()) {
        if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
            MainEffect()->FinishText();
        }
    } else if (!MainEffect()->mPrinting && !MainEffect()->GetCharDelay() && !MainEffect()->GetCharTimer()) {
        if (MainEffect()->mShowBranches) {
            MainEffect()->HandleBranchTouch(touch, 0);
            if (!MainEffect()->mShowBranches) {
                FieldCursor::GetInstance()->Reset();
                MainEffect()->CloseMessage(false);
            }
            CheckMenuButton(touch);
        } else if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
            CAdvManager::GetInstance()->mMessage->mSpeakerId = -1;
            if (!MainEffect()->mHasNextPage) {
                if (MainEffect()->mBranch != -1) {
                    u16 count = MainEffect()->mBranch;
                    MainEffect()->SetBranchSelect(count);
                } else {
                    FieldCursor::GetInstance()->Reset();
                    MainEffect()->CloseMessage(false);
                }
            } else {
                MainEffect()->ShowNextPage();
            }
        }
    }
    if (!MainEffect()->mPrinting && MainEffect()->GetCharDelay() == 1 && !MainEffect()->GetCharTimer() &&
        (touch->flags & MenuTouch::Released)) {
        this->SetMode(MODE_FIELD);
    }
}

void FieldController::HandleTacticsTouch(cCharacter *, MenuTouch *touch) {
    u8 result = MainEffect()->HandleTouch(touch, 0);
    if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held) && !result) {
        MainEffect()->ResetButtons();
        MainEffect()->CloseTacticsWindow();
        this->SetMode(MODE_FIELD);
        return;
    }
    CheckMenuButton(touch);
}

void FieldController::HandleItemTouch(cCharacter *character, MenuTouch *touch) {
    if (MainEffect()->HandleTouch(touch, 0)) {
        return;
    }
    if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
        cCharacter *target = gFieldController->PickCharacter(touch->x, touch->y, NULL, true);
        if (target) {
            mItemTarget        = target->GetId();
            mPickingItemTarget = true;
            return;
        }
        MainEffect()->ResetButtons();
        this->SetMode(MODE_FIELD);
        if (GetGameData()->mMultiplayerMode == Multiplayer::MODE_NONE &&
            !GetGameData()->mFlags->Test(GameData::FLAG_NO_PARTY_PICKING)) {
            u8 slot = 0;
            for (u8 i = 0; i < 2; ++i) {
                if (MainEffect()->HitButton(touch, 10 + i)) {
                    slot = i + 1;
                    break;
                }
            }
            if (slot) {
                this->UseItem(character->GetId(), slot);
                mPickingItemTarget = false;
                mItemTarget        = 255;
            }
        }
    } else if (mPickingItemTarget && (touch->flags & MenuTouch::Released)) {
        MainEffect()->ResetButtons();
        this->SetMode(MODE_FIELD);
        mPickingItemTarget = false;
        cCharacter *target = gFieldController->PickCharacter(touch->x, touch->y, NULL, true);
        if (!target) {
            mItemTarget = 255;
            return;
        }
        if (mItemTarget != target->GetId()) {
            mItemTarget = 255;
            return;
        }
        mItemTarget = 255;
        this->UseItem(character->GetId(), target->GetId());
    }
}

void FieldController::HandleGameOverTouch(cCharacter *, MenuTouch *touch) {
    MainEffect()->HandleGameOverTouch(touch, 0);
    CheckMenuButton(touch);
}

void FieldController::HandleBranchTouch(cCharacter *, MenuTouch *touch) {
    MainEffect()->HandleBranchTouch(touch, 0);
    CheckMenuButton(touch);
}

bool FieldController::UseItem(u8 source, u8 target) {
    u8 item;
    u16 rate;
    u16 localId;
    Network *network;
    network                        = Network::GetInstance();
    cCharacterManager *manager     = gCharacterManager;
    cCharacter *user               = manager->GetCharacter(source);
    cCharacter *unit               = manager->GetCharacter(target);
    item                           = ShortcutManager::GetInstance()->GetId();
    u32 type                       = Inventory::GetInstance()->GetConsumptionType(item);
    CharacterAppearance appearance = unit->GetAppearance();
    rate                           = 0;
    if (type == 6) {
        if (appearance.mKind == CharacterAppearance::KIND_PLAYER) {
            if (unit->IsDead() == false) {
                return false;
            }
        } else {
            return false;
        }
    } else {
        if (appearance.mKind != CharacterAppearance::KIND_PLAYER) {
            return false;
        }
        if (type == 9) {
            localId = 0;
            if (Multiplayer::GetInstance()) {
                localId = Multiplayer::GetInstance()->GetLocalId();
            }
            u8 id = unit->GetId();
            if (id != localId) {
                return false;
            }
        }
        if (unit->IsDead() == true) {
            return false;
        }
        if (type <= 1) {
            rate = RandomRangeInclusive(0, 100);
        }
    }
    network->SendItemUse(user->GetId(), unit->GetId(), item, rate);
    return true;
}

void FieldController::CheckAreas() {
    if (CAdvManager::GetInstance()->mScript->IsRunning() || GetGameData()->mFlags->Test(GameData::FLAG_NO_AREAS) == true ||
        GetGameData()->mChangingTask) {
        return;
    }
    s32 first, last;
    Network *network = Network::GetInstance();
    first            = 0;
    if (GetGameData()->mMultiplayerMode == Multiplayer::MODE_NONE) {
        first = Multiplayer::GetLocalPlayerId();
        last  = first + 1;
    } else if (GetGameData()->mMapType != GameData::MAP_TOWER_CHAT) {
        s32 highest = 0;
        for (s32 i = 1; i < 3; ++i) {
            if (gCharacterManager->GetCharacter(i)) {
                highest = i;
            }
        }
        if (highest != Multiplayer::GetLocalPlayerId()) {
            last = 0;
        } else {
            last = 3;
        }
    } else {
        first = Multiplayer::GetLocalPlayerId();
        last  = first + 1;
    }

    for (s32 i = first; i < last; ++i) {
        cCharacter *character = gCharacterManager->GetCharacter(i);
        if (!character) {
            continue;
        }
        CMapScript *script = CMapScript::GetInstance();
        s32 index          = script->FindArea(&character->GetPosition());
        if (index == -1) {
            continue;
        }
        CMapScript::Area area = CMapScript::GetInstance()->mAreas[index];
        cVecFx32 position;
        switch (area.mAction) {
            case 0:
            case 1:
                if (FadeManager::GetInstance()->mFading) {
                    return;
                }
                this->ChangeMap(area.mMapType, area.mMapNo, area.mPosNo, 0);
                break;
            case 2: {
                if (area.mProgressLow > GetGameData()->mProgress || area.mProgressHigh < GetGameData()->mProgress ||
                    (area.mEnableFlag != -1 && !GetGameData()->mFlags->Test(area.mEnableFlag)) ||
                    (area.mDisableFlag != -1 && GetGameData()->mFlags->Test(area.mDisableFlag))) {
                    break;
                }
                if (MainEffect()->mTacticsWindow) {
                    MainEffect()->CloseTacticsWindow();
                }
                cAction *unit = static_cast<cAction *>(gCharacterManager->GetCharacter(i));
                if (unit) {
                    unit->ClearFlag(cCharacter::FLAG_BATTLE_STANCE);
                    unit->mActionState = 4;
                    unit->SetManualAction(0);
                    unit->Stand();
                    FieldCursor::GetInstance()->ClearTouch();
                    mIgnoreMoves = true;
                }
                CAdvManager::GetInstance()->mScript->Start(area.mScript);
                SkillManager::GetInstance()->StopAll();
                EffectManager::GetInstance()->RemoveSkillEffects();
                AttackManager::GetInstance()->Clear();
                break;
            }
            case 3: {
                GameData *game = GetGameData();
                if (!game->GetDungeonSyncPhase() && GetGameData()->mExitRequest != 2) {
                    network->SendMapChange(i, game->mFloor, area.mMapNo, area.mPosNo);
                    GetGameData()->SetNextDungeonNo(area.mMapNo);
                    GetGameData()->SetNextPosition(area.mPosNo);
                    GetGameData()->mExitRequest = 1;
                }
                return;
            }
            case 4:
                if (GetGameData()->IsGimmickCleared() && GetGameData()->mExitRequest != 1) {
                    switch (GetGameData()->GetDungeonSyncPhase()) {
                        case GameData::DUNGEON_SYNC_NONE:
                            if (Multiplayer::GetLocalPlayerId() == 0) {
                                cMap::CreateMultiDungeon();
                                GetGameData()->SetDungeonSyncPhase(GameData::DUNGEON_SYNC_LAYOUT);
                            } else {
                                GetGameData()->SetDungeonSyncPhase(GameData::DUNGEON_SYNC_REQUESTED);
                                GetNetwork()->SendDungeonRequest(i);
                            }
                            GetGameData()->mExitRequest = 2;
                            this->BeginDungeonSync(true);
                            break;
                        case GameData::DUNGEON_SYNC_REQUESTED:
                            if (Multiplayer::GetLocalPlayerId()) {
                                GetNetwork()->SendDungeonRequest(i);
                            }
                            break;
                        case GameData::DUNGEON_SYNC_LAYOUT:
                        case GameData::DUNGEON_SYNC_FIRST_ENEMY_BLOCK:
                        case GameData::DUNGEON_SYNC_SECOND_ENEMY_BLOCK:
                        case 5:
                            break;
                    }
                    return;
                }
                break;
            case 5:
                CAdvManager::GetInstance()->mScript->Start(area.mScript);
                break;
        }
    }
}

void FieldController::DeselectCharacter() {
    if (mCharacter != -1) {
        cAction *character = static_cast<cAction *>(gCharacterManager->GetCharacter(mCharacter));
        if (character) {
            character->mOrderedTarget = 255;
            character->SetThink(cAction::THINK_FOLLOW);
        }
        mCharacter = -1;
        FieldCursor::GetInstance()->Reset();
    }
}

static inline void SetMapPosition(FieldController *field, VecFx32 pos) {
    field->mPosition.Set(pos);
}

void FieldController::ChangeMap(s32 type, s32 number, s32 position, u8 white) {
    fx32 x, y, z;
    u16 previousId, localId;
    GameData *game             = GetGameData();
    cCharacterManager *manager = gCharacterManager;
    MenuManager *menu          = MenuManager::GetInstance();
    game->mChangingTask        = true;
    cCharacter *character      = manager->GetCharacter(Multiplayer::GetLocalPlayerId());
    gCharacterManager->ClearSpawns();
    if (CAdvManager::GetInstance()->mScript->IsRunning() == false) {
        game->mFlags->Clear(GameData::FLAG_NO_INITIAL_SPAWNS);
        game->mFlags->Clear(GameData::FLAG_NO_SPAWNS);
    }
    if ((s16) gMapNameMessages[(u8) type] != (s16) gMapNameMessages[(u8) game->mMapType] &&
        CAdvManager::GetInstance()->mScript->IsRunning() == false) {
        game->mFlags->Clear(GameData::FLAG_FIELD_INTRO_SHOWN);
    }
    if (type == GameData::MAP_WORLD) {
        game->mMode = 5;
        if (CAdvManager::GetInstance()->mScript->IsRunning() == false) {
            FadeManager::GetInstance()->FadeOut(true, true, white == 1 ? 1 : 0, 8);
            menu->mPreviousSubMenuId  = 255;
            menu->mPreviousMainMenuId = 255;
        }
    } else if (type >= GameData::MAP_GEFFEN_MENU && type <= GameData::MAP_LIGHTHALZEN_MENU) {

        u16 eventType = 255;
        u8 eventNo;

        if (!MenuManager::GetInstance()->mContinued) {
            LuaScript lua;
            lua.Open();
            lua_settop(lua.mState, 0);
            CommonScript::GetInstance()->Register(&lua);
            s32 town;
            switch (type) {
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
            eventType = lua.GetIntField("%s%s", "TownEventTbl", "MapType");
            eventNo   = lua.GetIntField("%s%s", "TownEventTbl", "MapNo");
            x         = lua.GetFixedField("%s%s", "TownEventTbl", "PosX");
            y         = lua.GetFixedField("%s%s", "TownEventTbl", "PosY");
            z         = lua.GetFixedField("%s%s", "TownEventTbl", "PosZ");
            lua.Close();
        }
        if (eventType != 255) {
            u8 previous      = game->mMapType;
            mPreviousMapType = previous;
            game->mMapType   = eventType;
            game->mMapNo     = eventNo;
            game->mPosNo     = -1;
            cVecFx32 pos;
            pos.x = x;
            pos.y = y;
            pos.z = z;
            SetMapPosition(this, pos);
            game->mMode = 4;
            static_cast<cCell3DCharacter *>(manager->GetCharacter(Multiplayer::GetLocalPlayerId()))->func_0204e874(pos);
            MenuManager::GetInstance()->mFadeSubScreen = previous != eventType;
            if (CAdvManager::GetInstance()->mScript->IsRunning() == false) {
                FadeManager::GetInstance()->FadeOut(true, previous != eventType, 0, 8);
            }
        } else {
            char file[64];
            sprintf(file, "/script/dat/maptype%02d.lbn", type);
            CMapScript::GetInstance()->LoadType(file);
            game->mMapType = type;
            if (MenuManager::GetInstance()->mShopTown == -1 && !game->mFlags->Test(GameData::FLAG_RETURN_TO_TOWN_MENU)) {
                menu->ChangeMenus(39, 8);
            } else {
                menu->ChangeMenus(39, 0);
            }
        }
    } else {
        cVecFx32 pos;
        u8 previous        = game->mMapType;
        Multiplayer *multi = Multiplayer::GetInstance();
        mPreviousMapType   = previous;
        game->mMapType     = type;
        game->mMapNo       = number;
        game->mPosNo       = position;
        const VecFx32 *destination;
        if (position != -1) {
            destination = &CMapScript::GetInstance()->mPositions[position];
        } else {
            previousId = 0;
            if (Multiplayer::GetInstance()) {
                previousId = Multiplayer::GetInstance()->GetLocalId();
            }
            destination = &static_cast<const VecFx32 &>(manager->GetCharacter(previousId)->GetPosition());
        }
        pos.Set(*destination);
        SetMapPosition(this, pos);
        game->mMode = 4;
        localId     = 0;
        if (Multiplayer::GetInstance()) {
            localId = Multiplayer::GetInstance()->GetLocalId();
        }
        static_cast<cCell3DCharacter *>(manager->GetCharacter(localId))->func_0204e874(pos);
        MenuManager::GetInstance()->mFadeSubScreen = previous != type;
        if (type == GameData::MAP_TOWER_CHAT) {
            WifiConnection::GetInstance()->SetDisconnecting(true);
            game->mConnectedPlayers = Multiplayer::GetInstance()->GetAidBitmap();
        }
        if (CAdvManager::GetInstance()->mScript->IsRunning() == false) {
            FadeManager::GetInstance()->FadeOut(true, previous != type, 0, 8);
        }
        MainEffect()->ResetButtons();
        if (multi) {
            multi->ResetTimers();
            multi->ClearEvents();
            multi->ClearActions();
        }
    }
    character->vfunc_58(0);
    character->ClearFlag(cCharacter::FLAG_INPUT_LOCKED);
    if (!character->mStats.mSettings.mBits.mDead) {
        character->Stand();
    }
    FieldCursor::GetInstance()->ClearTouch();
    for (s32 i = 0; i < 3; ++i) {
        cAction *unit = static_cast<cAction *>(gCharacterManager->GetCharacter(i));
        if (unit) {
            if (Multiplayer::IsActive()) {
                unit->mActionState = 4;
            } else if (unit->mStats.mSettings.mBits.mDead) {
                unit->mBits.mHidden = 1;
                unit->SetFlag(cCharacter::FLAG_NO_CHARACTER_COLLISION);
                unit->SetFlag(cCharacter::FLAG_SHADOW_HIDDEN);
            }
            unit->ClearFlag(cCharacter::FLAG_BATTLE_STANCE);
        }
    }
}

void FieldController::RestoreParty() {
    GameData *game             = GetGameData();
    cCharacterManager *manager = gCharacterManager;
    game->mFlags->Clear(GameData::FLAG_NO_AI);
    game->mFlags->Clear(GameData::FLAG_NO_AREAS);
    game->mFlags->Clear(GameData::FLAG_AI_SKILLS);
    mMenuEnabled = true;
    for (s32 i = 0; i < 3; ++i) {
        cCharacter *character = manager->GetCharacter(i);
        if (character) {
            character->mStats.SetHp(manager->GetCharacter(i)->mStats.GetMaxHp());
            character->mStats.SetSp(manager->GetCharacter(i)->mStats.mBase.mMaxSp);
            character->mStats.SetDead(false);
        }
    }
}

void FieldController::BeginDungeonSync(bool fade) {
    mAidBitmap   = Multiplayer::GetInstance()->GetAidBitmap();
    mReadyBitmap = 0;
    mUnk_FA8     = 0;
    mWaitTime    = 501;
    mWaitStart   = 0;
    for (u32 i = 0; i < 3; ++i) {
        cAction *unit = static_cast<cAction *>(gCharacterManager->GetCharacter(i));
        if (unit) {
            unit->CancelAction();
        }
    }
    if (fade) {
        FadeManager::GetInstance()->FadeOut(true, false, 0, 8);
        static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())->SetGoalVisible(false);
    }
}

static inline void WaitForPeers(FieldController *field) {
    if (field->mWaitTime == 501 && field->mReadyBitmap == field->mAidBitmap) {
        field->mWaitTime  = 500;
        field->mWaitStart = OS_GetTick();
    }
    if (field->mWaitTime < 501) {
        OSTick elapsed   = OS_GetTick() - field->mWaitStart;
        Network *network = Network::GetInstance();
        network->SendCountdown(0, 500 - OS_TicksToMilliSeconds(elapsed));
    }
}

static inline void ReceiveCountdown(FieldController *field) {
    if (field->mReadyBitmap == field->mAidBitmap && field->mWaitTime == 501) {
        u32 packet = GetNetwork()->FindPacket(0, Network::PACKET_COUNTDOWN, NULL);
        if (packet) {
            field->mWaitTime  = GetNetwork()->ReadCountdown(packet);
            field->mWaitStart = OS_GetTick();
        }
    }
}

static inline bool CountdownFinished(FieldController *field) {
    return field->mWaitTime < 501 && field->mWaitTime < OS_TicksToMilliSeconds(OS_GetTick() - field->mWaitStart);
}

static inline void NextPhase(FieldController *field, u8 phase) {
    GetGameData()->SetDungeonSyncPhase(phase);
    field->mReadyBitmap = 0;
    field->mUnk_FA8     = 0;
    field->mWaitTime    = 501;
    u16 id              = Multiplayer::GetLocalPlayerId();
}

// The client acknowledges a layout or enemy block only after two consecutive packets agree.
void FieldController::SyncDungeonLayout() {
    s8 areas[9];
    u8 routes[9];
    u32 values[4];
    s8 floor, type, number, gimmick, start, goal;
    u32 packet;
    if (Multiplayer::GetLocalPlayerId() == 0) {
        for (u32 i = 1; i < 3; ++i) {
            if (Multiplayer::GetInstance()->IsConnected(i) && !(mReadyBitmap & (1 << i))) {
                packet = GetNetwork()->FindPacket(i, Network::PACKET_DUNGEON_LAYOUT, NULL);
                if (packet && GetNetwork()->ReadDungeonLayoutReady(packet)) {
                    mReadyBitmap |= (1 << i) + 1;
                }
            }
        }
        WaitForPeers(this);
    } else if (mReadyBitmap == 0) {
        packet = GetNetwork()->FindPacket(0, Network::PACKET_DUNGEON_LAYOUT, NULL);
        if (packet) {
            GetNetwork()->ReadDungeonLayout(packet, &floor, &type, &number, &gimmick, &start, &goal);
            GetGameData()->SetFloor(floor);
            GetGameData()->SetDungeonType(type);
            GetGameData()->SetDungeonNo(number);
            GetGameData()->SetGimmick(gimmick);
            GetGameData()->SetStart(start);
            GetGameData()->SetGoal(goal);
            for (u32 i = 0; i < 9; ++i) {
                areas[i] = GetNetwork()->ReadDungeonArea(packet, i);
                GetGameData()->SetArea(i, areas[i]);
                routes[i] = GetNetwork()->ReadDungeonRoutes(packet, i);
                GetGameData()->SetRoutes(i, routes[i]);
                if (i < 4) {
                    values[i] = GetNetwork()->ReadDungeonGimmickData(packet, i);
                    GetGameData()->SetGimmickData(i, values[i]);
                }
            }
            mReadyBitmap = 1;
        }
    } else if (mReadyBitmap == 1) {
        packet = GetNetwork()->FindPacket(0, Network::PACKET_DUNGEON_LAYOUT, NULL);
        if (packet) {
            bool same = true;
            GetNetwork()->ReadDungeonLayout(packet, &floor, &type, &number, &gimmick, &start, &goal);
            if (floor != GetGameData()->GetFloor()) {
                GetGameData()->SetFloor(floor);
                same = false;
            }
            if (type != GetGameData()->GetDungeonType()) {
                GetGameData()->SetDungeonType(type);
                same = false;
            }
            if (number != GetGameData()->GetDungeonNo()) {
                GetGameData()->SetDungeonNo(number);
                same = false;
            }
            if (gimmick != GetGameData()->GetGimmick()) {
                GetGameData()->SetGimmick(gimmick);
                same = false;
            }
            if (start != GetGameData()->GetStart()) {
                GetGameData()->SetStart(start);
                same = false;
            }
            if (goal != GetGameData()->GetGoal()) {
                GetGameData()->SetGoal(goal);
                same = false;
            }
            for (u32 i = 0; i < 9; ++i) {
                areas[i] = GetNetwork()->ReadDungeonArea(packet, i);
                if (areas[i] != GetGameData()->GetArea(i)) {
                    GetGameData()->SetArea(i, areas[i]);
                    same = false;
                }
                routes[i] = GetNetwork()->ReadDungeonRoutes(packet, i);
                if (routes[i] != GetGameData()->GetRoutes(i)) {
                    GetGameData()->SetRoutes(i, routes[i]);
                    same = false;
                }
                if (i < 4) {
                    values[i] = GetNetwork()->ReadDungeonGimmickData(packet, i);
                    if (values[i] != GetGameData()->GetGimmickData(i)) {
                        GetGameData()->SetGimmickData(i, values[i]);
                        same = false;
                    }
                }
            }
            if (same) {
                mReadyBitmap = mAidBitmap;
            }
        }
    } else {
        ReceiveCountdown(this);
    }

    GameData *game = GetGameData();
    floor          = game->GetFloor();
    type           = game->GetDungeonType();
    number         = game->GetDungeonNo();
    gimmick        = game->GetGimmick();
    start          = game->GetStart();
    goal           = game->GetGoal();
    for (u32 i = 0; i < 9; ++i) {
        areas[i]  = game->GetArea(i);
        routes[i] = game->GetRoutes(i);
        if (i < 4) {
            values[i] = game->GetGimmickData(i);
        }
    }
    u16 id           = Multiplayer::GetLocalPlayerId();
    Network *network = Network::GetInstance();
    network->SendDungeonLayout(id, floor, type, number, gimmick, start, goal, areas, routes, values,
                               mReadyBitmap == mAidBitmap);
    if (CountdownFinished(this)) {
        NextPhase(this, GameData::DUNGEON_SYNC_FIRST_ENEMY_BLOCK);
    }
}

template <u32 First, u32 Count> static inline void LoadEnemies(s16 (*enemies)[5]) {
    for (u32 i = 0; i < Count; ++i) {
        for (u32 j = 0; j < 5; ++j) {
            enemies[i][j] = GetGameData()->GetEnemy(i + First, j);
        }
    }
}

template <u32 First, u32 Count> static inline void SyncEnemies(FieldController *field) {
    s16 enemies[Count][5];
    u32 message = First == 0 ? Network::PACKET_FIRST_ENEMY_BLOCK : Network::PACKET_SECOND_ENEMY_BLOCK;
    u32 packet;
    if (Multiplayer::GetLocalPlayerId() == 0) {
        for (u32 i = 1; i < 3; ++i) {
            if (Multiplayer::GetInstance()->IsConnected(i) && !(field->mReadyBitmap & (1 << i))) {
                packet = GetNetwork()->FindPacket(i, message, NULL);
                if (packet && (First == 0 ? GetNetwork()->ReadFirstEnemyBlockReady(packet)
                                          : GetNetwork()->ReadSecondEnemyBlockReady(packet))) {
                    field->mReadyBitmap |= (1 << i) + 1;
                }
            }
        }
        WaitForPeers(field);
    } else if (field->mReadyBitmap == 0) {
        packet = GetNetwork()->FindPacket(0, message, NULL);
        if (packet) {
            for (u32 i = 0; i < Count; ++i) {
                for (u32 j = 0; j < 5; ++j) {
                    if (First == 0) {
                        enemies[i][j] = GetNetwork()->ReadFirstEnemyBlock(packet, i, j);
                    } else {
                        enemies[i][j] = GetNetwork()->ReadSecondEnemyBlock(packet, i, j);
                    }
                    GetGameData()->SetEnemy(i + First, j, enemies[i][j]);
                }
            }
            field->mReadyBitmap = 1;
        }
    } else if (field->mReadyBitmap == 1) {
        packet = GetNetwork()->FindPacket(0, message, NULL);
        if (packet) {
            bool same = true;
            for (u32 i = 0; i < Count; ++i) {
                for (u32 j = 0; j < 5; ++j) {
                    if (First == 0) {
                        enemies[i][j] = GetNetwork()->ReadFirstEnemyBlock(packet, i, j);
                    } else {
                        enemies[i][j] = GetNetwork()->ReadSecondEnemyBlock(packet, i, j);
                    }
                    if (enemies[i][j] != GetGameData()->GetEnemy(i + First, j)) {
                        GetGameData()->SetEnemy(i + First, j, enemies[i][j]);
                        same = false;
                    }
                }
            }
            if (same) {
                field->mReadyBitmap = field->mAidBitmap;
            }
        }
    } else {
        ReceiveCountdown(field);
    }
    LoadEnemies<First, Count>(enemies);
    u16 id           = Multiplayer::GetLocalPlayerId();
    Network *network = Network::GetInstance();
    if (First == 0) {
        network->SendFirstEnemyBlock(id, &enemies[0][0], field->mReadyBitmap == field->mAidBitmap);
    } else {
        network->SendSecondEnemyBlock(id, &enemies[0][0], field->mReadyBitmap == field->mAidBitmap);
    }
}

void FieldController::SyncFirstEnemyBlock() {
    SyncEnemies<0, 5>(this);
    if (CountdownFinished(this)) {
        NextPhase(this, GameData::DUNGEON_SYNC_SECOND_ENEMY_BLOCK);
    }
}

void FieldController::SyncSecondEnemyBlock() {
    SyncEnemies<5, 4>(this);
    if (CountdownFinished(this)) {
        NextPhase(this, GameData::DUNGEON_SYNC_NONE);
        GetGameData()->mFlags->SetRange(GameData::FLAG_SWITCHES, 3, false);
        GetGameData()->mDungeonNo = GetGameData()->mStart;
        GameData *dungeon         = GetGameData();
        this->ChangeMap(dungeon->mDungeonType, dungeon->mAreas[dungeon->mDungeonNo], 0, 0);
        MenuManager::GetInstance()->GetMainMenu()->ResetButtons();
    }
}
