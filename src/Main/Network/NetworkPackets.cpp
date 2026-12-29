#include "Character/cCharacterManager.hpp"
#include "Character/cUnit.hpp"
#include "Item/Equipment.hpp"
#include "Network/Network.hpp"

#pragma thumb on

bool Network::SendPlayer(u16 sender, const char *name, u16 aidBitmap, u16 startRequested) {
    bool result = false;

    if (GetFreeWords() >= 16) {
        WriteWord(0, MakeHeader(sender, PACKET_PLAYER));
        WriteString(1, name, 27);
        WriteWord(14, aidBitmap);
        WriteWord(15, startRequested);
        CommitPacket(16);
        result = true;
    }
    return result;
}

bool Network::ReadPlayerName(u32 offset, char *name) {
    u16 *data   = mData;
    bool result = false;
    MI_CpuFill8(name, 0, 27);
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_PLAYER) {
        MI_CpuCopy8(&data[offset + 1], name, 27);
        result = true;
    }
    return result;
}

u16 Network::ReadStartRequested(u32 offset) {
    return ReadWord(offset, PACKET_PLAYER, 15);
}

u16 Network::ReadAidBitmap(u32 offset) {
    return ReadWord(offset, PACKET_PLAYER, 14);
}

bool Network::SendFloorVote(u16 sender, u16 lastFloorOption, u16 vote, u16 ready) {
    bool result = false;
    if (WasSent() == 1) {
        return false;
    }
    if (GetFreeWords() >= 4) {
        WriteWord(0, MakeHeader(sender, PACKET_FLOOR_VOTE));
        WriteWord(1, lastFloorOption);
        WriteWord(2, vote);
        WriteWord(3, ready);
        CommitPacket(4);
        result = true;
    }
    return result;
}

u16 Network::ReadFloorVote(u32 offset) {
    return ReadWord(offset, PACKET_FLOOR_VOTE, 2);
}

u16 Network::ReadFloorReady(u32 offset) {
    return ReadWord(offset, PACKET_FLOOR_VOTE, 3);
}

bool Network::SendExchangeToken(u16 sender, DWCFriendData token, u16 ready) {
    bool result = false;
    if (WasSent() == 1) {
        return false;
    }
    if (GetFreeWords() >= 8) {
        WriteWord(0, MakeHeader(sender, PACKET_EXCHANGE_TOKEN));
        WriteBytes(1, &token, sizeof(token));
        WriteWord(7, ready);
        CommitPacket(8);
        result = true;
    }
    return result;
}

// The caller must check the packet type before reading the token.
DWCFriendData Network::ReadExchangeToken(u32 offset) {
    DWCFriendData result;
    u16 *data = mData;

    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_EXCHANGE_TOKEN) {
        MI_CpuCopy8(&data[offset + 1], &result, sizeof(result));
    }
    return result;
}

u16 Network::ReadExchangeReady(u32 offset) {
    return ReadWord(offset, PACKET_EXCHANGE_TOKEN, 7);
}

bool Network::WriteLotinItem(u32 index, u16 type, u16 id) {
    bool result = false;
    if (WasSent() == 1) {
        return false;
    }
    if (GetFreeWords() >= 36) {

        WriteWord(3 + index * 2, type);
        WriteWord(4 + index * 2, id);

        result = true;
    }
    return result;
}

bool Network::SendLotinItems(u16 sender, u16 count, u16 ready) {
    bool result = false;
    if (WasSent() == 1) {
        return false;
    }
    if (GetFreeWords() >= 36) {
        WriteWord(0, MakeHeader(sender, PACKET_LOTIN_ITEMS));
        WriteWord(1, count);
        WriteWord(2, ready);
        CommitPacket(36);
        result = true;
    }
    return result;
}

u16 Network::ReadLotinCount(u32 offset) {
    return ReadWord(offset, PACKET_LOTIN_ITEMS, 1);
}

