#include "Graphics/cVecFx32.hpp"
#include "Network/Network.hpp"

#pragma thumb on

bool Network::SendHpSp(u16 sender, s8 dungeonNo, u16 slot, u32 hp, u32 sp) {
    bool result = false;
    if (GetFreeWords() >= 7) {
        WriteWord(0, MakeHeader(sender, PACKET_HP_SP));
        WriteWord(1, dungeonNo);
        WriteWord(2, slot);
        WriteBytes(3, &hp, sizeof(hp));
        WriteBytes(5, &sp, sizeof(sp));
        CommitPacket(7);
        result = true;
    }
    return result;
}

bool Network::ReadHpSp(u32 offset, s8 *dungeonNo, u16 *slot, u32 *hp, u32 *sp) {
    u16 *data   = mData;
    bool result = false;
    if (dungeonNo) {
        *dungeonNo = 0;
    }
    if (slot) {
        *slot = 0;
    }
    if (hp) {
        *hp = 0;
    }
    if (sp) {
        *sp = 0;
    }
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_HP_SP) {
        if (dungeonNo) {
            *dungeonNo = (data + offset)[1];
        }
        if (slot) {
            *slot = (data + offset)[2];
        }
        if (hp) {
            MI_CpuCopy8(&data[offset + 3], hp, sizeof(*hp));
        }
        if (sp) {
            MI_CpuCopy8(&data[offset + 5], sp, sizeof(*sp));
        }
        result = true;
    }
    return result;
}

bool Network::SendPosition(u16 sender, s8 dungeonNo, u16 slot, cVecFx32 position) {
    bool result = false;
    if (GetFreeWords() >= 11) {
        WriteWord(0, MakeHeader(sender, PACKET_POSITION));
        WriteWord(1, dungeonNo);
        WriteWord(2, slot);
        WriteBytes(3, &position, sizeof(position));
        CommitPacket(11);
        result = true;
    }
    return result;
}

bool Network::ReadPosition(u32 offset, s8 *dungeonNo, u16 *slot, cVecFx32 *position) {
    u16 *data   = mData;
    bool result = false;
    if (dungeonNo) {
        *dungeonNo = 0;
    }
    if (slot) {
        *slot = 0;
    }
    if (position) {
        position->Set(0, 0, 0);
    }
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_POSITION) {
        if (dungeonNo) {
            *dungeonNo = (data + offset)[1];
        }
        if (slot) {
            *slot = (data + offset)[2];
        }
        if (position) {
            MI_CpuCopy8(&data[offset + 3], position, sizeof(*position));
        }
        result = true;
    }
    return result;
}

bool Network::SendGimmickFlags(u16 sender, s8 dungeonNo, u16 flags) {
    bool result = false;
    if (GetFreeWords() >= 3) {
        WriteWord(0, MakeHeader(sender, PACKET_GIMMICK_FLAGS));
        WriteWord(1, dungeonNo);
        WriteWord(2, flags);
        CommitPacket(3);
        result = true;
    }
    return result;
}

bool Network::ReadGimmickFlags(u32 offset, s8 *dungeonNo, u16 *flags) {
    u16 *data   = mData;
    bool result = false;
    if (dungeonNo) {
        *dungeonNo = 0;
    }
    if (flags) {
        *flags = 0;
    }
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_GIMMICK_FLAGS) {
        if (dungeonNo) {
            *dungeonNo = (data + offset)[1];
        }
        if (flags) {
            *flags = (data + offset)[2];
        }
        result = true;
    }
    return result;
}

bool Network::SendGimmickData(u16 sender, s8 dungeonNo, u16 index, u32 value) {
    bool result = false;
    if (GetFreeWords() >= 5) {
        WriteWord(0, MakeHeader(sender, PACKET_GIMMICK_DATA));
        WriteWord(1, dungeonNo);
        WriteWord(2, index);
        WriteBytes(3, &value, sizeof(value));
        CommitPacket(5);
        result = true;
    }
    return result;
}

