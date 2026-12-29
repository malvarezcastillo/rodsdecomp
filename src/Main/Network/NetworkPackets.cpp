#include "Character/cCharacterManager.hpp"
#include "Character/cUnit.hpp"
#include "Item/Equipment.hpp"
#include "Network/Network.hpp"

#pragma thumb on

inline u16 Network::ReadWord(u32 offset, u16 packet, u32 field) {
    u16 result = 0;
    u16 *data  = mData;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == packet) {
        result = (data + offset)[field];
    }
    return result;
}

bool Network::func_020a1658(u16 sender, const char *text, u16 a, u16 b) {
    bool result = false;

    if (GetFreeWords() >= 16) {
        WriteWord(0, MakeHeader(sender, 1));
        WriteString(1, text, 27);
        WriteWord(14, a);
        WriteWord(15, b);
        CommitPacket(16);
        result = true;
    }
    return result;
}

bool Network::func_020a16b0(u32 offset, char *text) {
    u16 *data   = mData;
    bool result = false;
    MI_CpuFill8(text, 0, 27);
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 1) {
        MI_CpuCopy8(&data[offset + 1], text, 27);
        result = true;
    }
    return result;
}

u16 Network::func_020a1700(u32 offset) {
    return ReadWord(offset, 1, 15);
}

u16 Network::func_020a1738(u32 offset) {
    return ReadWord(offset, 1, 14);
}

bool Network::func_020a1770(u16 sender, u16 a, u16 b, u16 c) {
    bool result = false;
    if (func_0207cef4() == 1) {
        return false;
    }
    if (GetFreeWords() >= 4) {
        WriteWord(0, MakeHeader(sender, 2));
        WriteWord(1, a);
        WriteWord(2, b);
        WriteWord(3, c);
        CommitPacket(4);
        result = true;
    }
    return result;
}

u16 Network::func_020a17d4(u32 offset) {
    return ReadWord(offset, 2, 2);
}

u16 Network::func_020a180c(u32 offset) {
    return ReadWord(offset, 2, 3);
}

bool Network::func_020a1844(u16 sender, VecFx32 position, u16 arg) {
    bool result = false;
    if (func_0207cef4() == 1) {
        return false;
    }
    if (GetFreeWords() >= 8) {
        WriteWord(0, MakeHeader(sender, 11));
        WriteBytes(1, &position, sizeof(position));
        WriteWord(7, arg);
        CommitPacket(8);
        result = true;
    }
    return result;
}

// The caller must check the packet type before reading the vector.
VecFx32 Network::func_020a18ac(u32 offset) {
    VecFx32 result;
    u16 *data = mData;

    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 11) {
        MI_CpuCopy8(&data[offset + 1], &result, sizeof(result));
    }
    return result;
}

u16 Network::func_020a18fc(u32 offset) {
    return ReadWord(offset, 11, 7);
}

bool Network::func_020a1934(u32 index, u16 id, u16 level) {
    bool result = false;
    if (func_0207cef4() == 1) {
        return false;
    }
    if (GetFreeWords() >= 36) {

        WriteWord(3 + index * 2, id);
        WriteWord(4 + index * 2, level);

        result = true;
    }
    return result;
}

bool Network::func_020a1974(u16 sender, u16 count, u16 arg) {
    bool result = false;
    if (func_0207cef4() == 1) {
        return false;
    }
    if (GetFreeWords() >= 36) {
        WriteWord(0, MakeHeader(sender, 12));
        WriteWord(1, count);
        WriteWord(2, arg);
        CommitPacket(36);
        result = true;
    }
    return result;
}

u16 Network::func_020a19cc(u32 offset) {
    return ReadWord(offset, 12, 1);
}

bool Network::func_020a1a04(u32 offset, u32 index, s32 *id, u8 *level) {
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
    if (GetPacketType(data[offset]) == 12 && index < (data + offset)[1]) {
        if (id) {
            *id = data[offset + 3 + index * 2];
        }
        if (level) {
            *level = data[offset + 4 + index * 2];
        }
        result = true;
    }
    return result;
}

u16 Network::func_020a1a90(u32 offset) {
    return ReadWord(offset, 12, 2);
}