bool Network::ReadLotinItem(u32 offset, u32 index, ItemType *type, u8 *id) {
    u16 *data   = mData;
    bool result = false;
    if (type) {
        *type = ITEM_CONSUMPTION;
    }
    if (id) {
        *id = 0;
    }
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_LOTIN_ITEMS && index < (data + offset)[1]) {
        if (type) {
            *type = (ItemType) data[offset + 3 + index * 2];
        }
        if (id) {
            *id = data[offset + 4 + index * 2];
        }
        result = true;
    }
    return result;
}

u16 Network::ReadLotinItemsReady(u32 offset) {
    return ReadWord(offset, PACKET_LOTIN_ITEMS, 2);
}

bool Network::SendMenuTimeLeft(u16 sender, u16 seconds) {
    bool result = false;

    if (GetFreeWords() >= 2) {
        WriteWord(0, MakeHeader(sender, PACKET_MENU_TIME_LEFT));
        WriteWord(1, seconds);
        CommitPacket(2);
        result = true;
    }
    return result;
}

u16 Network::ReadMenuTimeLeft(u32 offset) {
    return ReadWord(offset, PACKET_MENU_TIME_LEFT, 1);
}

bool Network::SendLotinRoll(u16 sender, u16 index, u16 roll, u16 ready) {
    bool result = false;

    if (GetFreeWords() >= 4) {
        WriteWord(0, MakeHeader(sender, PACKET_LOTIN_ROLL));
        WriteWord(1, index);
        WriteWord(2, roll);
        WriteWord(3, ready);
        CommitPacket(4);
        result = true;
    }
    return result;
}

u16 Network::ReadLotinRollIndex(u32 offset) {
    return ReadWord(offset, PACKET_LOTIN_ROLL, 1);
}

u16 Network::ReadLotinRoll(u32 offset) {
    return ReadWord(offset, PACKET_LOTIN_ROLL, 2);
}

u16 Network::ReadLotinRollsReady(u32 offset) {
    return ReadWord(offset, PACKET_LOTIN_ROLL, 3);
}

bool Network::SendVote(u16 sender, u16 choice, u16 ready) {
    bool result = false;

    if (GetFreeWords() >= 3) {
        WriteWord(0, MakeHeader(sender, PACKET_VOTE));
        WriteWord(1, choice);
        WriteWord(2, ready);
        CommitPacket(3);
        result = true;
    }
    return result;
}

u16 Network::ReadVote(u32 offset) {
    return ReadWord(offset, PACKET_VOTE, 1);
}

u16 Network::ReadVoteReady(u32 offset) {
    return ReadWord(offset, PACKET_VOTE, 2);
}

bool Network::SendCountdown(u16 sender, u16 time) {
    bool result = false;
    if (WasSent() == 1) {
        return false;
    }
    if (GetFreeWords() >= 2) {
        WriteWord(0, MakeHeader(sender, PACKET_COUNTDOWN));
        WriteWord(1, time);
        CommitPacket(2);
        result = true;
    }
    return result;
}

u16 Network::ReadCountdown(u32 offset) {
    return ReadWord(offset, PACKET_COUNTDOWN, 1);
}

bool Network::SendAppearance(u16 sender, CharacterAppearance appearance, s32 job, bool option, const char *name, u16 ready) {
    bool result = false;
    if (WasSent() == 1) {
        return false;
    }
    if (GetFreeWords() >= 21) {
        WriteWord(0, MakeHeader(sender, PACKET_APPEARANCE));
        WriteWord(1, appearance.mJob);
        WriteWord(2, appearance.mHead);
        WriteWord(3, appearance.mPalette);
        WriteWord(4, appearance.mHeadgear);
        WriteWord(5, job);
        WriteWord(6, option);
        WriteString(7, name, 27);
        WriteWord(20, ready);
        CommitPacket(21);
        result = true;
    }
    return result;
}