bool Network::ReadGimmickData(u32 offset, s8 *dungeonNo, u16 *index, u32 *value) {
    u16 *data   = mData;
    bool result = false;
    if (dungeonNo) {
        *dungeonNo = 0;
    }
    if (index) {
        *index = 0;
    }
    if (value) {
        *value = 0;
    }
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_GIMMICK_DATA) {
        if (dungeonNo) {
            *dungeonNo = (data + offset)[1];
        }
        if (index) {
            *index = (data + offset)[2];
        }
        if (value) {
            MI_CpuCopy8(&data[offset + 3], value, sizeof(*value));
        }
        result = true;
    }
    return result;
}

bool Network::SendLastMapChange(u16 sender, s8 dungeonNo, u16 mapCount, s8 number, s8 position) {
    bool result = false;
    if (GetFreeWords() >= 4) {
        WriteWord(0, MakeHeader(sender, PACKET_LAST_MAP_CHANGE));
        WriteWord(1, dungeonNo);
        WriteWord(2, mapCount);
        u16 packed = position;
        packed |= number << 8;
        WriteWord(3, packed);
        CommitPacket(4);
        result = true;
    }
    return result;
}

bool Network::ReadLastMapChange(u32 offset, s8 *dungeonNo, u16 *mapCount, s8 *number, s8 *position) {
    u16 *data   = mData;
    bool result = false;
    if (dungeonNo) {
        *dungeonNo = 0;
    }
    if (mapCount) {
        *mapCount = 0;
    }
    if (number) {
        *number = 0;
    }
    if (position) {
        *position = 0;
    }
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_LAST_MAP_CHANGE) {
        if (dungeonNo) {
            *dungeonNo = (data + offset)[1];
        }
        if (mapCount) {
            *mapCount = (data + offset)[2];
        }
        if (number) {
            *number = (data + offset)[3] >> 8;
        }
        if (position) {
            *position = (data + offset)[3];
        }
        result = true;
    }
    return result;
}

bool Network::SendMessageCounters(u16 sender, const u16 *counters) {
    bool result = false;
    if (GetFreeWords() >= 4 && counters) {
        WriteWord(0, MakeHeader(sender, PACKET_MESSAGE_COUNTERS));
        WriteWord(1, counters[0]);
        WriteWord(2, counters[1]);
        WriteWord(3, counters[2]);
        CommitPacket(4);
        result = true;
    }
    return result;
}

u16 Network::ReadMessageCounter(u32 offset, u16 index) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_MESSAGE_COUNTERS && index < 3) {
        result = data[offset + 1 + index];
    }
    return result;
}

bool Network::SendIdle(u16 sender, fx32 duration) {
    bool result = false;
    if (GetFreeWords() >= 2) {
        WriteWord(0, MakeHeader(sender, PACKET_IDLE));
        WriteWord(1, duration >> FX32_SHIFT);
        CommitPacket(2);
        result = true;
    }
    return result;
}

fx32 Network::ReadIdleDuration(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_IDLE) {
        result = (data + offset)[1];
    }
    return FX32_CONST(result);
}

bool Network::SendMove(u16 sender, cVecFx32 pos) {
    bool result = false;
    if (GetFreeWords() >= 7) {
        WriteWord(0, MakeHeader(sender, PACKET_MOVE));
        u16 high, low;
        high = pos.x >> 16;
        low  = pos.x;
        WriteWord(1, high);
        WriteWord(2, low);
        high = pos.y >> 16;
        low  = pos.y;
        WriteWord(3, high);
        WriteWord(4, low);
        high = pos.z >> 16;
        low  = pos.z;
        WriteWord(5, high);
        WriteWord(6, low);
        CommitPacket(7);
        result = true;
    }
    return result;
}

cVecFx32 Network::ReadMove(u32 offset) {
    u16 *data = mData;
    cVecFx32 result(0, 0, 0);
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_MOVE) {
        u16 high, low;
        high     = (data + offset)[1];
        low      = (data + offset)[2];
        result.x = (high << 16) | low;
        high     = (data + offset)[3];
        low      = (data + offset)[4];
        result.y = (high << 16) | low;
        high     = (data + offset)[5];
        low      = (data + offset)[6];
        result.z = (high << 16) | low;
    }
    return result;
}

