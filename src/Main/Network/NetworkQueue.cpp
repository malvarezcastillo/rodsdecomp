#include "Network/Network.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"

#pragma thumb on

static Network *sNetwork;
static u32 sPacketWords[] = {0, 16, 4, 21, 20, 11, 30, 30, 23, 27, 22, 8, 36, 2, 4,  3,  2,  7, 11, 3, 5,  4, 4,
                             2, 7,  3, 4,  1,  2,  2,  12, 5,  3,  3,  6, 8,  7, 13, 12, 24, 0, 13, 4, 39, 2};

Network::Network() :
    mPerPeer(),
    mLocalId(),
    mSend(),
    mData(),
    mSingleData(),
    mLocalData(),
    mSequence(),
    mSendWords(),
    mQueue(),
    mRead(),
    mWrite(),
    mPacketCount(),
    mSent(),
    mRepeated(),
    mSkipped(),
    mReceivedSequence(),
    mOffset(),
    mPeer(3) {
    MI_CpuClear32(mPackets, sizeof(mPackets));
    MI_CpuClear16(mQueue, sizeof(mQueue));
    MI_CpuFill16(mReceivedSequence, 0xffff, sizeof(mReceivedSequence));
}

void Network::Create() {
    if (!sNetwork) {
        sNetwork = new(0, 0, 0) Network();
    }
}

Network *Network::GetInstance() {
    return sNetwork;
}

void Network::Init(bool single, bool local, u16 id, u8 *send, u8 *receive) {
    if (single) {
        if (mLocalData) {
            delete[] mLocalData;
            mLocalData = NULL;
        }
        if (!mSingleData) {
            mSingleData = new(0, 0, 0) u16[84];
            MI_CpuClear16(mSingleData, 168);
        }
        mSend    = mSingleData;
        mData    = mSingleData;
        mPerPeer = Multiplayer::MODE_NONE;
        mLocalId = 0;
    } else {
        if (mSingleData) {
            delete[] mSingleData;
            mSingleData = NULL;
        }
        if (!mLocalData) {
            mLocalData = new(0, 0, 0) u16[84];
            MI_CpuClear16(mLocalData, 168);
        }
        mSend    = (u16 *) send;
        mData    = (u16 *) receive;
        mPerPeer = local ? Multiplayer::MODE_LOCAL : Multiplayer::MODE_WIFI;
        mLocalId = id;
    }
    MI_CpuClear16(mSend, 168);
    for (u32 i = 0; i < 3; i++) {
        mSequence[i] = 1;
    }
    mSendWords = 2;
    mSent      = 0;
}

u32 Network::GetFreeWords() {
    if (mRead == mWrite) {
        return 256;
    }
    if (mRead < mWrite) {
        return 256 - mWrite + mRead;
    }
    return mRead - mWrite;
}

void Network::WriteWord(u32 index, u16 value) {
    mQueue[(mWrite + index) & 255] = value;
}

void Network::WriteBytes(u32 index, const void *data, u32 size) {
    u32 pos = (mWrite + index) & 255;
    if (mRead < pos) {
        u32 space = 256 - pos;
        if (space < (size + 1) / 2) {
            MI_CpuCopy8(data, &mQueue[pos], space * 2);
            MI_CpuCopy8((const u8 *) data + space * 2, mQueue, size - space * 2);
        } else {
            MI_CpuCopy8(data, &mQueue[pos], size);
        }
    } else {
        MI_CpuCopy8(data, &mQueue[pos], size);
    }
}

void Network::WriteString(u32 index, const char *text, u32 size) {
    u32 pos = (mWrite + index) & 255;
    if (mRead < pos) {
        u32 space = 256 - pos;
        if (space < (size + 1) / 2) {
            MI_CpuCopy8(text, &mQueue[pos], space * 2);
            MI_CpuCopy8(text + space * 2, mQueue, size - space * 2);
        } else {
            MI_CpuCopy8(text, &mQueue[pos], size);
        }
    } else {
        MI_CpuCopy8(text, &mQueue[pos], size);
    }
}

