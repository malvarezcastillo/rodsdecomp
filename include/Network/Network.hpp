#pragma once

#include "System/Nitro.hpp"

struct CharacterAppearance;
struct UnitStats;
struct Equipment;

class Network {
public:
    /* 000 */ u8 mPerPeer; // 0 single player, 1 local wireless, 2 Wi-Fi
    /* 002 */ u16 mLocalId;
    /* 004 */ u16 *mSend;
    /* 008 */ u16 *mData;
    /* 00C */ u16 *mSingleData;
    /* 010 */ u16 *mLocalData;
    /* 014 */ u16 mSequence[3];
    /* 01C */ u32 mSendWords;
    /* 020 */ u16 mQueue[256];
    /* 220 */ u32 mRead;
    /* 224 */ u32 mWrite;
    /* 228 */ u32 mPacketCount;
    /* 22C */ u8 mUnk_22C;
    /* 22D */ bool mRepeated;
    /* 22E */ bool mSkipped;
    /* 230 */ u16 mReceivedSequence[3];
    /* 238 */ u32 mOffset;
    /* 23C */ u32 mPeer;
    /* 240 */ u32 mPackets[32];
    /* 2C0 */

    Network();
    static void Create();
    static Network *GetInstance();
    void Update();
    void Init(bool single, bool local, u16 id, u8 *send, u8 *receive);
    void func_0207c958();
    void UpdateSequence(u32 peers);
    u32 FindPacket(u32 sender, u32 type, u32 *index);
    bool func_0207cd3c(u32 sender, u32 *offset, u32 *type, bool *flag);
    void SetLocalId(u16 id);
    u32 GetSendSize();
    void func_0207ceec(u8 value);
    u32 GetFreeWords();
    void WriteWord(u32 index, u16 value);
    void WriteBytes(u32 index, const void *data, u32 size);
    void WriteString(u32 index, const char *text, u32 size);
    void CommitPacket(u32 words);
    u16 *GetPeerBuffer(u16 id);
    u8 func_0207cef4();
    u16 MakeHeader(u16 sender, u16 type);
    u16 GetSender(u16 header);
    u16 GetPacketType(u16 header);
    inline u16 ReadWord(u32 offset, u16 packet, u32 field);

    bool func_020a1658(u16 sender, const char *text, u16 a, u16 b);
    bool func_020a16b0(u32 offset, char *text);
    u16 func_020a1700(u32 offset);
    u16 func_020a1738(u32 offset);

    bool func_020a1770(u16 sender, u16 a, u16 b, u16 c);
    u16 func_020a17d4(u32 offset);
    u16 func_020a180c(u32 offset);

    bool func_020a1844(u16 sender, VecFx32 position, u16 arg);
    VecFx32 func_020a18ac(u32 offset);
    u16 func_020a18fc(u32 offset);

    bool func_020a1934(u32 index, u16 id, u16 level);

    bool func_020a1974(u16 sender, u16 count, u16 arg);
    u16 func_020a19cc(u32 offset);
    bool func_020a1a04(u32 offset, u32 index, s32 *id, u8 *level);
    u16 func_020a1a90(u32 offset);

    bool func_020a1ac8(u16 sender, u16 a);
    u16 func_020a1b08(u32 offset);

    bool func_020a1b40(u16 sender, u16 a, u16 b, u16 c);
    u16 func_020a1b98(u32 offset);
    u16 func_020a1bd0(u32 offset);
    u16 func_020a1c08(u32 offset);

    bool func_020a1c40(u16 sender, u16 a, u16 b);
    u16 func_020a1c8c(u32 offset);
    u16 func_020a1cc4(u32 offset);

    bool func_020a1cfc(u16 sender, u16 a);
    u16 func_020a1d48(u32 offset);

    bool SendAppearance(u16 sender, CharacterAppearance appearance, s32 arg, bool flag, const char *text, u16 value);
    bool ReadAppearance(u32 offset, u16 id, CharacterAppearance *appearance);
    bool func_020a1ea4(u32 offset);
    bool func_020a1ee4(u32 offset, char *text);
    u16 func_020a1f34(u32 offset);