bool Network::SendWalk(u16 sender, u16 angle, fx32 duration) {
    bool result = false;
    if (GetFreeWords() >= 3) {
        WriteWord(0, MakeHeader(sender, PACKET_WALK));
        WriteWord(1, angle);
        WriteWord(2, duration >> FX32_SHIFT);
        CommitPacket(3);
        result = true;
    }
    return result;
}

u16 Network::ReadWalkAngle(u32 offset) {
    return ReadWord(offset, PACKET_WALK, 1);
}

fx32 Network::ReadWalkDuration(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_WALK) {
        result = (data + offset)[2];
    }
    return FX32_CONST(result);
}

bool Network::SendMapChange(u16 sender, u16 floor, u16 number, u16 position) {
    bool result = false;
    if (GetFreeWords() >= 4) {
        WriteWord(0, MakeHeader(sender, PACKET_MAP_CHANGE));
        WriteWord(1, floor);
        WriteWord(2, number);
        WriteWord(3, position);
        CommitPacket(4);
        result = true;
    }
    return result;
}

u16 Network::ReadMapChangeFloor(u32 offset) {
    return ReadWord(offset, PACKET_MAP_CHANGE, 1);
}

u16 Network::ReadMapChangeNumber(u32 offset) {
    return ReadWord(offset, PACKET_MAP_CHANGE, 2);
}

u16 Network::ReadMapChangePosition(u32 offset) {
    return ReadWord(offset, PACKET_MAP_CHANGE, 3);
}

bool Network::SendDungeonRequest(u16 sender) {
    bool result = false;
    if (GetFreeWords() >= 1) {
        WriteWord(0, MakeHeader(sender, PACKET_DUNGEON_REQUEST));
        CommitPacket(1);
        result = true;
    }
    return result;
}

bool Network::SendInteract(u16 sender, u16 target) {
    bool result = false;
    if (GetFreeWords() >= 2) {
        WriteWord(0, MakeHeader(sender, PACKET_INTERACT));
        WriteWord(1, target);
        CommitPacket(2);
        result = true;
    }
    return result;
}

u16 Network::ReadInteractTarget(u32 offset) {
    return ReadWord(offset, PACKET_INTERACT, 1);
}

bool Network::SendAttack(u16 sender, u16 target) {
    bool result = false;
    if (GetFreeWords() >= 2) {
        WriteWord(0, MakeHeader(sender, PACKET_ATTACK));
        WriteWord(1, target);
        CommitPacket(2);
        result = true;
    }
    return result;
}

u16 Network::ReadAttackTarget(u32 offset) {
    return ReadWord(offset, PACKET_ATTACK, 1);
}

bool Network::SendEvent(u8 sequence, u16 source, u16 target, s32 type, s32 flags, s16 amount, u16 direction, u16 distance,
                        s16 condition, s16 duration, s16 hp, s16 sp) {
    bool result = false;
    if (GetFreeWords() >= 12) {
        WriteWord(0, MakeHeader(source, PACKET_EVENT));
        WriteWord(1, sequence);
        WriteWord(2, target);
        WriteWord(3, type);
        WriteWord(4, flags);
        WriteWord(5, amount);
        WriteWord(6, direction);
        WriteWord(7, distance);
        WriteWord(8, condition);
        WriteWord(9, duration);
        WriteWord(10, hp);
        WriteWord(11, sp);
        CommitPacket(12);
        result = true;
    }
    return result;
}

u8 Network::ReadEventSequence(u32 offset) {
    u16 *data = mData;
    u8 result = 0xff;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_EVENT) {
        result = (data + offset)[1];
    }
    return result;
}

u16 Network::ReadEventTarget(u32 offset) {
    return ReadWord(offset, PACKET_EVENT, 2);
}

u16 Network::ReadEventType(u32 offset) {
    u16 *data  = mData;
    u16 result = 9;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_EVENT) {
        result = (data + offset)[3];
    }
    return result;
}

u16 Network::ReadEventFlags(u32 offset) {
    return ReadWord(offset, PACKET_EVENT, 4);
}

s16 Network::ReadEventAmount(u32 offset) {
    u16 *data  = mData;
    s16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_EVENT) {
        result = (data + offset)[5];
    }
    return result;
}