void Network::CommitPacket(u32 words) {
    mWrite = (mWrite + words) & 255;
    ++mPacketCount;
}

void Network::FillSendBuffer() {
    u16 *send  = mSend;
    u32 pos    = mRead;
    u32 left   = mPacketCount;
    u32 total  = 0;
    u32 first  = 0;
    u32 second = 0;
    MI_CpuClear8(send, 168);
    if (mPerPeer == Multiplayer::MODE_WIFI) {
        MI_CpuClear8(mLocalData, 168);
    }
    send[0]    = mSequence[mLocalId];
    send[1]    = 0;
    mSendWords = 2;
    if (left && WasSent() != 1) {
        while (left) {
            u32 type  = GetPacketType(mQueue[pos]);
            u32 words = type == PACKET_POINTS_SKILL ? mQueue[(pos + 6) & 255] * 6 + 7 : sPacketWords[type];
            if (total + words > 82) {
                break;
            }
            if (!first) {
                pos += words;
                if (pos >= 256) {
                    first  = 256 - mRead;
                    second = pos - 256;
                    pos    = second;
                }
            } else {
                second += words;
                pos += words;
            }
            total += words;
            --left;
        }
        if (first) {
            MI_CpuCopy16(&mQueue[mRead], send + 2, first * 2);
            if (second) {
                MI_CpuCopy16(mQueue, send + (first + 2), second * 2);
            }
        } else if (total) {
            MI_CpuCopy16(&mQueue[mRead], send + 2, total * 2);
        }
        send[1] = mPacketCount - left;
        mSendWords += total;
        mRead        = pos;
        mPacketCount = left;
        if (mPerPeer == Multiplayer::MODE_WIFI) {
            MI_CpuCopy8(send, mLocalData, 168);
        }
    }
}

void Network::UpdateSequence(u32 peers) {
    if (mPerPeer == Multiplayer::MODE_WIFI) {
        mRepeated = false;
        mSkipped  = false;
        for (u32 i = 0; i < 3; ++i) {
            if (peers & (1 << i)) {
                if (i == mLocalId) {
                    ++mSequence[i];
                } else {
                    u16 seq  = GetPeerBuffer(i)[0];
                    int diff = seq - mSequence[i];
                    if (diff != 1) {
                        if (!diff) {
                            mRepeated = true;
                        } else {
                            mSequence[i] = seq;
                            mSkipped     = true;
                        }
                    } else {
                        ++mSequence[i];
                    }
                }
            }
        }
    }
}

void Network::Update() {
    u32 pos;
    u32 count = 1;
    u16 *data;
    u32 type;
    u32 index = 0;
    u32 peer  = 0;
    u32 packets;
    MI_CpuClear32(mPackets, sizeof(mPackets));
    if (mPerPeer) {
        count = 3;
    }
    for (u32 i = 0; i < count; ++i) {
        data = GetPeerBuffer(i);
        pos  = 2;
        if (!data) {
            continue;
        }
        packets = data[1];
        if (packets && mPerPeer == Multiplayer::MODE_WIFI) {
            if (data[0] == mReceivedSequence[i]) {
                packets = 0;
            } else {
                mReceivedSequence[i] = data[0];
            }
        }
        // Original bug: the number of packets is not checked, so a malformed buffer writes past the end of mPackets.
        for (u32 j = 0; j < packets; ++j) {
            type = GetPacketType(data[pos]);
            if (type >= PACKET_TYPE_COUNT) {
                return;
            }
            mPackets[index] = GetSender(data[pos]) & 31;
            mPackets[index] |= (type & 255) << 5;
            mPackets[index] |= (pos & 255) << 13;
            mPackets[index] |= (peer & 15) << 21;
            switch (type) {
                case PACKET_TARGET_SKILL:
                    mPackets[index] |= (data[pos + 2] & 1) << 25;
                    break;
                case PACKET_TARGET_SKILL_NO_CHARGE:
                    mPackets[index] |= (data[pos + 2] & 1) << 25;
                    break;
                case PACKET_POSITION_SKILL:
                    mPackets[index] |= (data[pos + 2] & 1) << 25;
                    break;
                case PACKET_POSITION_SKILL_NO_CHARGE:
                    mPackets[index] |= (data[pos + 2] & 1) << 25;
                    break;
                case PACKET_LINE_SKILL:
                    mPackets[index] |= (data[pos + 2] & 1) << 25;
                    break;
                case PACKET_POINTS_SKILL:
                    mPackets[index] |= (data[pos + 2] & 1) << 25;
                    break;
                case PACKET_CIRCLE_SKILL:
                    mPackets[index] |= (data[pos + 2] & 1) << 25;
                    break;
            }
            ++index;
            if (type == PACKET_POINTS_SKILL) {
                pos += data[pos + 6] * 6 + 7;
            } else {
                pos += sPacketWords[type];
            }
        }
        ++peer;
    }
}