bool Network::ReadAppearance(u32 offset, u16 id, CharacterAppearance *appearance) {
    u16 *data   = mData;
    bool result = false;
    MI_CpuFill8(appearance, 0, sizeof(*appearance));
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_APPEARANCE) {
        appearance->mUnitId   = static_cast<CharacterAppearance::UnitId>(id + CharacterAppearance::NETWORK_UNIT_BASE);
        appearance->mJob      = (data + offset)[1];
        appearance->mHead     = (data + offset)[2];
        appearance->mPalette  = (data + offset)[3];
        appearance->mHeadgear = (data + offset)[4];
        appearance->mSize     = 0;
        appearance->mKind     = CharacterAppearance::KIND_PLAYER;
        result                = true;
    }
    return result;
}

bool Network::ReadAppearanceOption(u32 offset) {
    u16 *data   = mData;
    bool result = false;

    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_APPEARANCE) {
        result = (data + offset)[6] != 0;
    }
    return result;
}

bool Network::ReadAppearanceName(u32 offset, char *name) {
    u16 *data   = mData;
    bool result = false;
    MI_CpuFill8(name, 0, 27);
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_APPEARANCE) {
        MI_CpuCopy8(&data[offset + 7], name, 27);
        result = true;
    }
    return result;
}

u16 Network::ReadAppearanceReady(u32 offset) {
    return ReadWord(offset, PACKET_APPEARANCE, 20);
}

bool Network::SendStats(u16 sender, UnitStats stats, u16 ready) {
    bool result = false;
    if (WasSent() == 1) {
        return false;
    }
    if (GetFreeWords() >= 20) {
        WriteWord(0, MakeHeader(sender, PACKET_STATS));
        WriteWord(1, stats.mBaseLevel);
        WriteWord(2, stats.mJobLevel);
        u16 high, low;
        high = stats.mMaxHp >> 16;
        low  = stats.mMaxHp;
        WriteWord(3, high);
        WriteWord(4, low);
        high = stats.mMaxSp >> 16;
        low  = stats.mMaxSp;
        WriteWord(5, high);
        WriteWord(6, low);
        high = stats.mBaseExp >> 16;
        low  = stats.mBaseExp;
        WriteWord(7, high);
        WriteWord(8, low);
        high = stats.mJobExp >> 16;
        low  = stats.mJobExp;
        WriteWord(9, high);
        WriteWord(10, low);
        WriteWord(11, stats.mStatusPoints);
        WriteWord(12, stats.mSkillPoints);
        WriteWord(13, stats.mStr);
        WriteWord(14, stats.mInt);
        WriteWord(15, stats.mVit);
        WriteWord(16, stats.mAgi);
        WriteWord(17, stats.mDex);
        WriteWord(18, stats.mLuk);
        WriteWord(19, ready);
        CommitPacket(20);
        result = true;
    }
    return result;
}

bool Network::ReadStats(u32 offset, UnitStats *stats) {
    u16 *data   = mData;
    bool result = false;
    MI_CpuFill8(stats, 0, sizeof(*stats));
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_STATS) {
        stats->mUnk_00    = 0;
        stats->mBaseLevel = (data + offset)[1];
        stats->mJobLevel  = (data + offset)[2];
        u16 high          = (data + offset)[3];
        u16 low           = (data + offset)[4];
        stats->mMaxHp = stats->mHp = low | (high << 16);
        stats->mMaxSp = stats->mSp = ((data + offset)[5] << 16) | (data + offset)[6];
        stats->mBaseExp            = ((data + offset)[7] << 16) | (data + offset)[8];
        stats->mJobExp             = ((data + offset)[9] << 16) | (data + offset)[10];
        stats->mStatusPoints       = (data + offset)[11];
        stats->mSkillPoints        = (data + offset)[12];
        stats->mStr                = (data + offset)[13];
        stats->mInt                = (data + offset)[14];
        stats->mVit                = (data + offset)[15];
        stats->mAgi                = (data + offset)[16];
        stats->mDex                = (data + offset)[17];
        stats->mLuk                = (data + offset)[18];
        result                     = true;
    }
    return result;
}