bool Network::func_020a1ac8(u16 sender, u16 a) {
    bool result = false;

    if (GetFreeWords() >= 2) {
        WriteWord(0, MakeHeader(sender, 13));
        WriteWord(1, a);
        CommitPacket(2);
        result = true;
    }
    return result;
}

u16 Network::func_020a1b08(u32 offset) {
    return ReadWord(offset, 13, 1);
}

bool Network::func_020a1b40(u16 sender, u16 a, u16 b, u16 c) {
    bool result = false;

    if (GetFreeWords() >= 4) {
        WriteWord(0, MakeHeader(sender, 14));
        WriteWord(1, a);
        WriteWord(2, b);
        WriteWord(3, c);
        CommitPacket(4);
        result = true;
    }
    return result;
}

u16 Network::func_020a1b98(u32 offset) {
    return ReadWord(offset, 14, 1);
}

u16 Network::func_020a1bd0(u32 offset) {
    return ReadWord(offset, 14, 2);
}

u16 Network::func_020a1c08(u32 offset) {
    return ReadWord(offset, 14, 3);
}

bool Network::func_020a1c40(u16 sender, u16 a, u16 b) {
    bool result = false;

    if (GetFreeWords() >= 3) {
        WriteWord(0, MakeHeader(sender, 15));
        WriteWord(1, a);
        WriteWord(2, b);
        CommitPacket(3);
        result = true;
    }
    return result;
}

u16 Network::func_020a1c8c(u32 offset) {
    return ReadWord(offset, 15, 1);
}

u16 Network::func_020a1cc4(u32 offset) {
    return ReadWord(offset, 15, 2);
}

bool Network::func_020a1cfc(u16 sender, u16 a) {
    bool result = false;
    if (func_0207cef4() == 1) {
        return false;
    }
    if (GetFreeWords() >= 2) {
        WriteWord(0, MakeHeader(sender, 16));
        WriteWord(1, a);
        CommitPacket(2);
        result = true;
    }
    return result;
}

u16 Network::func_020a1d48(u32 offset) {
    return ReadWord(offset, 16, 1);
}

bool Network::SendAppearance(u16 sender, CharacterAppearance appearance, s32 arg, bool flag, const char *text, u16 value) {
    bool result = false;
    if (func_0207cef4() == 1) {
        return false;
    }
    if (GetFreeWords() >= 21) {
        WriteWord(0, MakeHeader(sender, 3));
        WriteWord(1, appearance.mJob);
        WriteWord(2, appearance.mUnk_08);
        WriteWord(3, appearance.mUnk_0C);
        WriteWord(4, appearance.mUnk_10[2]);
        WriteWord(5, arg);
        WriteWord(6, flag);
        WriteString(7, text, 27);
        WriteWord(20, value);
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
    if (GetPacketType(data[offset]) == 3) {
        appearance->mUnk_00    = id + 16;
        appearance->mJob       = (data + offset)[1];
        appearance->mUnk_08    = (data + offset)[2];
        appearance->mUnk_0C    = (data + offset)[3];
        appearance->mUnk_10[2] = (data + offset)[4];
        appearance->mUnk_1C[0] = 0;
        appearance->mUnk_1C[1] = 0;
        result                 = true;
    }
    return result;
}

bool Network::func_020a1ea4(u32 offset) {
    u16 *data   = mData;
    bool result = false;

    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 3) {
        result = (data + offset)[6] != 0;
    }
    return result;
}

bool Network::func_020a1ee4(u32 offset, char *text) {
    u16 *data   = mData;
    bool result = false;
    MI_CpuFill8(text, 0, 27);
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 3) {
        MI_CpuCopy8(&data[offset + 7], text, 27);
        result = true;
    }
    return result;
}

u16 Network::func_020a1f34(u32 offset) {
    return ReadWord(offset, 3, 20);
}