u32 Network::FindPacket(u32 sender, u32 type, u32 *index) {
    u32 i      = 0;
    u32 result = 0;
    if (index) {
        i = *index;
    }
    for (; i < 32; ++i) {
        u32 id     = mPackets[i] & 31;
        u32 packet = (mPackets[i] >> 5) & 255;
        if (id == sender && packet == type) {
            mOffset = (mPackets[i] >> 13) & 255;
            mPeer   = (mPackets[i] >> 21) & 15;
            result  = mOffset;
            break;
        }
    }
    if (index) {
        *index = i + 1;
    }
    return result;
}

bool Network::FindSkillPacket(u32 sender, u32 *offset, u32 *type, bool *flag) {
    bool result = false;
    if (offset) {
        *offset = 0;
    }
    if (type) {
        *type = 0;
    }
    if (flag) {
        *flag = false;
    }
    for (u32 i = 0; i < 32; ++i) {
        u32 id     = mPackets[i] & 31;
        u32 packet = (mPackets[i] >> 5) & 255;
        u32 pos    = (mPackets[i] >> 13) & 255;
        if (id == sender) {
            bool found = false;
            switch (packet) {
                case PACKET_TARGET_SKILL:
                    if (flag) {
                        *flag = (mData + pos)[2] != 0;
                    }
                    found = true;
                    break;
                case PACKET_TARGET_SKILL_NO_CHARGE:
                    if (flag) {
                        *flag = (mData + pos)[2] != 0;
                    }
                    found = true;
                    break;
                case PACKET_POSITION_SKILL:
                    if (flag) {
                        *flag = (mData + pos)[2] != 0;
                    }
                    found = true;
                    break;
                case PACKET_POSITION_SKILL_NO_CHARGE:
                    if (flag) {
                        *flag = (mData + pos)[2] != 0;
                    }
                    found = true;
                    break;
                case PACKET_LINE_SKILL:
                    if (flag) {
                        *flag = (mData + pos)[2] != 0;
                    }
                    found = true;
                    break;
                case PACKET_POINTS_SKILL:
                    if (flag) {
                        *flag = (mData + pos)[2] != 0;
                    }
                    found = true;
                    break;
                case PACKET_CIRCLE_SKILL:
                    if (flag) {
                        *flag = (mData + pos)[2] != 0;
                    }
                    found = true;
                    break;
            }
            if (found) {
                if (type) {
                    *type = packet;
                }
                if (offset) {
                    *offset = pos;
                }
                mOffset = pos;
                mPeer   = (mPackets[i] >> 21) & 15;
                result  = true;
                break;
            }
        }
    }
    return result;
}

void Network::SetLocalId(u16 id) {
    mLocalId = id;
}

u16 *Network::GetPeerBuffer(u16 id) {
    if (mLocalId == id && gGameData->mMultiplayerMode == Multiplayer::MODE_WIFI) {
        return mLocalData;
    }
    return (u16 *) ((u8 *) mData + 168 * id);
}

u32 Network::GetSendSize() {
    return mSendWords * 2;
}

void Network::SetSent(u8 sent) {
    mSent = sent;
}

u8 Network::WasSent() {
    return mSent;
}
