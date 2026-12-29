#include "Graphics/cVecFx32.hpp"
#include "Network/Network.hpp"

#pragma thumb on

bool Network::func_0207cefc(u16 sender, s8 id, u16 arg, u32 first, u32 second) {
    bool result = false;
    if (GetFreeWords() >= 7) {
        WriteWord(0, MakeHeader(sender, 17));
        WriteWord(1, id);
        WriteWord(2, arg);
        WriteBytes(3, &first, sizeof(first));
        WriteBytes(5, &second, sizeof(second));
        CommitPacket(7);
        result = true;
    }
    return result;
}

bool Network::func_0207cf60(u32 offset, s8 *id, u16 *arg, u32 *first, u32 *second) {
    u16 *data   = mData;
    bool result = false;
    if (id) {
        *id = 0;
    }
    if (arg) {
        *arg = 0;
    }
    if (first) {
        *first = 0;
    }
    if (second) {
        *second = 0;
    }
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 17) {
        if (id) {
            *id = (data + offset)[1];
        }
        if (arg) {
            *arg = (data + offset)[2];
        }
        if (first) {
            MI_CpuCopy8(&data[offset + 3], first, sizeof(*first));
        }
        if (second) {
            MI_CpuCopy8(&data[offset + 5], second, sizeof(*second));
        }
        result = true;
    }
    return result;
}

bool Network::func_0207d018(u16 sender, s8 id, u16 arg, cVecFx32 position) {
    bool result = false;
    if (GetFreeWords() >= 11) {
        WriteWord(0, MakeHeader(sender, 18));
        WriteWord(1, id);
        WriteWord(2, arg);
        WriteBytes(3, &position, sizeof(position));
        CommitPacket(11);
        result = true;
    }
    return result;
}

bool Network::func_0207d070(u32 offset, s8 *id, u16 *arg, cVecFx32 *position) {
    u16 *data   = mData;
    bool result = false;
    if (id) {
        *id = 0;
    }
    if (arg) {
        *arg = 0;
    }
    if (position) {
        position->Set(0, 0, 0);
    }
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 18) {
        if (id) {
            *id = (data + offset)[1];
        }
        if (arg) {
            *arg = (data + offset)[2];
        }
        if (position) {
            MI_CpuCopy8(&data[offset + 3], position, sizeof(*position));
        }
        result = true;
    }
    return result;
}

bool Network::func_0207d10c(u16 sender, s8 id, u16 arg) {
    bool result = false;
    if (GetFreeWords() >= 3) {
        WriteWord(0, MakeHeader(sender, 19));
        WriteWord(1, id);
        WriteWord(2, arg);
        CommitPacket(3);
        result = true;
    }
    return result;
}

bool Network::func_0207d158(u32 offset, s8 *id, u16 *arg) {
    u16 *data   = mData;
    bool result = false;
    if (id) {
        *id = 0;
    }
    if (arg) {
        *arg = 0;
    }
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 19) {
        if (id) {
            *id = (data + offset)[1];
        }
        if (arg) {
            *arg = (data + offset)[2];
        }
        result = true;
    }
    return result;
}

bool Network::func_0207d1c4(u16 sender, s8 id, u16 arg, u32 value) {
    bool result = false;
    if (GetFreeWords() >= 5) {
        WriteWord(0, MakeHeader(sender, 20));
        WriteWord(1, id);
        WriteWord(2, arg);
        WriteBytes(3, &value, sizeof(value));
        CommitPacket(5);
        result = true;
    }
    return result;
}

bool Network::func_0207d21c(u32 offset, s8 *id, u16 *arg, u32 *value) {
    u16 *data   = mData;
    bool result = false;
    if (id) {
        *id = 0;
    }
    if (arg) {
        *arg = 0;
    }
    if (value) {
        *value = 0;
    }
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 20) {
        if (id) {
            *id = (data + offset)[1];
        }
        if (arg) {
            *arg = (data + offset)[2];
        }
        if (value) {
            MI_CpuCopy8(&data[offset + 3], value, sizeof(*value));
        }
        result = true;
    }
    return result;
}

