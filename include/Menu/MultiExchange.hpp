#pragma once

#include "Character/cCharacter.hpp"
#include "Menu/MultiStart.hpp"

namespace MultiMenu {
    template <class T> inline s32 ExchangeUnit() {
        return T::MULTIPLAYER_LOBBY ? 16 + Multiplayer::GetLocalPlayerId() : 0;
    }

    template <class T, int Packet> inline void CheckReady(T &menu, u16 localId = Multiplayer::GetLocalPlayerId()) {
        if (localId == 0) {
            if (!(menu.mReady & 1) && menu.mReceived == menu.mPlayers) {
                menu.mReady |= 1;
            }
            for (u32 i = 1; i < 3; ++i) {
                if (Multiplayer::GetInstance()->IsConnected(i) && !(menu.mReady & (1 << i))) {
                    u32 offset = Network::GetInstance()->FindPacket(i, Packet, NULL);
                    if (offset) {
                        u16 ready;
                        switch (Packet) {
                            case Network::PACKET_FLOOR_VOTE:
                                ready = Network::GetInstance()->ReadFloorReady(offset);
                                break;
                            case Network::PACKET_EXCHANGE_TOKEN:
                                ready = Network::GetInstance()->ReadExchangeReady(offset);
                                break;
                            case Network::PACKET_APPEARANCE:
                                ready = Network::GetInstance()->ReadAppearanceReady(offset);
                                break;
                            case Network::PACKET_STATS:
                                ready = Network::GetInstance()->ReadStatsReady(offset);
                                break;
                            case Network::PACKET_ABILITIES:
                                ready = Network::GetInstance()->ReadAbilitiesReady(offset);
                                break;
                            case Network::PACKET_EQUIPMENT_FIRST_HALF:
                                ready = Network::GetInstance()->ReadEquipmentFirstHalfReady(offset);
                                break;
                            case Network::PACKET_EQUIPMENT_SECOND_HALF:
                                ready = Network::GetInstance()->ReadEquipmentSecondHalfReady(offset);
                                break;
                        }
                        if (ready) {
                            menu.mReady |= 1 << i;
                        }
                    }
                }
            }
            // Equipment packets only require receipt by the host. The other stages wait for every acknowledgment.
            if (menu.mDelay == WAITING &&
                (Packet == Network::PACKET_EQUIPMENT_FIRST_HALF || Packet == Network::PACKET_EQUIPMENT_SECOND_HALF
                     ? menu.mReceived
                     : menu.mReady) == menu.mPlayers) {
                menu.mDelay     = START_DELAY;
                menu.mStartTime = OS_GetTick();
            }
            if (menu.mDelay < WAITING) {
                OSTick elapsed = menu.Elapsed();
                Network::GetInstance()->SendCountdown(0, START_DELAY - OS_TicksToMilliSeconds(elapsed));
            }
        } else if (menu.mReceived == menu.mPlayers && menu.mDelay == WAITING) {
            u32 offset = Network::GetInstance()->FindPacket(0, Network::PACKET_COUNTDOWN, NULL);
            if (offset) {
                menu.mDelay     = Network::GetInstance()->ReadCountdown(offset);
                menu.mStartTime = OS_GetTick();
            }
        }
    }