u16 Network::ReadStatsReady(u32 offset) {
    return ReadWord(offset, PACKET_STATS, 19);
}

bool Network::SendAbilities(u16 sender, const s32 *ids, const u8 *levels, u16 count, u16 ready) {
    bool result = false;
    if (WasSent() == 1) {
        return false;
    }
    if (GetFreeWords() >= 11) {
        WriteWord(0, MakeHeader(sender, PACKET_ABILITIES));
        if (count > 8) {
            count = 8;
        }
        WriteWord(1, count);
        for (u32 i = 0; i < count; i++) {
            u16 pair = levels[i];
            pair |= (u16) ids[i] << 8;
            WriteWord(2 + i, pair);
        }
        WriteWord(10, ready);
        CommitPacket(11);
        result = true;
    }
    return result;
}

u16 Network::GetAbilityCount(u32 offset) {
    return ReadWord(offset, PACKET_ABILITIES, 1);
}

bool Network::ReadAbility(u32 offset, u16 index, s32 *id, u8 *level) {
    u16 *data   = mData;
    bool result = false;
    if (id) {
        *id = 0;
    }
    if (level) {
        *level = 0;
    }
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_ABILITIES && index < 8) {
        u16 entry = data[offset + 2 + index];
        if (id) {
            *id = entry >> 8;
        }
        if (level) {
            *level = entry;
        }
        result = true;
    }
    return result;
}

u16 Network::ReadAbilitiesReady(u32 offset) {
    return ReadWord(offset, PACKET_ABILITIES, 10);
}

bool Network::SendEquipmentFirstHalf(u16 sender, const Equipment *items, u16 ready) {
    bool result = false;
    if (WasSent() == 1) {
        return false;
    }
    if (GetFreeWords() >= 30) {
        WriteWord(0, MakeHeader(sender, PACKET_EQUIPMENT_FIRST_HALF));
        for (u32 i = 0; i < 4; i++) {
            u32 base = i * 7;
            WriteWord(base + 1, items[i].mType);
            WriteWord(base + 2, items[i].mId);
            WriteWord(base + 3, items[i].mRefine);
            WriteWord(base + 4, items[i].mCards[0]);
            WriteWord(base + 5, items[i].mCards[1]);
            WriteWord(base + 6, items[i].mCards[2]);
            WriteWord(base + 7, items[i].mCards[3]);
        }
        WriteWord(29, ready);
        CommitPacket(30);
        result = true;
    }
    return result;
}

Equipment Network::ReadEquipmentFirstHalf(u32 offset, s32 index) {
    Equipment result;
    u16 *data = mData;
    MI_CpuFill8(&result, 0, sizeof(result));
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_EQUIPMENT_FIRST_HALF && index >= 0 && index <= 3) {
        offset += index * 7;
        result.mType     = (data + offset)[1];
        result.mId       = (data + offset)[2];
        result.mRefine   = (data + offset)[3];
        result.mCards[0] = (data + offset)[4];
        result.mCards[1] = (data + offset)[5];
        result.mCards[2] = (data + offset)[6];
        result.mCards[3] = (data + offset)[7];
    }
    return result;
}

u16 Network::ReadEquipmentFirstHalfReady(u32 offset) {
    return ReadWord(offset, PACKET_EQUIPMENT_FIRST_HALF, 29);
}

bool Network::SendEquipmentSecondHalf(u16 sender, const Equipment *items, u16 ready) {
    bool result = false;
    if (WasSent() == 1) {
        return false;
    }
    if (GetFreeWords() >= 30) {
        WriteWord(0, MakeHeader(sender, PACKET_EQUIPMENT_SECOND_HALF));
        for (u32 i = 0; i < 4; i++) {
            u32 base = i * 7;
            WriteWord(base + 1, items[i].mType);
            WriteWord(base + 2, items[i].mId);
            WriteWord(base + 3, items[i].mRefine);
            WriteWord(base + 4, items[i].mCards[0]);
            WriteWord(base + 5, items[i].mCards[1]);
            WriteWord(base + 6, items[i].mCards[2]);
            WriteWord(base + 7, items[i].mCards[3]);
        }
        WriteWord(29, ready);
        CommitPacket(30);
        result = true;
    }
    return result;
}