bool Network::func_0207d2b0(u16 sender, s8 id, u16 arg, s8 x, s8 y) {
    bool result = false;
    if (GetFreeWords() >= 4) {
        WriteWord(0, MakeHeader(sender, 21));
        WriteWord(1, id);
        WriteWord(2, arg);
        u16 packed = y;
        packed |= x << 8;
        WriteWord(3, packed);
        CommitPacket(4);
        result = true;
    }
    return result;
}

bool Network::func_0207d318(u32 offset, s8 *id, u16 *arg, s8 *x, s8 *y) {
    u16 *data   = mData;
    bool result = false;
    if (id) {
        *id = 0;
    }
    if (arg) {
        *arg = 0;
    }
    if (x) {
        *x = 0;
    }
    if (y) {
        *y = 0;
    }
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 21) {
        if (id) {
            *id = (data + offset)[1];
        }
        if (arg) {
            *arg = (data + offset)[2];
        }
        if (x) {
            *x = (data + offset)[3] >> 8;
        }
        if (y) {
            *y = (data + offset)[3];
        }
        result = true;
    }
    return result;
}

bool Network::func_0207d3b8(u16 sender, const u16 *values) {
    bool result = false;
    if (GetFreeWords() >= 4 && values) {
        WriteWord(0, MakeHeader(sender, 22));
        WriteWord(1, values[0]);
        WriteWord(2, values[1]);
        WriteWord(3, values[2]);
        CommitPacket(4);
        result = true;
    }
    return result;
}

u16 Network::func_0207d410(u32 offset, u16 index) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 22 && index < 3) {
        result = data[offset + 1 + index];
    }
    return result;
}

bool Network::func_0207d454(u16 sender, fx32 value) {
    bool result = false;
    if (GetFreeWords() >= 2) {
        WriteWord(0, MakeHeader(sender, 23));
        WriteWord(1, value >> FX32_SHIFT);
        CommitPacket(2);
        result = true;
    }
    return result;
}

fx32 Network::func_0207d494(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 23) {
        result = (data + offset)[1];
    }
    return FX32_CONST(result);
}