    template <class T> void ExchangeAppearance(T &menu) {
        cUnit unit;
        GameData *game                = data_020ddb30;
        cCharacterManager *characters = data_020ddb08;
        char *name                    = game->mLoginName;
        u8 gender                     = game->mGender;
        u8 face                       = game->mFace;
        u8 color                      = game->mColor;
        unit                          = *data_020ddb30->GetUnit(ExchangeUnit<T>());
        CharacterAppearance appearance;
        appearance          = unit.mAppearance;
        appearance.mUnitId  = (CharacterAppearance::UnitId)(16 + Multiplayer::GetLocalPlayerId());
        appearance.mHead    = gender * 23 + face;
        appearance.mPalette = gender * 8 + color;
        if (!T::MULTIPLAYER_LOBBY) {
            appearance.mJob += gender * 17;
        }
        bool option = data_020ddb30->IsOptionEnabled(8);

        CheckReady<T, Network::PACKET_APPEARANCE>(menu);
        for (u32 i = 0; i < 3; ++i) {
            if (Multiplayer::GetInstance()->IsConnected(i) && !(menu.mReceived & (1 << i))) {
                if (i == Multiplayer::GetLocalPlayerId()) {
                    cUnit *player = data_020ddb30->GetUnit(16 + i);
                    strcpy(player->mName, name);
                    player->SetAppearance(appearance);
                    player->mFlags |= 1;
                    if (option) {
                        data_020ddb30->mOptions |= 1 << i;
                    } else {
                        data_020ddb30->mOptions &= ~(1 << i);
                    }
                    menu.mReceived |= 1 << i;
                } else {
                    u32 offset = Network::GetInstance()->FindPacket(i, Network::PACKET_APPEARANCE, NULL);
                    if (offset) {
                        char otherName[27];
                        CharacterAppearance other;
                        Network::GetInstance()->ReadAppearance(offset, i, &other);
                        Network::GetInstance()->ReadAppearanceName(offset, otherName);
                        cUnit *player = data_020ddb30->GetUnit(16 + i);
                        player->SetAppearance(other);
                        strcpy(player->mName, otherName);
                        player->mFlags |= 1;
                        if (Network::GetInstance()->ReadAppearanceOption(offset)) {
                            data_020ddb30->mOptions |= 1 << i;
                        } else {
                            data_020ddb30->mOptions &= ~(1 << i);
                        }
                        if (T::MULTIPLAYER_LOBBY) {
                            cCharacter *character = characters->GetCharacter(i);
                            character->SetAppearance(other);
                        }
                        menu.mReceived |= 1 << i;
                    }
                }
            }
        }
        u16 id = Multiplayer::GetLocalPlayerId();
        Network::GetInstance()->SendAppearance(id, appearance, appearance.mJob % 17, option, name,
                                               menu.mReceived == menu.mPlayers);
        if (menu.mDelay < WAITING && menu.mDelay < OS_TicksToMilliSeconds(menu.Elapsed())) {
            menu.SetPage(T::APPEARANCE + 1);
            ResetExchange(menu);
        }
    }

    template <class T> void ExchangeStats(T &menu) {
        cUnit unit;
        unit = *data_020ddb30->GetUnit(ExchangeUnit<T>());
        UnitStats stats;
        stats = unit.mStats;
        CheckReady<T, Network::PACKET_STATS>(menu);
        for (u32 i = 0; i < 3; ++i) {
            if (Multiplayer::GetInstance()->IsConnected(i) && !(menu.mReceived & (1 << i))) {
                if (i == Multiplayer::GetLocalPlayerId()) {
                    cUnit *player  = data_020ddb30->GetUnit(16 + i);
                    player->mStats = stats;
                    player->mFlags |= 1;
                    menu.mReceived |= 1 << i;
                } else {
                    u32 offset = Network::GetInstance()->FindPacket(i, Network::PACKET_STATS, NULL);
                    if (offset) {
                        UnitStats other;
                        Network::GetInstance()->ReadStats(offset, &other);
                        cUnit *player  = data_020ddb30->GetUnit(16 + i);
                        player->mStats = other;
                        player->mFlags |= 1;
                        menu.mReceived |= 1 << i;
                    }
                }
            }
        }
        u16 id = Multiplayer::GetLocalPlayerId();
        Network::GetInstance()->SendStats(id, stats, menu.mReceived == menu.mPlayers);
        if (menu.mDelay < WAITING && menu.mDelay < OS_TicksToMilliSeconds(menu.Elapsed())) {
            menu.SetPage(T::APPEARANCE + 2);
            ResetExchange(menu);
        }
    }

    template <class T> void ExchangeAbilities(T &menu) {
        s32 ids[8]   = {};
        u8 levels[8] = {};

        u32 count = 0;
        u32 i;
        s32 skillId;
        Ability *abilities = data_020ddb30->GetUnit(ExchangeUnit<T>())->mAbilities;
        u8 total           = data_020ddb30->GetUnit(ExchangeUnit<T>())->mAbilityCount;
        for (i = 0; i < total; ++i) {
            Ability &ability = abilities[i];
            skillId          = ability.mSkillId;
            if (cSkillDatabase::GetInstance()->GetSkill(skillId)->GetCategory() == cSkillData::CATEGORY_PASSIVE && count < 8) {
                ids[count]    = ability.mSkillId;
                levels[count] = ability.mLevel;
                ++count;
            }
        }
        CheckReady<T, Network::PACKET_ABILITIES>(menu);
        for (u32 i = 0; i < 3; ++i) {
            if (Multiplayer::GetInstance()->IsConnected(i) && !(menu.mReceived & (1 << i))) {
                if (i == Multiplayer::GetLocalPlayerId()) {
                    u16 id = Multiplayer::GetLocalPlayerId();
                    data_020ddb08->CopyLeaderAbilities(id);
                    menu.mReceived |= 1 << i;
                } else {
                    u32 j;
                    Ability *entry;
                    u32 num;
                    u32 offset = Network::GetInstance()->FindPacket(i, Network::PACKET_ABILITIES, NULL);
                    if (offset) {
                        Ability other[8];
                        num = Network::GetInstance()->GetAbilityCount(offset);
                        j   = 0;
                        if (num) {
                            entry = other;
                            do {
                                Network::GetInstance()->ReadAbility(offset, j, &entry->mSkillId, &entry->mLevel);
                                ++j;
                                ++entry;
                            } while (j < num);
                        }
                        data_020ddb30->GetUnit(16 + i)->SetAbilities(other, num);
                        menu.mReceived |= 1 << i;
                    }
                }
            }
        }
        u16 id = Multiplayer::GetLocalPlayerId();
        Network::GetInstance()->SendAbilities(id, ids, levels, count, menu.mReceived == menu.mPlayers);
        if (menu.mDelay < WAITING && menu.mDelay < OS_TicksToMilliSeconds(menu.Elapsed())) {
            menu.SetPage(T::APPEARANCE + 3);
            ResetExchange(menu);
            if (T::MULTIPLAYER_LOBBY) {
                for (u32 i = 0; i < 3; ++i) {
                    if (i != Multiplayer::GetLocalPlayerId()) {
                        Inventory::GetInstance()->ClearEquipment(16 + i);
                    }
                }
            } else {
                Inventory::GetInstance()->ClearEquipment(16);
                Inventory::GetInstance()->ClearEquipment(17);
                Inventory::GetInstance()->ClearEquipment(18);
            }
        }
    }