bool Network::SendStats(u16 sender, UnitStats stats, u16 value) {
    bool result = false;
    if (func_0207cef4() == 1) {
        return false;
    }
    if (GetFreeWords() >= 20) {
        WriteWord(0, MakeHeader(sender, 4));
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
        WriteWord(19, value);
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
    if (GetPacketType(data[offset]) == 4) {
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

u16 Network::func_020a2158(u32 offset) {
    return ReadWord(offset, 4, 19);
}

bool Network::SendAbilities(u16 sender, const s32 *ids, const u8 *levels, u16 count, u16 arg) {
    bool result = false;
    if (func_0207cef4() == 1) {
        return false;
    }
    if (GetFreeWords() >= 11) {
        WriteWord(0, MakeHeader(sender, 5));
        if (count > 8) {
            count = 8;
        }
        WriteWord(1, count);
        for (u32 i = 0; i < count; i++) {
            u16 pair = levels[i];
            pair |= (u16) ids[i] << 8;
            WriteWord(2 + i, pair);
        }
        WriteWord(10, arg);
        CommitPacket(11);
        result = true;
    }
    return result;
}

u16 Network::GetAbilityCount(u32 offset) {
    return ReadWord(offset, 5, 1);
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
    if (GetPacketType(data[offset]) == 5 && index < 8) {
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

u16 Network::func_020a22d0(u32 offset) {
    return ReadWord(offset, 5, 10);
}

bool Network::SendEquipmentFirstHalf(u16 sender, const Equipment *items, u16 arg) {
    bool result = false;
    if (func_0207cef4() == 1) {
        return false;
    }
    if (GetFreeWords() >= 30) {
        WriteWord(0, MakeHeader(sender, 6));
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
        WriteWord(29, arg);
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
    if (GetPacketType(data[offset]) == 6 && index >= 0 && index <= 3) {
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

u16 Network::func_020a2430(u32 offset) {
    return ReadWord(offset, 6, 29);
}

bool Network::SendEquipmentSecondHalf(u16 sender, const Equipment *items, u16 arg) {
    bool result = false;
    if (func_0207cef4() == 1) {
        return false;
    }
    if (GetFreeWords() >= 30) {
        WriteWord(0, MakeHeader(sender, 7));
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
        WriteWord(29, arg);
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
    if (GetPacketType(data[offset]) == 7 && index >= 4 && index <= 7) {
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

u16 Network::func_020a2594(u32 offset) {
    return ReadWord(offset, 7, 29);
}

bool Network::func_020a25cc(u16 sender, s8 value0, s8 value1, s8 value2, s8 value3, s8 value4, s8 value5, const s8 *first,
                            const u8 *second, const u32 *values, u16 arg) {
    bool result = false;
    if (func_0207cef4() == 1) {
        return false;
    }
    if (GetFreeWords() >= 23) {
        WriteWord(0, MakeHeader(sender, 8));
        u16 pair = value0;
        pair |= (u16) (value1 & 0xFF) << 8;
        WriteWord(1, pair);
        pair = value2;
        pair |= (u16) (value3 & 0xFF) << 8;
        WriteWord(2, pair);
        pair = value4;
        pair |= (u16) (value5 & 0xFF) << 8;
        WriteWord(3, pair);
        pair = first[0];
        pair |= (u16) (first[1] & 0xFF) << 8;
        WriteWord(4, pair);
        pair = first[2];
        pair |= (u16) (first[3] & 0xFF) << 8;
        WriteWord(5, pair);
        pair = first[4];
        pair |= (u16) (first[5] & 0xFF) << 8;
        WriteWord(6, pair);
        pair = first[6];
        pair |= (u16) (first[7] & 0xFF) << 8;
        WriteWord(7, pair);
        WriteWord(8, first[8]);
        pair = second[0];
        pair |= (u16) (second[1] & 0xFF) << 8;
        WriteWord(9, pair);
        pair = second[2];
        pair |= (u16) (second[3] & 0xFF) << 8;
        WriteWord(10, pair);
        pair = second[4];
        pair |= (u16) (second[5] & 0xFF) << 8;
        WriteWord(11, pair);
        pair = second[6];
        pair |= (u16) (second[7] & 0xFF) << 8;
        WriteWord(12, pair);
        WriteWord(13, second[8]);
        for (u32 i = 0; i < 4; i++) {
            u32 base = 14 + i * 2;
            pair     = values[i] >> 16;
            WriteWord(base, pair);
            pair = values[i];
            WriteWord(base + 1, pair);
        }
        WriteWord(22, arg);
        CommitPacket(23);
        result = true;
    }
    return result;
}

bool Network::func_020a2774(u32 offset, s8 *value0, s8 *value1, s8 *value2, s8 *value3, s8 *value4, s8 *value5) {
    u16 *data  = mData;
    s32 result = false;
    if (value0) {
        *value0 = 0;
    }
    if (value1) {
        *value1 = 0;
    }
    if (value2) {
        *value2 = 0;
    }
    if (value3) {
        *value3 = 0;
    }
    if (value4) {
        *value4 = 0;
    }
    if (value5) {
        *value5 = 0;
    }
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 8) {
        u16 pair;
        pair = (data + offset)[1];
        if (value0) {
            *value0 = pair;
        }
        if (value1) {
            *value1 = pair >> 8;
        }
        pair = (data + offset)[2];
        if (value2) {
            *value2 = pair;
        }
        if (value3) {
            *value3 = pair >> 8;
        }
        pair = (data + offset)[3];
        if (value4) {
            *value4 = pair;
        }
        if (value5) {
            *value5 = pair >> 8;
        }
        result = true;
    }
    return result;
}

// The indexed readers below also require a packet of the expected type.
s8 Network::func_020a2854(u32 offset, u32 index) {
    s8 result;
    u16 *data = mData;

    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 8) {
        u16 pair = data[offset + 4 + index / 2];
        if ((index & 1) == 0) {
            result = (s8) pair;
        } else {
            result = (s8) (pair >> 8);
        }
    }
    return result;
}

u8 Network::func_020a28a8(u32 offset, u32 index) {
    s8 result;
    u16 *data = mData;

    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 8) {
        u16 pair = data[offset + 9 + index / 2];
        if ((index & 1) == 0) {
            result = (s8) pair;
        } else {
            result = (s8) (pair >> 8);
        }
    }
    return result;
}

u32 Network::func_020a2900(u32 offset, u32 index) {
    u32 result;
    u16 *data = mData;

    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 8) {
        offset += 14 + index * 2;
        result = ((data + offset)[0] << 16) | (data + offset)[1];
    }
    return result;
}

u16 Network::func_020a2948(u32 offset) {
    return ReadWord(offset, 8, 22);
}

bool Network::func_020a2980(u16 sender, const s16 *values, u16 arg) {
    bool result = false;
    if (func_0207cef4() == 1) {
        return false;
    }
    if (GetFreeWords() >= 27) {
        WriteWord(0, MakeHeader(sender, 9));
        for (u32 row = 0; row < 5; row++) {
            for (u32 col = 0; col < 5; col++) {
                u32 index = col + row * 5;
                WriteWord(index + 1, values[index]);
            }
        }
        WriteWord(26, arg);
        CommitPacket(27);
        result = true;
    }
    return result;
}

s16 Network::func_020a29fc(u32 offset, u32 row, u32 column) {
    s16 result;
    u16 *data = mData;

    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 9) {
        result = (s16) data[offset + (column + (1 + row * 5))];
    }
    return result;
}

u16 Network::func_020a2a48(u32 offset) {
    return ReadWord(offset, 9, 26);
}

bool Network::func_020a2a80(u16 sender, const s16 *values, u16 arg) {
    bool result = false;
    if (func_0207cef4() == 1) {
        return false;
    }
    if (GetFreeWords() >= 22) {
        WriteWord(0, MakeHeader(sender, 10));
        for (u32 row = 0; row < 4; row++) {
            for (u32 col = 0; col < 5; col++) {
                u32 index = col + row * 5;
                WriteWord(index + 1, values[index]);
            }
        }
        WriteWord(21, arg);
        CommitPacket(22);
        result = true;
    }
    return result;
}

s16 Network::func_020a2afc(u32 offset, u32 row, u32 column) {
    s16 result;
    u16 *data = mData;

    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 10) {
        result = (s16) data[offset + (column + (1 + row * 5))];
    }
    return result;
}

u16 Network::func_020a2b48(u32 offset) {
    return ReadWord(offset, 10, 21);
}