Equipment Network::ReadEquipmentSecondHalf(u32 offset, s32 index) {
    Equipment result;
    u16 *data = mData;
    MI_CpuFill8(&result, 0, sizeof(result));
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_EQUIPMENT_SECOND_HALF && index >= 4 && index <= 7) {
        offset += (index - 4) * 7;
        result.mType     = (data + offset)[1];
        result.mId       = (data + offset)[2];
        result.mRefine   = (data + offset)[3];
        result.mCards[0] = (data + offset)[4];
        result.mCards[1] = (data + offset)[5];
        result.mCards[2] = (data + offset)[6];
        result.mCards[3] = (data + offset)[7];
    }
    return result;
}

u16 Network::ReadEquipmentSecondHalfReady(u32 offset) {
    return ReadWord(offset, PACKET_EQUIPMENT_SECOND_HALF, 29);
}

bool Network::SendDungeonLayout(u16 sender, s8 floor, s8 type, s8 number, s8 gimmick, s8 start, s8 goal, const s8 *areas,
                                const u8 *routes, const u32 *gimmickData, u16 ready) {
    bool result = false;
    if (WasSent() == 1) {
        return false;
    }
    if (GetFreeWords() >= 23) {
        WriteWord(0, MakeHeader(sender, PACKET_DUNGEON_LAYOUT));
        u16 pair = floor;
        pair |= (u16) (type & 0xFF) << 8;
        WriteWord(1, pair);
        pair = number;
        pair |= (u16) (gimmick & 0xFF) << 8;
        WriteWord(2, pair);
        pair = start;
        pair |= (u16) (goal & 0xFF) << 8;
        WriteWord(3, pair);
        pair = areas[0];
        pair |= (u16) (areas[1] & 0xFF) << 8;
        WriteWord(4, pair);
        pair = areas[2];
        pair |= (u16) (areas[3] & 0xFF) << 8;
        WriteWord(5, pair);
        pair = areas[4];
        pair |= (u16) (areas[5] & 0xFF) << 8;
        WriteWord(6, pair);
        pair = areas[6];
        pair |= (u16) (areas[7] & 0xFF) << 8;
        WriteWord(7, pair);
        WriteWord(8, areas[8]);
        pair = routes[0];
        pair |= (u16) (routes[1] & 0xFF) << 8;
        WriteWord(9, pair);
        pair = routes[2];
        pair |= (u16) (routes[3] & 0xFF) << 8;
        WriteWord(10, pair);
        pair = routes[4];
        pair |= (u16) (routes[5] & 0xFF) << 8;
        WriteWord(11, pair);
        pair = routes[6];
        pair |= (u16) (routes[7] & 0xFF) << 8;
        WriteWord(12, pair);
        WriteWord(13, routes[8]);
        for (u32 i = 0; i < 4; i++) {
            u32 base = 14 + i * 2;
            pair     = gimmickData[i] >> 16;
            WriteWord(base, pair);
            pair = gimmickData[i];
            WriteWord(base + 1, pair);
        }
        WriteWord(22, ready);
        CommitPacket(23);
        result = true;
    }
    return result;
}

bool Network::ReadDungeonLayout(u32 offset, s8 *floor, s8 *type, s8 *number, s8 *gimmick, s8 *start, s8 *goal) {
    u16 *data  = mData;
    s32 result = false;
    if (floor) {
        *floor = 0;
    }
    if (type) {
        *type = 0;
    }
    if (number) {
        *number = 0;
    }
    if (gimmick) {
        *gimmick = 0;
    }
    if (start) {
        *start = 0;
    }
    if (goal) {
        *goal = 0;
    }
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_DUNGEON_LAYOUT) {
        u16 pair;
        pair = (data + offset)[1];
        if (floor) {
            *floor = pair;
        }
        if (type) {
            *type = pair >> 8;
        }
        pair = (data + offset)[2];
        if (number) {
            *number = pair;
        }
        if (gimmick) {
            *gimmick = pair >> 8;
        }
        pair = (data + offset)[3];
        if (start) {
            *start = pair;
        }
        if (goal) {
            *goal = pair >> 8;
        }
        result = true;
    }
    return result;
}

