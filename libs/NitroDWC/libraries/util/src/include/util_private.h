#ifndef DWC_UTIL_PRIVATE_H_
#define DWC_UTIL_PRIVATE_H_

#include <nitro.h>
#include <nnsys/g2d.h>
#include <bm/dwc_backup.h>

#ifdef __cplusplus
extern "C" {
#endif

#define UTIL_SCREEN_MAX 2

#define UTIL_SCENE_PLANES (GX_PLANEMASK_BG0 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ)

enum {
    UTIL_FADE_FROM_BLACK,
    UTIL_FADE_TO_BLACK,
    UTIL_FADE_FROM_WHITE,
    UTIL_FADE_TO_WHITE
};

#define UTIL_TASK_PRIORITY_MAX 0xff
#define UTIL_TASK_PRIORITY_UI 120
#define UTIL_TASK_PRIORITY_VRAM 200

typedef struct UtilPoint {
    u16 x;
    u16 y;
} UtilPoint;

typedef struct UtilRect {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
} UtilRect;

// Ring buffer of pointers
typedef struct UtilDeque {
    u16 size;
    u8 first;
    u8 end;
    void *items[1];
} UtilDeque; // size: 0x8

typedef struct UtilListNode {
    struct UtilListNode *prev;
    struct UtilListNode *next;
} UtilListNode; // size: 0x8

typedef struct UtilList {
    UtilListNode head;
    UtilListNode tail;
} UtilList; // size: 0x10

typedef struct UtilTask UtilTask;
typedef void (*UtilTaskFunc)(UtilTask *task, void *arg);

struct UtilTask {
    UtilListNode node;
    UtilTaskFunc func;
    void *arg;
    u8 priority;
    u8 freeArg;
}; // size: 0x14

// Sprites that are next to each other in the OAM
typedef struct UtilCell {
    UtilListNode node;
    GXOamAttr *oam;
    u8 count;
} UtilCell; // size: 0x10

// Part of the VRAM for sprites
typedef struct UtilObjVram {
    UtilListNode node;
    u16 offset;
    u16 size;
} UtilObjVram; // size: 0xc

typedef struct UtilCanvas {
    NNSG2dCharCanvas canvas;
    NNSG2dTextCanvas text;
    union {
        UtilObjVram *vram;
        void *buffer;
    };
    union {
        struct {
            u16 offset;
            u8 width;
            u8 height;
        };
        UtilTask *task;
    };
} UtilCanvas; // size: 0x30

typedef struct UtilMessage UtilMessage;

typedef void (*UtilLoadFunc)(const void *src, u32 offset, u32 size);
typedef void (*UtilSceneFunc)(void);

extern UtilMessage *gUtilMessages;

typedef void (*UtilMoveCallback)(int event);

typedef struct UtilMoveConfig {
    const char *child;
    const u16 *title;
    const u16 *description;
    const char *icon;
    const char *palette;
    u32 ggid;
    u8 language;
} UtilMoveConfig; // size: 0x1c

typedef void *(*UtilAllocFunc)(u32 size);
typedef void (*UtilFreeFunc)(void *memory);

typedef struct UtilRakuStatus {
    int state;
    int remaining;
    int result;
} UtilRakuStatus; // size: 0xc

// The first 0xf0 bytes of a backup page, including the editable WEP format.
typedef struct UtilProfile {
    u8 unk_00[0x40];
    u8 ssid[32];
    u8 aossSsid[32];
    u8 wepKey[4][16];
    u8 address[4];
    u8 router[4];
    u8 dns1[4];
    u8 dns2[4];
    u8 netmaskBits;
    u8 aossWepKey[4][5];
    u8 unk_e5;
    u8 wepMode : 2;
    u8 wepAscii : 6;
    u8 state;
    u8 unk_e8[7];
    u8 connected;
} UtilProfile; // size: 0xf0

typedef union UtilPage {
    DWCBackupPage backup;
    UtilProfile profile;
} UtilPage; // size: 0x100

typedef struct UtilSetting {
    UtilProfile profile;
    u8 netmask[4];
    u8 slot;
    u8 autoIp;
    u8 autoDns;
} UtilSetting;

typedef struct UtilRakuConfig {
    u8 ssid[32];
    int wepMode;
    int keyIndex;
    u8 keys[4][32];
    u8 passphrase[64];
} UtilRakuConfig; // size: 0xe8

typedef struct UtilAossConfig {
    u8 keys40[4][6];
    u8 ssid40[33];
    u8 keys104[4][14];
    u8 ssid104[33];
    u8 key_92[64];
    u8 ssid_d2[33];
    u8 key_f3[64];
    u8 ssid_133[33];
} UtilAossConfig;

typedef struct UtilAossName {
    u8 type;
    u8 unk_01;
    u16 length;
    u8 name[256];
} UtilAossName; // size: 0x104

typedef struct UtilAossWork {
    u16 profileMask;
    UtilAossName name;
    s16 options[5];
    u8 mac[6];
    u8 status;
    UtilAossConfig config;
    u8 padding_26b;
} UtilAossWork; // size: 0x26c

#define UTIL_AP_MAX 20

typedef struct UtilAccessPoint {
    u8 ssid[WM_SIZE_SSID];
    u8 bssid[WM_SIZE_BSSID];
    u16 linkLevel;
    u8 security;
} UtilAccessPoint; // size: 0x2a

typedef struct UtilTextBox {
    u16 x, y;
    u16 width, height;
} UtilTextBox;

typedef struct UtilMoveChild {
    MBUserInfo user;
    u8 mac[WM_SIZE_MACADDR];
    u16 aid;
} UtilMoveChild; // size: 0x1e

typedef struct UtilMoveWireless UtilMoveWireless;
typedef struct UtilMoveParent UtilMoveParent;

enum {
    DWCi_MOV_MBP_STATE_STOP, DWCi_MOV_MBP_STATE_IDLE, DWCi_MOV_MBP_STATE_ENTRY,
    DWCi_MOV_MBP_STATE_DATASENDING, DWCi_MOV_MBP_STATE_REBOOTING, DWCi_MOV_MBP_STATE_COMPLETE,
    DWCi_MOV_MBP_STATE_CANCEL, DWCi_MOV_MBP_STATE_ERROR
};

typedef BOOL (*UtilMoveAccept)(const WMStartParentCallback *child);

enum {
    DWCi_MOV_WH_SYSSTATE_STOP, DWCi_MOV_WH_SYSSTATE_IDLE, DWCi_MOV_WH_SYSSTATE_SCANNING,
    DWCi_MOV_WH_SYSSTATE_BUSY, DWCi_MOV_WH_SYSSTATE_CONNECTED, DWCi_MOV_WH_SYSSTATE_DATASHARING,
    DWCi_MOV_WH_SYSSTATE_KEYSHARING, DWCi_MOV_WH_SYSSTATE_MEASURECHANNEL,
    DWCi_MOV_WH_SYSSTATE_CONNECT_FAIL, DWCi_MOV_WH_SYSSTATE_ERROR
};

struct UtilMoveWireless {
    WMParentParam parent;
    int state;
    int mode;
    int unk_48;
    UtilMoveAccept accept;
    u16 aid;
    u16 connected;
    int error;
    u32 random;
    u16 channel;
    u16 minBusy;
    u16 candidates;
    u8 pad_62[0x1e];
    u8 system[WM_SYSTEM_BUF_SIZE];
    u16 send[0xe0 / 2];
    u16 receive[0x240 / 2];
    int sendSize;
    int receiveSize;
    u8 unk_12a8[0x100];
    void *unk_13a8;
    u16 (*keyHandler)(u16 *key, WMParentParam *param);
    void *unk_13b0;
    u8 pad_13b4[12];
    u16 key[16];
    WMDataSharingInfo sharing;
    WMDataSet data;
    WMKeySetBuf keys;
}; // size: 0x2620

typedef struct UtilMoveParentStatus {
    u16 state;
    u16 connected;
    u16 requested;
    u16 waiting;
    u16 sending;
    u16 sent;
    u16 booted;
} UtilMoveParentStatus;

struct UtilMoveParent {
    UtilMoveParentStatus status;
    UtilMoveChild children[1];
    u8 segmentBuffer[MB_SEGMENT_BUFFER_MIN];
    u8 padding_1002c[0x14];
    u8 workBuffer[0xb100];
    void *work;
    void *segment;
    u8 padding_1b148[0x18];
    UtilMoveWireless wireless;
}; // size: 0x1d780


typedef struct UtilMovePacket {
    u16 command;
    u16 index;
    u8 data[64];
} UtilMovePacket; // size: 0x44

typedef struct UtilMoveTransfer {
    u16 send[0x100 / sizeof(u16)];
    union {
        u8 receive[0x100];
        UtilMovePacket packets[2];
    };
    u16 index;
    u16 command;
    u32 timeout;
    BOOL received[WM_NUM_MAX_CHILD + 1];
    u8 unk_248[0x400];
    u16 tgid;
    u16 channel;
    DWCBackupPage backup[DWC_BACKUP_PAGE_MAX];
    u8 unk_a4c[4];
    u8 firstBlock[64];
    u8 state;
    u8 previous;
    u8 language;
    u8 ready;
    u32 acknowledgements;
    u32 entryFrames;
    u32 endFrames;
    const UtilMoveChild *child[1];
    UtilPage *pages;
    u8 unk_aa8[4];
    u8 pending;
    UtilMovePacket *out;
    MBGameRegistry registry;
    u8 padding_af0[0x10];
    UtilMoveParent parent;
} UtilMoveTransfer; // size: 0x1e280

typedef void (*UtilApCallback)(int event, void *arg);

typedef struct UtilAossNetwork {
    int length;
    u8 ssid[WM_SIZE_SSID];
    int channel;
    u8 unk_28[8];
    u8 bssid[WM_SIZE_BSSID];
    int rateCount;
    u8 rates[16];
    int beaconPeriod;
    int type;
} UtilAossNetwork; // size: 0x54

typedef struct UtilAossList {
    int count;
    UtilAossNetwork networks[1];
} UtilAossList;

typedef struct UtilAossTarget {
    int length;
    u8 ssid[WM_SIZE_SSID];
    int auth;
    int keyLength;
    u8 key[16];
} UtilAossTarget;

typedef struct UtilAossResult {
    BOOL connected;
    UtilAossNetwork network;
} UtilAossResult; // size: 0x58

extern UtilAllocFunc gUtilAossAlloc;
extern UtilFreeFunc gUtilAossFree;

// anime.c
void func_ov062_0217f4f4(int type);
void func_ov062_0217f5c4(void);

// aoss.c
int func_ov062_02178ea4(UtilAossWork *work);

// aosslink.c
int func_ov062_0217b1b8(UtilAllocFunc alloc, UtilFreeFunc free);
int func_ov062_0217b27c(void);
int func_ov062_0217b314(void);
int func_ov062_0217b34c(UtilAossList **output);
int func_ov062_0217b4c4(const UtilAossTarget *target, UtilAossResult *output);
void func_ov062_0217b694(u32 ms);
int func_ov062_0217b69c(int status);

// apc.c
int func_ov062_0217b9d0(WMBssDesc *list, int capacity);
BOOL func_ov062_0217ba14(const u8 *bssid, const u8 *ssid, int length, u32 options);
BOOL func_ov062_0217bb04(void);
BOOL func_ov062_0217bb40(void);
BOOL func_ov062_0217bb78(void);
BOOL func_ov062_0217bbd0(const WMBssDesc *target, const void *wep, u32 options);
BOOL func_ov062_0217bc54(UtilApCallback callback, void *buffer, u32 size);

// archive.c
void func_ov062_02197cec(void);
void func_ov062_02197e9c(void);
void *func_ov062_02197fe4(const char *path, u32 *size, int align);
void func_ov062_021980d8(void *data);

// atermset.c
int func_ov062_0217f310(int priority, int capacity, void (*callback)(const UtilRakuStatus *),
                       UtilAllocFunc alloc, UtilFreeFunc free, u32 stackSize);
int func_ov062_0217f3f8(void);
int func_ov062_0217f4c4(UtilRakuConfig *config);

// button.c
void func_ov062_0217f6cc(int type);
void func_ov062_0217f7c4(void);
int func_ov062_0217f7f4(void);
void func_ov062_0217f808(int selection);
void func_ov062_0217f828(int selection);
BOOL func_ov062_0217f83c(void);
void func_ov062_0217f868(void);
void func_ov062_0217f880(void);

// cell.c
void func_ov062_02198164(void);
void func_ov062_02198238(void);
UtilCell *func_ov062_0219828c(int screen, int count, BOOL front);
void func_ov062_021983e8(UtilCell *cell);
GXOamAttr *func_ov062_02198468(UtilCell *cell, int index);
int func_ov062_02198474(UtilCell *cell);
void func_ov062_0219847c(UtilCell *cell, int index, GXOamEffect effect, int rsParam);
void func_ov062_02198520(UtilCell *cell, int index, GXOamMode mode, int cParam);
void func_ov062_021985a0(UtilCell *cell, int index, int x, int y);
void func_ov062_02198690(UtilCell *cell, int index, int priority);
void func_ov062_021986f0(UtilCell *cell, int index, int *x, int *y);

// cellinfo.c
void func_ov062_02198720(int screen, const char *path);
void func_ov062_02198750(int screen);
void func_ov062_02198778(int screen, int index, GXOamAttr *oam);
GXOamAttr *func_ov062_0219880c(int screen, int index);
UtilCell *func_ov062_02198838(int screen, int index, BOOL front);

// comment.c
void func_ov062_0217fd40(void);
BOOL func_ov062_0217fd54(int id, int index, int digit);
BOOL func_ov062_0217fe28(void);

// common.c
const char *func_ov062_0217fe60(const char *path);
void func_ov062_0217fec0(const char *path, UtilLoadFunc load);
void func_ov062_0217ff00(int step);
void func_ov062_0217ff50(int type);
void func_ov062_0217ff88(int id);
void func_ov062_0217fffc(const u16 *caption, int id);
u32 func_ov062_021800b8(void);

// deque.c
UtilDeque *func_ov062_02198880(int count);
UtilDeque *func_ov062_021988b4(int count, void *items, int itemSize);
void func_ov062_021988f4(UtilDeque *deque);
void func_ov062_02198910(UtilDeque *deque, void *item);
void *func_ov062_02198968(UtilDeque *deque);

// dwc_mov_mbp.c
void func_ov062_0219505c(UtilMoveParent *work);
void func_ov062_0219509c(u32 ggid, u32 tgid);
void func_ov062_021951bc(const MBGameRegistry *registry, int channel);
void func_ov062_02195528(void);
BOOL func_ov062_02195608(void);
void func_ov062_02195670(void);
void func_ov062_02195768(void);
int func_ov062_02195ae4(void);
u16 func_ov062_02195af8(int index);
const UtilMoveChild *func_ov062_02195c18(u16 aid);
u16 func_ov062_02195c4c(const u8 *mac);

// dwc_mov_wh.c
void func_ov062_02195cf4(UtilMoveWireless *work);
void func_ov062_02196588(u32 ggid);
u16 func_ov062_0219659c(void);
int func_ov062_021965b0(void);
BOOL func_ov062_021965c4(void);
u16 func_ov062_02196830(void);
BOOL func_ov062_02196990(void);
BOOL func_ov062_02196ac4(int mode, u16 tgid, u16 channel);
void func_ov062_02196c3c(UtilMoveAccept accept);
u16 *func_ov062_02196c50(u16 aid);
BOOL func_ov062_02196c78(const u16 *data);
void func_ov062_02196d20(void);
void func_ov062_02196d3c(void);
BOOL func_ov062_02196e44(void);

// dwc_moveid.c
void func_ov062_02196e94(UtilMoveTransfer *work, const UtilMoveConfig *config);
BOOL func_ov062_02196f84(void);
BOOL func_ov062_021970e0(void);
BOOL func_ov062_02197128(void);
void func_ov062_0219715c(void);
void func_ov062_021974e0(u8 *state, u8 *changed);
const MBUserInfo *func_ov062_02197524(void);

// effect.c
void func_ov062_021989c0(void);
void func_ov062_02198a08(void);
u8 func_ov062_02198a1c(int screen);
BOOL func_ov062_02198a40(int type, int screen, int planes, int duration);
BOOL func_ov062_02198c40(int duration);

// focus.c
void func_ov062_021800d0(void);
void func_ov062_021800f0(void);
void func_ov062_02180108(int type, int left, int right, int y);
void func_ov062_021801c4(int left, int right, int top, int bottom);
void func_ov062_021802b4(void);

// font.c
void func_ov062_02198cd0(void);
void func_ov062_02198dd4(void);
UtilCanvas *func_ov062_02198e20(int screen, int width, int height, BOOL front, int *objCount, int font);
void func_ov062_02198efc(UtilCanvas *canvas);
UtilCanvas *func_ov062_02198f28(int screen, int font);
void func_ov062_02199128(UtilCanvas *canvas);
void func_ov062_0219918c(int screen);
void func_ov062_021991b0(UtilCanvas *canvas, int x, int y, int color, u32 flags, const u16 *text);
void func_ov062_02199260(UtilCanvas *canvas, int x, int y, int color, u16 c, int font);
void func_ov062_0219929c(UtilCanvas *canvas, int x, int y, int color, int width, const u16 *text, int font);
void func_ov062_02199348(UtilCanvas *canvas, int x, int y, int width, int height, int color, u32 flags,
                         const u16 *text);
void func_ov062_02199408(UtilCanvas *canvas, int color);
void func_ov062_0219941c(UtilCanvas *canvas, int x, int y, UtilCell *cell, int priority);
void func_ov062_021994b4(UtilCanvas *canvas);

// foundation.c
extern const UtilRect gUtilScreenRect;

void func_ov062_021994d8(u16 x, u16 y, UtilPoint *point);
void func_ov062_021994e4(int left, int top, int right, int bottom, UtilRect *rect);
void func_ov062_021994fc(const UtilPoint *position, const UtilPoint *size, UtilRect *rect);

// graphics.c
void func_ov062_02199530(int screen, int planes);
void func_ov062_02199584(int screen, int planes);
void func_ov062_021995e0(int screen, int window, const UtilRect *rect);
void func_ov062_021996f8(int screen, int window, int planes, BOOL effect);

// headline.c
void func_ov062_021802f4(void);
void func_ov062_0218036c(void);
void func_ov062_02180380(int index);
void func_ov062_021803dc(void);
void func_ov062_021803f4(void);

// heap_dwcutil.c
void func_ov062_02199864(void *work);
void func_ov062_021998a4(void);
void *func_ov062_021998c8(u32 size, int align);
void *func_ov062_02199914(u32 size, int align);
void func_ov062_02199938(void *pointer);
void func_ov062_0219997c(void *memory);

// icon.c
void func_ov062_0218044c(int type);
void func_ov062_02180504(void);

// input.c
void func_ov062_021999b8(void);
void func_ov062_02199a34(void);
void func_ov062_02199a6c(void);
BOOL func_ov062_02199d1c(int buttons);
BOOL func_ov062_02199d5c(int buttons);
BOOL func_ov062_02199d9c(int buttons);
BOOL func_ov062_02199ddc(const UtilRect *rect);
BOOL func_ov062_02199e64(const UtilRect *rect);
BOOL func_ov062_02199eec(const UtilRect *rect);
BOOL func_ov062_02199f74(const UtilRect *rect);
BOOL func_ov062_02199ffc(const UtilPoint *box);
BOOL func_ov062_0219a064(UtilPoint *point);
void func_ov062_0219a0cc(void);

// interrupt.c
void func_ov062_0219a148(void);
void func_ov062_0219a1bc(void);

// keyboard.c
void func_ov062_021805f0(void);
void func_ov062_02180954(void);
int func_ov062_02180988(void);
void func_ov062_0218099c(BOOL enabled);
void func_ov062_021809b0(BOOL enabled);
BOOL func_ov062_021809c4(void);

// keyboard10.c
void func_ov062_0218229c(void);
void func_ov062_021825d8(void);
int func_ov062_0218260c(void);
void func_ov062_02182620(BOOL enabled);
void func_ov062_02182634(BOOL enabled);
void func_ov062_02182648(BOOL enabled);
BOOL func_ov062_0218265c(void);

// libaoss.c
void func_ov062_021837f0(void);
void func_ov062_02183900(BOOL save);
int func_ov062_02183950(void);

// list_dwcutil.c
UtilList *func_ov062_0219a220(void);
void func_ov062_0219a24c(UtilList *list);
void func_ov062_0219a268(void *node);
void func_ov062_0219a2a0(void *next, void *node);
void func_ov062_0219a2d0(UtilList *list, void *node);
void func_ov062_0219a2e0(UtilList *list, void *node);

// main_dwcutil.c
int func_ov062_021839cc(void *work, int language, int param);
void func_ov062_02183e88(UtilSceneFunc scene);
void func_ov062_02183e98(int step, int buttons);
void func_ov062_02183eac(int *step, int *buttons);
void func_ov062_02183ed4(int arg0, int arg1);
void func_ov062_02183ee8(int *arg0, int *arg1);
u8 func_ov062_02183f10(void);
u32 func_ov062_02183f20(void);
BOOL func_ov062_02183f38(u32 flags);
void func_ov062_02183f54(void);
u8 func_ov062_02183f68(void);

// message.c
void func_ov062_02183fa8(void);
void func_ov062_02183fe4(void);
UtilMessage *func_ov062_02183ff8(const char *path);
void func_ov062_02184050(UtilMessage *message);
u16 *func_ov062_0218407c(UtilMessage *message, int id);
u16 *func_ov062_02184094(UtilMessage *message, int id, int index, int digit);

// move.c
void func_ov062_021840c0(UtilMoveCallback callback);
void func_ov062_021841ac(void);
BOOL func_ov062_02184208(void);
void func_ov062_02184224(UtilMoveCallback callback);
void func_ov062_0218423c(void);
const MBUserInfo *func_ov062_02184248(void);

// obj.c
void func_ov062_0219a2f0(void);
void func_ov062_0219a3d4(void);
GXOamAttr *func_ov062_0219a400(int screen);
void func_ov062_0219a420(GXOamAttr *oam);
GXOamAttr *func_ov062_0219a46c(int screen, int index);

// objvram.c
void func_ov062_0219a484(void);
UtilObjVram *func_ov062_0219a544(int screen, int count, BOOL front, int *offset);
void func_ov062_0219a6bc(UtilObjVram *vram);

// rakuraku.c
void func_ov062_02184500(void);
void func_ov062_0218456c(void);
int func_ov062_02184590(void);
void func_ov062_0218464c(void);

// sceneend.c
void func_ov062_021846ac(void);

// sceneinit.c
void func_ov062_0218475c(void);

// scenemenu.c
void func_ov062_021849ec(void);

// sceneopterase.c
void func_ov062_02184f64(void);

// sceneopterase1.c
void func_ov062_02185348(void);

// sceneoptinfo.c
void func_ov062_02185574(void);

// sceneoptmenu.c
void func_ov062_02185a24(void);

// sceneoptmovcomm.c
void func_ov062_0218613c(void);

// sceneoptmovcomplete.c
void func_ov062_021863b4(void);

// sceneoptmovconfirm.c
void func_ov062_021867f0(void);

// sceneoptmovdisconnect.c
void func_ov062_02186b3c(void);

// sceneoptmovfailure.c
void func_ov062_02186d24(void);

// sceneoptmovuser.c
void func_ov062_0218708c(void);

// sceneoptmovwait.c
void func_ov062_02187484(void);

// scenesetaossbutton.c
void func_ov062_0218787c(void);

// scenesetaosscomplete.c
void func_ov062_02187e18(void);

// scenesetaplist.c
void func_ov062_0218800c(void);

// scenesetedit32.c
void func_ov062_021895a8(void);

// sceneseteditaddress.c
void func_ov062_0218a0e8(void);

// sceneseterror.c
void func_ov062_0218adb0(void);
void func_ov062_0218b3dc(int error);

// scenesetlist.c
void func_ov062_0218d8b8(BOOL manual);
void func_ov062_0218b3ec(void);

// scenesetlistsave.c
void func_ov062_0218d8c8(void);

// scenesetrakubutton.c
void func_ov062_0218db08(void);

// scenesetrakucomplete.c
void func_ov062_0218e350(void);

// scenesetrakuready.c
void func_ov062_0218e578(void);

// scenesetsearch.c
void func_ov062_0218e9ec(void);

// scenesetselectap.c
void func_ov062_0218eed0(void);

// scenesetselectway.c
void func_ov062_0218fc10(void);

// scenesettest.c
void func_ov062_021903c8(void);

// scenesettestcomplete.c
void func_ov062_02190814(void);

// scenesettestconfirm.c
void func_ov062_02190a88(void);

// scenesetusbcomplete.c
void func_ov062_02190cdc(void);

// scenesetusbready.c
void func_ov062_02190ee8(void);

// screen.c
void func_ov062_02191870(const void *map);
void func_ov062_021918d0(void);
void func_ov062_021918fc(void);
void func_ov062_02191914(const u16 *src, int offset, int width, int height);
void func_ov062_021919c0(const void *palette, int src, int dest);
void func_ov062_02191a28(const void *palette);

// scrollbar.c
void func_ov062_02191a84(int type, int height, u16 x, u16 y, int offset);
void func_ov062_02191b5c(void);
int func_ov062_02191b98(void);
int func_ov062_02191bac(void);
void func_ov062_02191bc0(int offset);
void func_ov062_02191bcc(void);
void func_ov062_02191be4(void);

// search_dwcutil.c
void func_ov062_02192148(void);
void func_ov062_0219217c(void);
BOOL func_ov062_021921b0(void);
BOOL func_ov062_021922b0(void);
int func_ov062_0219234c(UtilAccessPoint **list);

// setting.c
void func_ov062_021925e0(void);
void func_ov062_02192624(void);
UtilSetting *func_ov062_02192638(void);
void func_ov062_0219264c(BOOL enabled);
void func_ov062_02192660(BOOL enabled);
void func_ov062_02192674(const u8 *ssid);
void func_ov062_021926a4(const u8 *key);
void func_ov062_0219283c(const u8 *text);
void func_ov062_02192858(const u8 *text);
void func_ov062_02192874(const u8 *text);
void func_ov062_02192894(const u8 *text);
void func_ov062_021928b4(const u8 *text);
void func_ov062_021928d4(u8 *ssid);
void func_ov062_021928f8(u8 *text);
void func_ov062_02192938(u8 *text);
void func_ov062_02192978(u8 *text);
void func_ov062_021929bc(u8 *text);
void func_ov062_02192a00(u8 *text);
u8 func_ov062_02192a44(int slot);
void func_ov062_02192a5c(int slot);
void func_ov062_02192b3c(void);
void func_ov062_02192c18(const UtilRakuConfig *config);
void func_ov062_02192d2c(const UtilAossConfig *config);
UtilPage *func_ov062_02192e3c(void);
void func_ov062_02192e4c(int slot);
void func_ov062_02192e88(void);
void func_ov062_021930a0(const u8 *text, u8 *address);

// sound.c
void func_ov062_02193144(void);
void func_ov062_02193214(void);
void func_ov062_02193240(int seq);
void func_ov062_02193264(int volume);
void func_ov062_02193284(u16 tracks, int pitch);
void func_ov062_021932a8(void);

// step.c
void func_ov062_021932d4(int step);
void func_ov062_02193828(void);
void func_ov062_02193868(int step);
BOOL func_ov062_02193930(void);
BOOL func_ov062_02193d50(void);
void func_ov062_02193d7c(int step);

// str.c
int func_ov062_0219a6fc(const u8 *str, int max);
int func_ov062_0219a728(u16 *dest, const u8 *src, int size);

// sub.c
void func_ov062_0219a770(void);
void func_ov062_0219a824(void);
void func_ov062_0219a998(void);
void func_ov062_0219a9c4(void);

// task.c
void func_ov062_0219a9d4(void);
void func_ov062_0219aae8(void);
void func_ov062_0219ab30(int list);
UtilTask *func_ov062_0219abe0(int list, UtilTaskFunc func, void *arg, u8 priority);
UtilTask *func_ov062_0219abf4(int list, UtilTaskFunc func, void *arg, u8 priority, u8 freeArg);
void func_ov062_0219ac80(UtilTask *task, UtilTaskFunc func);
void func_ov062_0219ac88(int list, UtilTask *task);
void func_ov062_0219aca8(int list, UtilTask *task);
void func_ov062_0219acb4(int list, UtilTask *task);
void func_ov062_0219acf8(int list, BOOL enabled);

// unk_0218df00.c
void func_ov062_0218df20(void);

// unk_02191274.c
void func_ov062_02191294(void);

// usbap.c
BOOL func_ov062_02193e10(void (*callback)(int event));
BOOL func_ov062_02193fc8(void);
void func_ov062_021940ac(void (*callback)(int event));

// window.c
void func_ov062_021944f4(int message, int type, u8 dim, int index, int digit);
void func_ov062_02194820(void);
int func_ov062_02194864(void);
BOOL func_ov062_02194878(void);

#ifdef __cplusplus
}
#endif

#endif