bool Network::SendMove(u16 sender, cVecFx32 pos) {
    bool result = false;
    if (GetFreeWords() >= 7) {
        WriteWord(0, MakeHeader(sender, 24));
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
    if (GetPacketType(data[offset]) == 24) {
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

bool Network::func_0207d5d8(u16 sender, u16 arg, fx32 value) {
    bool result = false;
    if (GetFreeWords() >= 3) {
        WriteWord(0, MakeHeader(sender, 25));
        WriteWord(1, arg);
        WriteWord(2, value >> FX32_SHIFT);
        CommitPacket(3);
        result = true;
    }
    return result;
}

u16 Network::func_0207d624(u32 offset) {
    return ReadWord(offset, 25, 1);
}

fx32 Network::func_0207d65c(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 25) {
        result = (data + offset)[2];
    }
    return FX32_CONST(result);
}

bool Network::func_0207d6b8(u16 sender, u16 a, u16 b, u16 c) {
    bool result = false;
    if (GetFreeWords() >= 4) {
        WriteWord(0, MakeHeader(sender, 26));
        WriteWord(1, a);
        WriteWord(2, b);
        WriteWord(3, c);
        CommitPacket(4);
        result = true;
    }
    return result;
}

u16 Network::func_0207d710(u32 offset) {
    return ReadWord(offset, 26, 1);
}

u16 Network::func_0207d748(u32 offset) {
    return ReadWord(offset, 26, 2);
}

u16 Network::func_0207d780(u32 offset) {
    return ReadWord(offset, 26, 3);
}

bool Network::func_0207d7b8(u16 sender) {
    bool result = false;
    if (GetFreeWords() >= 1) {
        WriteWord(0, MakeHeader(sender, 27));
        CommitPacket(1);
        result = true;
    }
    return result;
}

bool Network::func_0207d7ec(u16 sender, u16 a) {
    bool result = false;
    if (GetFreeWords() >= 2) {
        WriteWord(0, MakeHeader(sender, 28));
        WriteWord(1, a);
        CommitPacket(2);
        result = true;
    }
    return result;
}

u16 Network::func_0207d82c(u32 offset) {
    return ReadWord(offset, 28, 1);
}

bool Network::func_0207d864(u16 sender, u16 a) {
    bool result = false;
    if (GetFreeWords() >= 2) {
        WriteWord(0, MakeHeader(sender, 29));
        WriteWord(1, a);
        CommitPacket(2);
        result = true;
    }
    return result;
}

u16 Network::func_0207d8a4(u32 offset) {
    return ReadWord(offset, 29, 1);
}

bool Network::func_0207d8dc(u8 id, u16 sender, u16 a, s32 b, s32 c, s16 d, u16 e, u16 f, s16 g, s16 h, s16 i, s16 j) {
    bool result = false;
    if (GetFreeWords() >= 12) {
        WriteWord(0, MakeHeader(sender, 30));
        WriteWord(1, id);
        WriteWord(2, a);
        WriteWord(3, b);
        WriteWord(4, c);
        WriteWord(5, d);
        WriteWord(6, e);
        WriteWord(7, f);
        WriteWord(8, g);
        WriteWord(9, h);
        WriteWord(10, i);
        WriteWord(11, j);
        CommitPacket(12);
        result = true;
    }
    return result;
}

u8 Network::func_0207d998(u32 offset) {
    u16 *data = mData;
    u8 result = 0xff;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 30) {
        result = (data + offset)[1];
    }
    return result;
}

u16 Network::func_0207d9d4(u32 offset) {
    return ReadWord(offset, 30, 2);
}

u16 Network::func_0207da0c(u32 offset) {
    u16 *data  = mData;
    u16 result = 9;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 30) {
        result = (data + offset)[3];
    }
    return result;
}

u16 Network::func_0207da44(u32 offset) {
    return ReadWord(offset, 30, 4);
}

s16 Network::func_0207da7c(u32 offset) {
    u16 *data  = mData;
    s16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 30) {
        result = (data + offset)[5];
    }
    return result;
}

u16 Network::func_0207dab4(u32 offset) {
    return ReadWord(offset, 30, 6);
}

u16 Network::func_0207daec(u32 offset) {
    return ReadWord(offset, 30, 7);
}

s16 Network::func_0207db24(u32 offset) {
    u16 *data  = mData;
    s16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 30) {
        result = (data + offset)[8];
    }
    return result;
}

s16 Network::func_0207db5c(u32 offset) {
    u16 *data  = mData;
    s16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 30) {
        result = (data + offset)[9];
    }
    return result;
}

s16 Network::func_0207db94(u32 offset) {
    u16 *data  = mData;
    s16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 30) {
        result = (data + offset)[10];
    }
    return result;
}

s16 Network::func_0207dbcc(u32 offset) {
    u16 *data  = mData;
    s16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 30) {
        result = (data + offset)[11];
    }
    return result;
}

bool Network::func_0207dc04(u16 sender, u32 first, u32 second) {
    bool result = false;
    if (GetFreeWords() >= 5) {
        WriteWord(0, MakeHeader(sender, 31));
        WriteBytes(1, &first, sizeof(first));
        WriteBytes(3, &second, sizeof(second));
        CommitPacket(5);
        result = true;
    }
    return result;
}

u32 Network::func_0207dc58(u32 offset) {
    u16 *data  = mData;
    u32 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 31) {
        MI_CpuCopy8(&data[offset + 1], &result, sizeof(result));
    }
    return result;
}

u32 Network::func_0207dca0(u32 offset) {
    u16 *data  = mData;
    u32 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 31) {
        MI_CpuCopy8(&data[offset + 3], &result, sizeof(result));
    }
    return result;
}