u16 Network::ReadEventDirection(u32 offset) {
    return ReadWord(offset, PACKET_EVENT, 6);
}

u16 Network::ReadEventDistance(u32 offset) {
    return ReadWord(offset, PACKET_EVENT, 7);
}

s16 Network::ReadEventCondition(u32 offset) {
    u16 *data  = mData;
    s16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_EVENT) {
        result = (data + offset)[8];
    }
    return result;
}

s16 Network::ReadEventDuration(u32 offset) {
    u16 *data  = mData;
    s16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_EVENT) {
        result = (data + offset)[9];
    }
    return result;
}

s16 Network::ReadEventHp(u32 offset) {
    u16 *data  = mData;
    s16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_EVENT) {
        result = (data + offset)[10];
    }
    return result;
}

s16 Network::ReadEventSp(u32 offset) {
    u16 *data  = mData;
    s16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_EVENT) {
        result = (data + offset)[11];
    }
    return result;
}

bool Network::SendRegen(u16 sender, u32 hp, u32 sp) {
    bool result = false;
    if (GetFreeWords() >= 5) {
        WriteWord(0, MakeHeader(sender, PACKET_REGEN));
        WriteBytes(1, &hp, sizeof(hp));
        WriteBytes(3, &sp, sizeof(sp));
        CommitPacket(5);
        result = true;
    }
    return result;
}

u32 Network::ReadRegenHp(u32 offset) {
    u16 *data  = mData;
    u32 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_REGEN) {
        MI_CpuCopy8(&data[offset + 1], &result, sizeof(result));
    }
    return result;
}

u32 Network::ReadRegenSp(u32 offset) {
    u16 *data  = mData;
    u32 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_REGEN) {
        MI_CpuCopy8(&data[offset + 3], &result, sizeof(result));
    }
    return result;
}

bool Network::SendSpawn(u16 sender, u16 position, u16 enemy) {
    bool result = false;
    if (GetFreeWords() >= 3) {
        WriteWord(0, MakeHeader(sender, PACKET_SPAWN));
        WriteWord(1, position);
        WriteWord(2, enemy);
        CommitPacket(3);
        result = true;
    }
    return result;
}

u16 Network::ReadSpawnPosition(u32 offset) {
    u16 *data  = mData;
    u16 result = 0xffff;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_SPAWN) {
        result = (data + offset)[1];
    }
    return result;
}

u16 Network::ReadSpawnEnemy(u32 offset) {
    u16 *data  = mData;
    u16 result = 0xffff;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_SPAWN) {
        result = (data + offset)[2];
    }
    return result;
}

bool Network::SendSummon(u16 sender, u16 position, u16 enemy) {
    bool result = false;
    if (GetFreeWords() >= 3) {
        WriteWord(0, MakeHeader(sender, PACKET_SUMMON));
        WriteWord(1, position);
        WriteWord(2, enemy);
        CommitPacket(3);
        result = true;
    }
    return result;
}

u16 Network::ReadSummonPosition(u32 offset) {
    u16 *data  = mData;
    u16 result = 0xffff;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_SUMMON) {
        result = (data + offset)[1];
    }
    return result;
}

u16 Network::ReadSummonEnemy(u32 offset) {
    u16 *data  = mData;
    u16 result = 0xffff;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_SUMMON) {
        result = (data + offset)[2];
    }
    return result;
}

bool Network::SendCommand(u16 sender, u16 type, u16 target, u16 skill, u16 level, fx32 duration) {
    bool result = false;
    if (GetFreeWords() >= 6) {
        WriteWord(0, MakeHeader(sender, PACKET_COMMAND));
        WriteWord(1, type);
        WriteWord(2, target);
        WriteWord(3, skill);
        WriteWord(4, level);
        WriteWord(5, duration >> FX32_SHIFT);
        CommitPacket(6);
        result = true;
    }
    return result;
}

u16 Network::ReadCommandType(u32 offset) {
    return ReadWord(offset, PACKET_COMMAND, 1);
}

u16 Network::ReadCommandTarget(u32 offset) {
    return ReadWord(offset, PACKET_COMMAND, 2);
}

u16 Network::ReadCommandSkill(u32 offset) {
    return ReadWord(offset, PACKET_COMMAND, 3);
}