// The indexed readers below also require a packet of the expected type.
s8 Network::ReadDungeonArea(u32 offset, u32 index) {
    s8 result;
    u16 *data = mData;

    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_DUNGEON_LAYOUT) {
        u16 pair = data[offset + 4 + index / 2];
        if ((index & 1) == 0) {
            result = (s8) pair;
        } else {
            result = (s8) (pair >> 8);
        }
    }
    return result;
}

u8 Network::ReadDungeonRoutes(u32 offset, u32 index) {
    s8 result;
    u16 *data = mData;

    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_DUNGEON_LAYOUT) {
        u16 pair = data[offset + 9 + index / 2];
        if ((index & 1) == 0) {
            result = (s8) pair;
        } else {
            result = (s8) (pair >> 8);
        }
    }
    return result;
}

u32 Network::ReadDungeonGimmickData(u32 offset, u32 index) {
    u32 result;
    u16 *data = mData;

    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_DUNGEON_LAYOUT) {
        offset += 14 + index * 2;
        result = ((data + offset)[0] << 16) | (data + offset)[1];
    }
    return result;
}

u16 Network::ReadDungeonLayoutReady(u32 offset) {
    return ReadWord(offset, PACKET_DUNGEON_LAYOUT, 22);
}

bool Network::SendFirstEnemyBlock(u16 sender, const s16 *enemies, u16 ready) {
    bool result = false;
    if (WasSent() == 1) {
        return false;
    }
    if (GetFreeWords() >= 27) {
        WriteWord(0, MakeHeader(sender, PACKET_FIRST_ENEMY_BLOCK));
        for (u32 row = 0; row < 5; row++) {
            for (u32 col = 0; col < 5; col++) {
                u32 index = col + row * 5;
                WriteWord(index + 1, enemies[index]);
            }
        }
        WriteWord(26, ready);
        CommitPacket(27);
        result = true;
    }
    return result;
}

s16 Network::ReadFirstEnemyBlock(u32 offset, u32 row, u32 column) {
    s16 result;
    u16 *data = mData;

    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_FIRST_ENEMY_BLOCK) {
        result = (s16) data[offset + (column + (1 + row * 5))];
    }
    return result;
}

u16 Network::ReadFirstEnemyBlockReady(u32 offset) {
    return ReadWord(offset, PACKET_FIRST_ENEMY_BLOCK, 26);
}

bool Network::SendSecondEnemyBlock(u16 sender, const s16 *enemies, u16 ready) {
    bool result = false;
    if (WasSent() == 1) {
        return false;
    }
    if (GetFreeWords() >= 22) {
        WriteWord(0, MakeHeader(sender, PACKET_SECOND_ENEMY_BLOCK));
        for (u32 row = 0; row < 4; row++) {
            for (u32 col = 0; col < 5; col++) {
                u32 index = col + row * 5;
                WriteWord(index + 1, enemies[index]);
            }
        }
        WriteWord(21, ready);
        CommitPacket(22);
        result = true;
    }
    return result;
}

s16 Network::ReadSecondEnemyBlock(u32 offset, u32 row, u32 column) {
    s16 result;
    u16 *data = mData;

    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_SECOND_ENEMY_BLOCK) {
        result = (s16) data[offset + (column + (1 + row * 5))];
    }
    return result;
}

u16 Network::ReadSecondEnemyBlockReady(u32 offset) {
    return ReadWord(offset, PACKET_SECOND_ENEMY_BLOCK, 21);
}