    bool SendStats(u16 sender, UnitStats stats, u16 value);
    bool ReadStats(u32 offset, UnitStats *stats);
    u16 func_020a2158(u32 offset);

    bool SendAbilities(u16 sender, const s32 *ids, const u8 *levels, u16 count, u16 arg);
    u16 GetAbilityCount(u32 offset);
    bool ReadAbility(u32 offset, u16 index, s32 *id, u8 *level);
    u16 func_020a22d0(u32 offset);

    bool SendEquipmentFirstHalf(u16 sender, const Equipment *items, u16 arg);
    Equipment ReadEquipmentFirstHalf(u32 offset, s32 index);
    u16 func_020a2430(u32 offset);

    bool SendEquipmentSecondHalf(u16 sender, const Equipment *items, u16 arg);
    Equipment ReadEquipmentSecondHalf(u32 offset, s32 index);
    u16 func_020a2594(u32 offset);

    bool func_020a25cc(u16 sender, s8 value0, s8 value1, s8 value2, s8 value3, s8 value4, s8 value5, const s8 *first,
                       const u8 *second, const u32 *values, u16 arg);
    bool func_020a2774(u32 offset, s8 *value0, s8 *value1, s8 *value2, s8 *value3, s8 *value4, s8 *value5);
    s8 func_020a2854(u32 offset, u32 index);
    u8 func_020a28a8(u32 offset, u32 index);
    u32 func_020a2900(u32 offset, u32 index);
    u16 func_020a2948(u32 offset);

    bool func_020a2980(u16 sender, const s16 *values, u16 arg);
    s16 func_020a29fc(u32 offset, u32 row, u32 column);
    u16 func_020a2a48(u32 offset);

    bool func_020a2a80(u16 sender, const s16 *values, u16 arg);
    s16 func_020a2afc(u32 offset, u32 row, u32 column);
    u16 func_020a2b48(u32 offset);
};

class LocalWireless {
public:
    /* 00 */ u8 mUnk_00[0x3C];
    /* 3C */ u16 mCharacter;
    /* 3E */ u8 mUnk_3E[6];
    /* 44 */ s32 mUnk_44;
    /* 48 */

    LocalWireless();
    ~LocalWireless();

    static LocalWireless *GetInstance();
    void func_020a462c(int value);
    void Reset();
    bool func_020a464c() const;
    bool func_020a47c0() const;
    bool func_020a47d0() const;
};

class WifiConnection {
public:
    /* 000 */ u8 mUnk_00[0xECA];
    /* ECA */ bool mUnk_ECA;
    /* ECB */ u8 mUnk_ECB[0x19];
    /* EE4 */ s32 mErrorCode;
    /* EE8 */ u8 mErrorIndex;
    /* EE9 */ u8 mUnk_EE9[0xA];
    /* EF3 */ bool mUnk_EF3;
    /* EF4 */ u8 mUnk_EF4[8];
    /* EFC */ u16 mCharacter;
    /* EFE */ u8 mUnk_EFE[0x16];
    /* F14 */

    WifiConnection();
    ~WifiConnection();

    static WifiConnection *GetInstance();
    void ClearError();
    void func_020a63a4(u32 index, bool increment);
    bool func_020a6400();
    bool HasFatalError();
};

class Multiplayer {
public:
    /* 00 */ s32 mMode;
    /* 04 */ bool mUnk_04;
    /* 005 */ u8 mUnk_05[0x84B];
    /* 850 */

    Multiplayer();
    ~Multiplayer();

    WifiConnection *GetWifi() {
        return WifiConnection::GetInstance();
    }
    s32 func_02080cf4();
    void func_02080d78();
    static bool CreateLocal();
    static void DestroyLocal();
    static bool CreateWifi();
    static void DestroyWifi();
    static void SetInstances(LocalWireless *local, WifiConnection *wifi, Multiplayer *multiplayer);
    static void ClearInstances();
    static Multiplayer *GetInstance();
    void Update();
    void func_02080458(s32 mode);
    u8 *GetReceiveBuffer(u32 index);
    u8 *GetSendBuffer();
    void func_02080688();
    void func_02080c60(int arg);
    void func_02080698();
    void func_020806c0();
    u16 GetLocalId();
    int GetLinkLevel();
};