u16 Network::ReadCommandLevel(u32 offset) {
    return ReadWord(offset, PACKET_COMMAND, 4);
}

fx32 Network::ReadCommandDuration(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_COMMAND) {
        result = (data + offset)[5];
    }
    return FX32_CONST(result);
}

bool Network::SendTargetSkill(u16 sequence, u16 sender, bool flag, u16 skill, u16 level, u16 tier, u16 target, u16 charge) {
    bool result = false;
    if (GetFreeWords() >= 8) {
        WriteWord(0, MakeHeader(sender, PACKET_TARGET_SKILL));
        WriteWord(1, sequence);
        WriteWord(2, flag);
        WriteWord(3, skill);
        WriteWord(4, level);
        WriteWord(5, tier);
        WriteWord(6, target);
        WriteWord(7, charge);
        CommitPacket(8);
        result = true;
    }
    return result;
}

bool Network::SendPositionSkill(u16 sequence, u16 sender, bool flag, u16 skill, u16 level, u16 tier, cVecFx32 pos,
                                u16 charge) {
    bool result = false;
    if (GetFreeWords() >= 13) {
        WriteWord(0, MakeHeader(sender, PACKET_POSITION_SKILL));
        WriteWord(1, sequence);
        WriteWord(2, flag);
        WriteWord(3, skill);
        WriteWord(4, level);
        WriteWord(5, tier);
        u16 high, low;
        high = pos.x >> 16;
        low  = pos.x;
        WriteWord(6, high);
        WriteWord(7, low);
        high = pos.y >> 16;
        low  = pos.y;
        WriteWord(8, high);
        WriteWord(9, low);
        high = pos.z >> 16;
        low  = pos.z;
        WriteWord(10, high);
        WriteWord(11, low);
        WriteWord(12, charge);
        CommitPacket(13);
        result = true;
    }
    return result;
}

bool Network::SendLineSkill(u16 sequence, u16 sender, bool flag, u16 skill, u16 level, u16 tier, cVecFx32 first,
                            cVecFx32 second, cVecFx32 third) {
    bool result = false;
    if (GetFreeWords() >= 24) {
        WriteWord(0, MakeHeader(sender, PACKET_LINE_SKILL));
        WriteWord(1, sequence);
        WriteWord(2, flag);
        WriteWord(3, skill);
        WriteWord(4, level);
        WriteWord(5, tier);
        u16 high, low;
        high = first.x >> 16;
        low  = first.x;
        WriteWord(6, high);
        WriteWord(7, low);
        high = first.y >> 16;
        low  = first.y;
        WriteWord(8, high);
        WriteWord(9, low);
        high = first.z >> 16;
        low  = first.z;
        WriteWord(10, high);
        WriteWord(11, low);
        high = second.x >> 16;
        low  = second.x;
        WriteWord(12, high);
        WriteWord(13, low);
        high = second.y >> 16;
        low  = second.y;
        WriteWord(14, high);
        WriteWord(15, low);
        high = second.z >> 16;
        low  = second.z;
        WriteWord(16, high);
        WriteWord(17, low);
        high = third.x >> 16;
        low  = third.x;
        WriteWord(18, high);
        WriteWord(19, low);
        high = third.y >> 16;
        low  = third.y;
        WriteWord(20, high);
        WriteWord(21, low);
        high = third.z >> 16;
        low  = third.z;
        WriteWord(22, high);
        WriteWord(23, low);
        CommitPacket(24);
        result = true;
    }
    return result;
}

bool Network::SendPointsSkill(u16 sequence, u16 sender, bool flag, u16 skill, u16 level, u16 tier, u16 count,
                              const cVecFx32 *positions) {
    bool result = false;
    if (count > 8) {
        count = 8;
    }
    u32 words = 7 + 6 * count;
    if (words <= GetFreeWords()) {
        WriteWord(0, MakeHeader(sender, PACKET_POINTS_SKILL));
        WriteWord(1, sequence);
        WriteWord(2, flag);
        WriteWord(3, skill);
        WriteWord(4, level);
        WriteWord(5, tier);
        WriteWord(6, count);
        u32 start = 0;
        for (u32 i = 0; i < count; start += 6, ++i) {
            u16 high, low;
            high = positions[i].x >> 16;
            low  = positions[i].x;
            WriteWord(start + 7, high);
            WriteWord(start + 8, low);
            high = positions[i].y >> 16;
            low  = positions[i].y;
            WriteWord(start + 9, high);
            WriteWord(start + 10, low);
            high = positions[i].z >> 16;
            low  = positions[i].z;
            WriteWord(start + 11, high);
            WriteWord(start + 12, low);
        }
        CommitPacket(words);
        result = true;
    }
    return result;
}