    template <class T> inline void FinishEquipmentExchange(T &menu) {
        data_020ddb30->CopyPartyIds();
        data_020ddb08->CreateNetworkParty(1);
        menu.SetLocalCharacter(Multiplayer::GetLocalPlayerId());
        MenuManager::GetInstance()->mTransition                = 8;
        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 46;
        MenuManager::GetInstance()->GetMainMenu()->Close();
        MenuManager::GetInstance()->mTimeLimit = 0xFFFF;
        MenuManager::GetInstance()->ResetTime();
    }

    template <class T, int FirstSlot> void ExchangeEquipment(T &menu) {
        u32 slot;
        Equipment *local;
        Equipment items[4];
        for (u32 i = 0; i < 4; ++i) {
            items[i] = *Inventory::GetInstance()->GetEquippedData(ExchangeUnit<T>(), FirstSlot + i);
        }
        cUnit *unit = data_020ddb30->GetUnit(ExchangeUnit<T>());
        s32 playerId;
        s32 otherJob;
        s32 job = unit->mAppearance.mJob % 17;
        enum {
            PACKET = FirstSlot == 0 ? Network::PACKET_EQUIPMENT_FIRST_HALF : Network::PACKET_EQUIPMENT_SECOND_HALF
        };
        CheckReady<T, PACKET>(menu);
        u32 i, j, offset;
        for (i = 0; i < 3; ++i) {
            if (Multiplayer::GetInstance()->IsConnected(i) && !(menu.mReceived & (1 << i))) {
                if (i == Multiplayer::GetLocalPlayerId()) {
                    for (slot = 0, local = items; slot < 4; ++slot, ++local) {
                        Inventory::GetInstance()->Equip(16 + i, FirstSlot + slot, job, local);
                    }
                    menu.mReceived |= 1 << i;
                } else {
                    offset = Network::GetInstance()->FindPacket(i, PACKET, NULL);
                    if (offset) {
                        playerId = 16 + i;
                        otherJob = data_020ddb30->GetUnit(playerId)->mAppearance.mJob % 17;
                        for (j = 0; j < 4; ++j) {
                            Equipment item;
                            if (FirstSlot == 0) {
                                item = Network::GetInstance()->ReadEquipmentFirstHalf(offset, j);
                            } else {
                                item = Network::GetInstance()->ReadEquipmentSecondHalf(offset, j + 4);
                            }
                            Inventory::GetInstance()->Equip(playerId, FirstSlot + j, otherJob, &item);
                        }
                        menu.mReceived |= 1 << i;
                    }
                }
            }
        }
        u16 id = Multiplayer::GetLocalPlayerId();
        if (FirstSlot == 0) {
            Network::GetInstance()->SendEquipmentFirstHalf(id, items, menu.mReceived == menu.mPlayers);
        } else {
            Network::GetInstance()->SendEquipmentSecondHalf(id, items, menu.mReceived == menu.mPlayers);
        }
        if (menu.mDelay < WAITING && menu.mDelay < OS_TicksToMilliSeconds(menu.Elapsed())) {
            if (FirstSlot == 0) {
                menu.SetPage(T::APPEARANCE + 4);
            } else {
                FinishEquipmentExchange(menu);
            }
            ResetExchange(menu);
        }
    }
} // namespace MultiMenu