bool Network::func_0207dce8(u16 sender, u16 a, u16 b) {
    bool result = false;
    if (GetFreeWords() >= 3) {
        WriteWord(0, MakeHeader(sender, 32));
        WriteWord(1, a);
        WriteWord(2, b);
        CommitPacket(3);
        result = true;
    }
    return result;
}

u16 Network::func_0207dd34(u32 offset) {
    u16 *data  = mData;
    u16 result = 0xffff;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 32) {
        result = (data + offset)[1];
    }
    return result;
}

u16 Network::func_0207dd70(u32 offset) {
    u16 *data  = mData;
    u16 result = 0xffff;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 32) {
        result = (data + offset)[2];
    }
    return result;
}

bool Network::func_0207ddac(u16 sender, u16 a, u16 b) {
    bool result = false;
    if (GetFreeWords() >= 3) {
        WriteWord(0, MakeHeader(sender, 33));
        WriteWord(1, a);
        WriteWord(2, b);
        CommitPacket(3);
        result = true;
    }
    return result;
}

u16 Network::func_0207ddf8(u32 offset) {
    u16 *data  = mData;
    u16 result = 0xffff;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 33) {
        result = (data + offset)[1];
    }
    return result;
}

u16 Network::func_0207de34(u32 offset) {
    u16 *data  = mData;
    u16 result = 0xffff;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 33) {
        result = (data + offset)[2];
    }
    return result;
}

bool Network::func_0207de70(u16 sender, u16 a, u16 b, u16 c, u16 d, fx32 value) {
    bool result = false;
    if (GetFreeWords() >= 6) {
        WriteWord(0, MakeHeader(sender, 34));
        WriteWord(1, a);
        WriteWord(2, b);
        WriteWord(3, c);
        WriteWord(4, d);
        WriteWord(5, value >> FX32_SHIFT);
        CommitPacket(6);
        result = true;
    }
    return result;
}

u16 Network::func_0207dee0(u32 offset) {
    return ReadWord(offset, 34, 1);
}

u16 Network::func_0207df18(u32 offset) {
    return ReadWord(offset, 34, 2);
}

u16 Network::func_0207df50(u32 offset) {
    return ReadWord(offset, 34, 3);
}

u16 Network::func_0207df88(u32 offset) {
    return ReadWord(offset, 34, 4);
}

fx32 Network::func_0207dfc0(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 34) {
        result = (data + offset)[5];
    }
    return FX32_CONST(result);
}

bool Network::func_0207e01c(u16 id, u16 sender, bool flag, u16 a, u16 b, u16 c, u16 d, u16 e) {
    bool result = false;
    if (GetFreeWords() >= 8) {
        WriteWord(0, MakeHeader(sender, 35));
        WriteWord(1, id);
        WriteWord(2, flag);
        WriteWord(3, a);
        WriteWord(4, b);
        WriteWord(5, c);
        WriteWord(6, d);
        WriteWord(7, e);
        CommitPacket(8);
        result = true;
    }
    return result;
}

bool Network::func_0207e0a4(u16 id, u16 sender, bool flag, u16 a, u16 b, u16 c, cVecFx32 pos, u16 arg) {
    bool result = false;
    if (GetFreeWords() >= 13) {
        WriteWord(0, MakeHeader(sender, 37));
        WriteWord(1, id);
        WriteWord(2, flag);
        WriteWord(3, a);
        WriteWord(4, b);
        WriteWord(5, c);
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
        WriteWord(12, arg);
        CommitPacket(13);
        result = true;
    }
    return result;
}