bool Network::SendCircleSkill(u16 sequence, u16 sender, bool flag, u16 skill, u16 level, u16 tier, cVecFx32 center,
                              fx32 radius) {
    bool result = false;
    if (GetFreeWords() >= 13) {
        WriteWord(0, MakeHeader(sender, PACKET_CIRCLE_SKILL));
        WriteWord(1, sequence);
        WriteWord(2, flag);
        WriteWord(3, skill);
        WriteWord(4, level);
        WriteWord(5, tier);
        u16 high, low;
        high = center.x >> 16;
        low  = center.x;
        WriteWord(6, high);
        WriteWord(7, low);
        high = center.y >> 16;
        low  = center.y;
        WriteWord(8, high);
        WriteWord(9, low);
        high = center.z >> 16;
        low  = center.z;
        WriteWord(10, high);
        WriteWord(11, low);
        WriteWord(12, radius >> FX32_SHIFT);
        CommitPacket(13);
        result = true;
    }
    return result;
}

u16 Network::ReadSkillSequence(u32 offset) {
    u16 *data  = mData;
    u16 result = 0xffff;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    u32 type = GetPacketType(data[offset]);
    if (type == PACKET_TARGET_SKILL) {
        result = (data + offset)[1];
    } else if (type == PACKET_TARGET_SKILL_NO_CHARGE) {
        result = (data + offset)[1];
    } else if (type == PACKET_POSITION_SKILL) {
        result = (data + offset)[1];
    } else if (type == PACKET_POSITION_SKILL_NO_CHARGE) {
        result = (data + offset)[1];
    } else if (type == PACKET_LINE_SKILL) {
        result = (data + offset)[1];
    } else if (type == PACKET_POINTS_SKILL) {
        result = (data + offset)[1];
    } else if (type == PACKET_CIRCLE_SKILL) {
        result = (data + offset)[1];
    }
    return result;
}

bool Network::func_0207e578(u32 offset) {
    u16 *data   = mData;
    bool result = false;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    u32 type = GetPacketType(data[offset]);
    if (type == PACKET_TARGET_SKILL) {
        result = (data + offset)[2] != 0;
    } else if (type == PACKET_TARGET_SKILL_NO_CHARGE) {
        result = (data + offset)[2] != 0;
    } else if (type == PACKET_POSITION_SKILL) {
        result = (data + offset)[2] != 0;
    } else if (type == PACKET_POSITION_SKILL_NO_CHARGE) {
        result = (data + offset)[2] != 0;
    } else if (type == PACKET_LINE_SKILL) {
        result = (data + offset)[2] != 0;
    } else if (type == PACKET_POINTS_SKILL) {
        result = (data + offset)[2] != 0;
    } else if (type == PACKET_CIRCLE_SKILL) {
        result = (data + offset)[2] != 0;
    }
    return result;
}

u16 Network::ReadSkillId(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    u32 type = GetPacketType(data[offset]);
    switch (type) {
        case PACKET_TARGET_SKILL:
            result = (data + offset)[3];
            break;
        case PACKET_TARGET_SKILL_NO_CHARGE:
            result = (data + offset)[3];
            break;
        case PACKET_POSITION_SKILL:
            result = (data + offset)[3];
            break;
        case PACKET_POSITION_SKILL_NO_CHARGE:
            result = (data + offset)[3];
            break;
        case PACKET_LINE_SKILL:
            result = (data + offset)[3];
            break;
        case PACKET_POINTS_SKILL:
            result = (data + offset)[3];
            break;
        case PACKET_CIRCLE_SKILL:
            result = (data + offset)[3];
            break;
    }
    return result;
}