bool Network::func_0207e17c(u16 id, u16 sender, bool flag, u16 a, u16 b, u16 c, cVecFx32 first, cVecFx32 second,
                            cVecFx32 third) {
    bool result = false;
    if (GetFreeWords() >= 24) {
        WriteWord(0, MakeHeader(sender, 39));
        WriteWord(1, id);
        WriteWord(2, flag);
        WriteWord(3, a);
        WriteWord(4, b);
        WriteWord(5, c);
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

bool Network::func_0207e30c(u16 id, u16 sender, bool flag, u16 a, u16 b, u16 c, u16 count, const cVecFx32 *positions) {
    bool result = false;
    if (count > 8) {
        count = 8;
    }
    u32 words = 7 + 6 * count;
    if (words <= GetFreeWords()) {
        WriteWord(0, MakeHeader(sender, 40));
        WriteWord(1, id);
        WriteWord(2, flag);
        WriteWord(3, a);
        WriteWord(4, b);
        WriteWord(5, c);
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

bool Network::func_0207e424(u16 id, u16 sender, bool flag, u16 a, u16 b, u16 c, cVecFx32 pos, fx32 value) {
    bool result = false;
    if (GetFreeWords() >= 13) {
        WriteWord(0, MakeHeader(sender, 41));
        WriteWord(1, id);
        WriteWord(2, flag);
        WriteWord(3, a);
        WriteWord(4, b);
        WriteWord(5, c);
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
        WriteWord(12, value >> FX32_SHIFT);
        CommitPacket(13);
        result = true;
    }
    return result;
}

u16 Network::func_0207e500(u32 offset) {
    u16 *data  = mData;
    u16 result = 0xffff;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    u32 type = GetPacketType(data[offset]);
    if (type == 35) {
        result = (data + offset)[1];
    } else if (type == 36) {
        result = (data + offset)[1];
    } else if (type == 37) {
        result = (data + offset)[1];
    } else if (type == 38) {
        result = (data + offset)[1];
    } else if (type == 39) {
        result = (data + offset)[1];
    } else if (type == 40) {
        result = (data + offset)[1];
    } else if (type == 41) {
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
    if (type == 35) {
        result = (data + offset)[2] != 0;
    } else if (type == 36) {
        result = (data + offset)[2] != 0;
    } else if (type == 37) {
        result = (data + offset)[2] != 0;
    } else if (type == 38) {
        result = (data + offset)[2] != 0;
    } else if (type == 39) {
        result = (data + offset)[2] != 0;
    } else if (type == 40) {
        result = (data + offset)[2] != 0;
    } else if (type == 41) {
        result = (data + offset)[2] != 0;
    }
    return result;
}

u16 Network::func_0207e630(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    u32 type = GetPacketType(data[offset]);
    switch (type) {
        case 35:
            result = (data + offset)[3];
            break;
        case 36:
            result = (data + offset)[3];
            break;
        case 37:
            result = (data + offset)[3];
            break;
        case 38:
            result = (data + offset)[3];
            break;
        case 39:
            result = (data + offset)[3];
            break;
        case 40:
            result = (data + offset)[3];
            break;
        case 41:
            result = (data + offset)[3];
            break;
    }
    return result;
}

u16 Network::func_0207e6a8(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    u32 type = GetPacketType(data[offset]);
    switch (type) {
        case 35:
            result = (data + offset)[4];
            break;
        case 36:
            result = (data + offset)[4];
            break;
        case 37:
            result = (data + offset)[4];
            break;
        case 38:
            result = (data + offset)[4];
            break;
        case 39:
            result = (data + offset)[4];
            break;
        case 40:
            result = (data + offset)[4];
            break;
        case 41:
            result = (data + offset)[4];
            break;
    }
    return result;
}

u16 Network::func_0207e720(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    u32 type = GetPacketType(data[offset]);
    switch (type) {
        case 35:
            result = (data + offset)[5];
            break;
        case 36:
            result = (data + offset)[5];
            break;
        case 37:
            result = (data + offset)[5];
            break;
        case 38:
            result = (data + offset)[5];
            break;
        case 39:
            result = (data + offset)[5];
            break;
        case 40:
            result = (data + offset)[5];
            break;
        case 41:
            result = (data + offset)[5];
            break;
    }
    return result;
}

u16 Network::func_0207e798(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    u32 type = GetPacketType(data[offset]);
    if (type == 35) {
        result = (data + offset)[6];
    } else if (type == 36) {
        result = (data + offset)[6];
    }
    return result;
}

cVecFx32 Network::func_0207e7d8(u32 offset) {
    u16 *data = mData;
    cVecFx32 result(0, 0, 0);
    u16 high, low;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    u32 type = GetPacketType(data[offset]);
    if (type == 37) {
        high     = (data + offset)[6];
        low      = (data + offset)[7];
        result.x = (high << 16) | low;
        high     = (data + offset)[8];
        low      = (data + offset)[9];
        result.y = (high << 16) | low;
        high     = (data + offset)[10];
        low      = (data + offset)[11];
        result.z = (high << 16) | low;
    } else if (type == 38) {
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

u16 Network::func_0207e85c(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    u32 type = GetPacketType(data[offset]);
    if (type == 35) {
        result = (data + offset)[7];
    } else if (type == 37) {
        result = (data + offset)[12];
    }
    return result;
}

cVecFx32 Network::func_0207e89c(u32 offset, u16 index) {
    u16 *data = mData;
    cVecFx32 result(0, 0, 0);
    u32 pos = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 39) {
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

u16 Network::func_0207e92c(u32 offset) {
    return ReadWord(offset, 40, 6);
}

cVecFx32 Network::func_0207e964(u32 offset, u16 index) {
    u16 *data = mData;
    cVecFx32 result(0, 0, 0);
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 40) {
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

cVecFx32 Network::func_0207e9e4(u32 offset) {
    u16 *data = mData;
    cVecFx32 result(0, 0, 0);
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 41) {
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

fx32 Network::func_0207ea44(u32 offset) {
    u16 *data  = mData;
    u16 result = 0;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 41) {
        result = (data + offset)[12];
    }
    return FX32_CONST(result);
}

bool Network::func_0207eaa0(u16 sender, u16 a, u16 b, u16 c) {
    bool result = false;
    if (GetFreeWords() >= 4) {
        WriteWord(0, MakeHeader(sender, 42));
        WriteWord(1, a);
        WriteWord(2, b);
        WriteWord(3, c);
        CommitPacket(4);
        result = true;
    }
    return result;
}

u16 Network::func_0207eaf8(u32 offset) {
    return ReadWord(offset, 42, 1);
}

u16 Network::func_0207eb30(u32 offset) {
    return ReadWord(offset, 42, 2);
}

u16 Network::func_0207eb68(u32 offset) {
    return ReadWord(offset, 42, 3);
}

bool Network::func_0207eba0(u16 sender, bool flag, u16 id, const char *text) {
    bool result = false;
    if (GetFreeWords() >= 39) {
        WriteWord(0, MakeHeader(sender, 43));
        WriteWord(1, flag);
        WriteWord(2, id);
        WriteString(3, text, 36);
        CommitPacket(39);
        result = true;
    }
    return result;
}

void Network::func_0207ebf8(u32 offset, bool *flag, u16 *id, char *text) {
    u16 *data = mData;
    if (flag) {
        *flag = false;
    }
    if (id) {
        *id = 0;
    }
    MI_CpuClear8(text, 36);
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 43) {
        if (flag) {
            *flag = (data + offset)[1] != 0;
        }
        if (id) {
            *id = (data + offset)[2];
        }
        MI_CpuCopy8(&data[offset + 3], text, 36);
    }
}

bool Network::func_0207ec80(u16 sender, u16 a) {
    bool result = false;
    if (GetFreeWords() >= 2) {
        WriteWord(0, MakeHeader(sender, 44));
        WriteWord(1, a);
        CommitPacket(2);
        result = true;
    }
    return result;
}

u16 Network::func_0207ecc0(u32 offset) {
    u16 *data  = mData;
    u16 result = 0xffff;
    if (mPerPeer) {
        data = GetPeerBuffer(mPeer);
    }
    if (GetPacketType(data[offset]) == 44) {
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