u16 Network::ReadSkillLevel(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    u32 type = GetPacketType(data[offset]);
    switch (type) {
        case PACKET_TARGET_SKILL:
            result = (data + offset)[4];
            break;
        case PACKET_TARGET_SKILL_NO_CHARGE:
            result = (data + offset)[4];
            break;
        case PACKET_POSITION_SKILL:
            result = (data + offset)[4];
            break;
        case PACKET_POSITION_SKILL_NO_CHARGE:
            result = (data + offset)[4];
            break;
        case PACKET_LINE_SKILL:
            result = (data + offset)[4];
            break;
        case PACKET_POINTS_SKILL:
            result = (data + offset)[4];
            break;
        case PACKET_CIRCLE_SKILL:
            result = (data + offset)[4];
            break;
    }
    return result;
}

u16 Network::ReadSkillTier(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    u32 type = GetPacketType(data[offset]);
    switch (type) {
        case PACKET_TARGET_SKILL:
            result = (data + offset)[5];
            break;
        case PACKET_TARGET_SKILL_NO_CHARGE:
            result = (data + offset)[5];
            break;
        case PACKET_POSITION_SKILL:
            result = (data + offset)[5];
            break;
        case PACKET_POSITION_SKILL_NO_CHARGE:
            result = (data + offset)[5];
            break;
        case PACKET_LINE_SKILL:
            result = (data + offset)[5];
            break;
        case PACKET_POINTS_SKILL:
            result = (data + offset)[5];
            break;
        case PACKET_CIRCLE_SKILL:
            result = (data + offset)[5];
            break;
    }
    return result;
}

u16 Network::ReadSkillTarget(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    u32 type = GetPacketType(data[offset]);
    if (type == PACKET_TARGET_SKILL) {
        result = (data + offset)[6];
    } else if (type == PACKET_TARGET_SKILL_NO_CHARGE) {
        result = (data + offset)[6];
    }
    return result;
}

cVecFx32 Network::ReadSkillPosition(u32 offset) {
    u16 *data = mData;
    cVecFx32 result(0, 0, 0);
    u16 high, low;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    u32 type = GetPacketType(data[offset]);
    if (type == PACKET_POSITION_SKILL) {
        high     = (data + offset)[6];
        low      = (data + offset)[7];
        result.x = (high << 16) | low;
        high     = (data + offset)[8];
        low      = (data + offset)[9];
        result.y = (high << 16) | low;
        high     = (data + offset)[10];
        low      = (data + offset)[11];
        result.z = (high << 16) | low;
    } else if (type == PACKET_POSITION_SKILL_NO_CHARGE) {
        high     = (data + offset)[6];
        low      = (data + offset)[7];
        result.x = (high << 16) | low;
        high     = (data + offset)[8];
        low      = (data + offset)[9];
        result.y = (high << 16) | low;
        high     = (data + offset)[10];
        low      = (data + offset)[11];
        result.z = (high << 16) | low;
    }
    return result;
}

u16 Network::ReadSkillCharge(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    u32 type = GetPacketType(data[offset]);
    if (type == PACKET_TARGET_SKILL) {
        result = (data + offset)[7];
    } else if (type == PACKET_POSITION_SKILL) {
        result = (data + offset)[12];
    }
    return result;
}

cVecFx32 Network::ReadSkillLinePoint(u32 offset, u16 index) {
    u16 *data = mData;
    cVecFx32 result(0, 0, 0);
    u32 pos = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_LINE_SKILL) {
        switch (index) {
            case 0:
                pos = offset + 6;
                break;
            case 1:
                pos = offset + 12;
                break;
            case 2:
                pos = offset + 18;
                break;
        }
        if (pos) {
            u16 high, low;
            high     = (data + pos)[0];
            low      = (data + pos)[1];
            result.x = (high << 16) | low;
            high     = (data + pos)[2];
            low      = (data + pos)[3];
            result.y = (high << 16) | low;
            high     = (data + pos)[4];
            low      = (data + pos)[5];
            result.z = (high << 16) | low;
        }
    }
    return result;
}

u16 Network::ReadSkillPointCount(u32 offset) {
    return ReadWord(offset, PACKET_POINTS_SKILL, 6);
}

cVecFx32 Network::ReadSkillPoint(u32 offset, u16 index) {
    u16 *data = mData;
    cVecFx32 result(0, 0, 0);
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_POINTS_SKILL) {
        if (index < (data + offset)[6]) {
            u32 pos = offset + 7 + index * 6;
            if (pos) {
                u16 high, low;
                high     = (data + pos)[0];
                low      = (data + pos)[1];
                result.x = (high << 16) | low;
                high     = (data + pos)[2];
                low      = (data + pos)[3];
                result.y = (high << 16) | low;
                high     = (data + pos)[4];
                low      = (data + pos)[5];
                result.z = (high << 16) | low;
            }
        }
    }
    return result;
}

cVecFx32 Network::ReadSkillCenter(u32 offset) {
    u16 *data = mData;
    cVecFx32 result(0, 0, 0);
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_CIRCLE_SKILL) {
        u32 pos = offset + 6;
        u16 high, low;
        high     = (data + pos)[0];
        low      = (data + pos)[1];
        result.x = (high << 16) | low;
        high     = (data + pos)[2];
        low      = (data + pos)[3];
        result.y = (high << 16) | low;
        high     = (data + pos)[4];
        low      = (data + pos)[5];
        result.z = (high << 16) | low;
    }
    return result;
}

fx32 Network::ReadSkillRadius(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_CIRCLE_SKILL) {
        result = (data + offset)[12];
    }
    return FX32_CONST(result);
}

bool Network::SendItemUse(u16 sender, u16 target, u16 item, u16 rate) {
    bool result = false;
    if (GetFreeWords() >= 4) {
        WriteWord(0, MakeHeader(sender, PACKET_ITEM_USE));
        WriteWord(1, target);
        WriteWord(2, item);
        WriteWord(3, rate);
        CommitPacket(4);
        result = true;
    }
    return result;
}

u16 Network::ReadItemUseTarget(u32 offset) {
    return ReadWord(offset, PACKET_ITEM_USE, 1);
}

u16 Network::ReadItemUseItem(u32 offset) {
    return ReadWord(offset, PACKET_ITEM_USE, 2);
}

u16 Network::ReadItemUseRate(u32 offset) {
    return ReadWord(offset, PACKET_ITEM_USE, 3);
}

bool Network::SendMessage(u16 sender, bool immediate, u16 counter, const char *text) {
    bool result = false;
    if (GetFreeWords() >= 39) {
        WriteWord(0, MakeHeader(sender, PACKET_MESSAGE));
        WriteWord(1, immediate);
        WriteWord(2, counter);
        WriteString(3, text, 36);
        CommitPacket(39);
        result = true;
    }
    return result;
}

void Network::ReadMessage(u32 offset, bool *immediate, u16 *counter, char *text) {
    u16 *data = mData;
    if (immediate) {
        *immediate = false;
    }
    if (counter) {
        *counter = 0;
    }
    MI_CpuClear8(text, 36);
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_MESSAGE) {
        if (immediate) {
            *immediate = (data + offset)[1] != 0;
        }
        if (counter) {
            *counter = (data + offset)[2];
        }
        MI_CpuCopy8(&data[offset + 3], text, 36);
    }
}

bool Network::SendGameOverTimeLeft(u16 sender, u16 time) {
    bool result = false;
    if (GetFreeWords() >= 2) {
        WriteWord(0, MakeHeader(sender, PACKET_GAME_OVER_TIME_LEFT));
        WriteWord(1, time);
        CommitPacket(2);
        result = true;
    }
    return result;
}

u16 Network::ReadGameOverTimeLeft(u32 offset) {
    u16 *data  = mData;
    u16 result = 0xffff;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == PACKET_GAME_OVER_TIME_LEFT) {
        result = (data + offset)[1];
    }
    return result;
}

u16 Network::MakeHeader(u16 sender, u16 type) {
    return ((sender & 255) << 8) | (type & 255);
}

u16 Network::GetSender(u16 header) {
    return (header >> 8) & 255;
}

u16 Network::GetPacketType(u16 header) {
    return header & 255;
}
