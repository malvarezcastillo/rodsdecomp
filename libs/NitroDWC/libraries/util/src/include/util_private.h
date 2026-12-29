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

// Pointers in a circular array, which are added and removed at the same end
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
    u8 configured; // One bit for each slot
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
void UtilAnime_Create(int type);
void UtilAnime_Delete(void);

// aoss.c
int UtilAoss_Run(UtilAossWork *work);

// aosslink.c
int UtilAossLink_Init(UtilAllocFunc alloc, UtilFreeFunc free);
int UtilAossLink_Destroy(void);
int UtilAossLink_Disconnect(void);
int UtilAossLink_Scan(UtilAossList **output);
int UtilAossLink_Connect(const UtilAossTarget *target, UtilAossResult *output);
void UtilAossLink_Sleep(u32 ms);
int UtilAossLink_NotifyStatus(int status);

// apc.c
int UtilApc_GetApList(WMBssDesc *list, int capacity);
BOOL UtilApc_StartSearch(const u8 *bssid, const u8 *ssid, int length, u32 options);
BOOL UtilApc_StopSearch(void);
BOOL UtilApc_Disconnect(void);
BOOL UtilApc_Destroy(void);
BOOL UtilApc_Connect(const WMBssDesc *target, const void *wep, u32 options);
BOOL UtilApc_Init(UtilApCallback callback, void *buffer, u32 size);

// archive.c
void UtilArchive_Init(void);
void UtilArchive_Destroy(void);
void *UtilArchive_LoadFile(const char *path, u32 *size, int align);
void UtilArchive_UnloadFile(void *data);

// atermset.c
int UtilAterm_Init(int priority, int capacity, void (*callback)(const UtilRakuStatus *), UtilAllocFunc alloc,
                   UtilFreeFunc free, u32 stackSize);
int UtilAterm_Destroy(void);
int UtilAterm_GetResult(UtilRakuConfig *config);

// button.c
void UtilButton_Open(int type);
void UtilButton_Close(void);
int UtilButton_GetSelection(void);
void UtilButton_SelectIfNone(int selection);
void UtilButton_SetSelection(int selection);
BOOL UtilButton_IsNotClosing(void);
void UtilButton_Enable(void);
void UtilButton_Disable(void);

// cell.c
void UtilCell_Init(void);
void UtilCell_Destroy(void);
UtilCell *UtilCell_Create(int screen, int count, BOOL front);
void UtilCell_Delete(UtilCell *cell);
GXOamAttr *UtilCell_GetOam(UtilCell *cell, int index);
int UtilCell_GetCount(UtilCell *cell);
void UtilCell_SetEffect(UtilCell *cell, int index, GXOamEffect effect, int rsParam);
void UtilCell_SetMode(UtilCell *cell, int index, GXOamMode mode, int cParam);
void UtilCell_SetPosition(UtilCell *cell, int index, int x, int y);
void UtilCell_SetPriority(UtilCell *cell, int index, int priority);
void UtilCell_GetPosition(UtilCell *cell, int index, int *x, int *y);

// cellinfo.c
void UtilCellInfo_Load(int screen, const char *path);
void UtilCellInfo_Unload(int screen);
void UtilCellInfo_CopyAttributes(int screen, int index, GXOamAttr *oam);
GXOamAttr *UtilCellInfo_CreateObj(int screen, int index);
UtilCell *UtilCellInfo_CreateCell(int screen, int index, BOOL front);

// comment.c
void UtilComment_Init(void);
BOOL UtilComment_Show(int id, int index, int digit);
BOOL UtilComment_Hide(void);

// common.c
const char *UtilCommon_GetLocalizedPath(const char *path);
void UtilCommon_LoadGraphics(const char *path, UtilLoadFunc load);
void UtilCommon_ShowStep(int step);
void UtilCommon_OpenButton(int type);
void UtilCommon_DrawMessage(int id);
void UtilCommon_DrawMessageWithCaption(const u16 *caption, int id);
u32 UtilCommon_GetTextAlignment(void);

// deque.c
UtilDeque *UtilDeque_Create(int count);
UtilDeque *UtilDeque_CreateFromArray(int count, void *items, int itemSize);
void UtilDeque_Delete(UtilDeque *deque);
void UtilDeque_Push(UtilDeque *deque, void *item);
void *UtilDeque_Pop(UtilDeque *deque);

// dwc_mov_mbp.c
void DWCi_MOV_MBP_SetWork(UtilMoveParent *work);
void DWCi_MOV_MBP_Init(u32 ggid, u32 tgid);
void DWCi_MOV_MBP_Start(const MBGameRegistry *registry, int channel);
void DWCi_MOV_MBP_StartDownloadAll(void);
BOOL DWCi_MOV_MBP_IsBootableAll(void);
void DWCi_MOV_MBP_StartRebootAll(void);
void DWCi_MOV_MBP_Cancel(void);
int DWCi_MOV_MBP_GetState(void);
u16 DWCi_MOV_MBP_GetChildBitmap(int index);
const UtilMoveChild *DWCi_MOV_MBP_GetChild(u16 aid);
u16 DWCi_MOV_MBP_GetChildAid(const u8 *mac);

// dwc_mov_wh.c
void DWCi_MOV_WH_SetWork(UtilMoveWireless *work);
void DWCi_MOV_WH_SetGgid(u32 ggid);
u16 DWCi_MOV_WH_GetConnectedBitmap(void);
int DWCi_MOV_WH_GetSysState(void);
BOOL DWCi_MOV_WH_StartMeasureChannel(void);
u16 DWCi_MOV_WH_GetMeasuredChannel(void);
int DWCi_MOV_WH_Init(void);
BOOL DWCi_MOV_WH_ConnectParent(int mode, u16 tgid, u16 channel);
void DWCi_MOV_WH_SetAccept(UtilMoveAccept accept);
u16 *DWCi_MOV_WH_GetSharedData(u16 aid);
BOOL DWCi_MOV_WH_StepDataSharing(const u16 *data);
void DWCi_MOV_WH_Reset(void);
void DWCi_MOV_WH_Finalize(void);
BOOL DWCi_MOV_WH_End(void);

// dwc_moveid.c
void UtilMoveId_Init(UtilMoveTransfer *work, const UtilMoveConfig *config);
BOOL UtilMoveId_Stop(void);
BOOL UtilMoveId_Start(void);
BOOL UtilMoveId_StartDownload(void);
void UtilMoveId_Update(void);
void UtilMoveId_GetState(u8 *state, u8 *changed);
const MBUserInfo *UtilMoveId_GetChildUser(void);

// effect.c
void UtilEffect_Init(void);
void UtilEffect_Destroy(void);
u8 UtilEffect_IsActive(int screen);
BOOL UtilEffect_StartFade(int type, int screen, int planes, int duration);
BOOL UtilEffect_StartWait(int duration);

// focus.c
void UtilFocus_Init(void);
void UtilFocus_Destroy(void);
void UtilFocus_ShowSides(int type, int left, int right, int y);
void UtilFocus_ShowCorners(int left, int right, int top, int bottom);
void UtilFocus_Hide(void);

// font.c
void UtilFont_Init(void);
void UtilFont_Destroy(void);
UtilCanvas *UtilFont_CreateObjCanvas(int screen, int width, int height, BOOL front, int *objCount, int font);
void UtilFont_DeleteObjCanvas(UtilCanvas *canvas);
UtilCanvas *UtilFont_CreateBgCanvas(int screen, int font);
void UtilFont_DeleteBgCanvas(UtilCanvas *canvas);
void UtilFont_DeleteBgCanvasOfScreen(int screen);
void UtilFont_DrawText(UtilCanvas *canvas, int x, int y, int color, u32 flags, const u16 *text);
void UtilFont_DrawChar(UtilCanvas *canvas, int x, int y, int color, u16 c, int font);
void UtilFont_DrawTextFixedWidth(UtilCanvas *canvas, int x, int y, int color, int width, const u16 *text, int font);
void UtilFont_DrawTextRect(UtilCanvas *canvas, int x, int y, int width, int height, int color, u32 flags,
                           const u16 *text);
void UtilFont_ClearCanvas(UtilCanvas *canvas, int color);
void UtilFont_ArrangeCell(UtilCanvas *canvas, int x, int y, UtilCell *cell, int priority);
void UtilFont_SetCanvasDirty(UtilCanvas *canvas);

// foundation.c
extern const UtilRect gUtilScreenRect;

void UtilFoundation_SetPoint(u16 x, u16 y, UtilPoint *point);
void UtilFoundation_SetRect(int left, int top, int right, int bottom, UtilRect *rect);
void UtilFoundation_SetRectFromSize(const UtilPoint *position, const UtilPoint *size, UtilRect *rect);

// graphics.c
void UtilGraphics_ShowPlanes(int screen, int planes);
void UtilGraphics_HidePlanes(int screen, int planes);
void UtilGraphics_SetWindowPosition(int screen, int window, const UtilRect *rect);
void UtilGraphics_SetWindowPlanes(int screen, int window, int planes, BOOL effect);

// headline.c
void UtilHeadline_Init(void);
void UtilHeadline_Destroy(void);
void UtilHeadline_Load(int index);
void UtilHeadline_LoadSlotSetting(void);
void UtilHeadline_LoadSlotList(void);

// heap_dwcutil.c
void UtilHeap_Init(void *work);
void UtilHeap_Destroy(void);
void *UtilHeap_Alloc(u32 size, int align);
void *UtilHeap_AllocClear(u32 size, int align);
void UtilHeap_FreeAndClear(void *pointer);
void UtilHeap_Free(void *memory);

// icon.c
void UtilIcon_Create(int type);
void UtilIcon_Delete(void);

// input.c
void UtilInput_Init(void);
void UtilInput_Destroy(void);
void UtilInput_Update(void);
BOOL UtilInput_IsButtonPressed(int buttons);
BOOL UtilInput_IsButtonRepeated(int buttons);
BOOL UtilInput_IsButtonReleased(int buttons);
BOOL UtilInput_IsTouchHeld(const UtilRect *rect);
BOOL UtilInput_IsTouchPressed(const UtilRect *rect);
BOOL UtilInput_IsTouchRepeated(const UtilRect *rect);
BOOL UtilInput_IsTouchReleased(const UtilRect *rect);
BOOL UtilInput_IsTouchPressedInBox(const UtilPoint *box);
BOOL UtilInput_GetTouch(UtilPoint *point);
void UtilInput_UpdateLcdPower(void);

// interrupt.c
void UtilInterrupt_Init(void);
void UtilInterrupt_Destroy(void);

// keyboard.c
void UtilKeyboard_Open(void);
void UtilKeyboard_Close(void);
int UtilKeyboard_GetKey(void);
void UtilKeyboard_SetDeleteEnabled(BOOL enabled);
void UtilKeyboard_SetCharInputEnabled(BOOL enabled);
BOOL UtilKeyboard_IsOpen(void);

// keyboard10.c
void UtilKeyboard10_Open(void);
void UtilKeyboard10_Close(void);
int UtilKeyboard10_GetKey(void);
void UtilKeyboard10_SetDeleteEnabled(BOOL enabled);
void UtilKeyboard10_SetDigitInputEnabled(BOOL enabled);
void UtilKeyboard10_SetAdvanceEnabled(BOOL enabled);
BOOL UtilKeyboard10_IsOpen(void);

// libaoss.c
void UtilLibAoss_Init(void);
void UtilLibAoss_Destroy(BOOL save);
int UtilLibAoss_Run(void);

// list_dwcutil.c
UtilList *UtilList_Create(void);
void UtilList_Delete(UtilList *list);
void UtilList_Remove(void *node);
void UtilList_InsertBefore(void *next, void *node);
void UtilList_AddLast(UtilList *list, void *node);
void UtilList_AddFirst(UtilList *list, void *node);

// main_dwcutil.c
int DWC_StartUtility(void *work, int language, int param);
void UtilMain_SetScene(UtilSceneFunc scene);
void UtilMain_SetStepButtonModes(int step, int buttons);
void UtilMain_GetStepButtonModes(int *step, int *buttons);
void UtilMain_SetSceneArgs(int arg0, int arg1);
void UtilMain_GetSceneArgs(int *arg0, int *arg1);
u8 UtilMain_GetLanguage(void);
u32 UtilMain_GetMenu(void);
BOOL UtilMain_IsFlagSet(u32 flags);
void UtilMain_End(void);
u8 UtilMain_GetMoveLanguage(void);

// message.c
void UtilMessage_Init(void);
void UtilMessage_Destroy(void);
UtilMessage *UtilMessage_Load(const char *path);
void UtilMessage_Unload(UtilMessage *message);
u16 *UtilMessage_GetText(UtilMessage *message, int id);
u16 *UtilMessage_GetTextWithDigit(UtilMessage *message, int id, int index, int digit);

// move.c
void UtilMove_Start(UtilMoveCallback callback);
void UtilMove_Stop(void);
BOOL UtilMove_IsStopped(void);
void UtilMove_SetCallback(UtilMoveCallback callback);
void UtilMove_AcceptChild(void);
const MBUserInfo *UtilMove_GetChildUser(void);

// obj.c
void UtilObj_Init(void);
void UtilObj_Destroy(void);
GXOamAttr *UtilObj_AllocOam(int screen);
void UtilObj_FreeOam(GXOamAttr *oam);
GXOamAttr *UtilObj_GetOam(int screen, int index);

// objvram.c
void UtilObjVram_Init(void);
UtilObjVram *UtilObjVram_Alloc(int screen, int count, BOOL front, int *offset);
void UtilObjVram_Free(UtilObjVram *vram);

// rakuraku.c
void UtilRaku_Init(void);
void UtilRaku_Destroy(void);
int UtilRaku_GetState(void);
void UtilRaku_SaveResult(void);

// sceneend.c
void UtilSceneEnd_Start(void);

// sceneinit.c
void UtilSceneInit_Start(void);

// scenemenu.c
void UtilSceneMenu_Start(void);

// sceneopterase.c
void UtilSceneOptErase_Start(void);

// sceneopterase1.c
void UtilSceneOptErase1_Start(void);

// sceneoptinfo.c
void UtilSceneOptInfo_Start(void);

// sceneoptmenu.c
void UtilSceneOptMenu_Start(void);

// sceneoptmovcomm.c
void UtilSceneOptMovComm_Start(void);

// sceneoptmovcomplete.c
void UtilSceneOptMovComplete_Start(void);

// sceneoptmovconfirm.c
void UtilSceneOptMovConfirm_Start(void);

// sceneoptmovdisconnect.c
void UtilSceneOptMovDisconnect_Start(void);

// sceneoptmovfailure.c
void UtilSceneOptMovFailure_Start(void);

// sceneoptmovuser.c
void UtilSceneOptMovUser_Start(void);

// sceneoptmovwait.c
void UtilSceneOptMovWait_Start(void);

// scenesetaossbutton.c
void UtilSceneSetAossButton_Start(void);

// scenesetaosscomplete.c
void UtilSceneSetAossComplete_Start(void);

// scenesetaplist.c
void UtilSceneSetApList_Start(void);

// scenesetedit32.c
void UtilSceneSetEdit32_Start(void);

// sceneseteditaddress.c
void UtilSceneSetEditAddress_Start(void);

// sceneseterror.c
void UtilSceneSetError_Start(void);
void UtilSceneSetError_SetError(int error);

// scenesetlist.c
void UtilSceneSetList_SetManual(BOOL manual);
void UtilSceneSetList_Start(void);

// scenesetlistsave.c
void UtilSceneSetListSave_Start(void);

// scenesetrakubutton.c
void UtilSceneSetRakuButton_Start(void);

// scenesetrakucomplete.c
void UtilSceneSetRakuComplete_Start(void);

// scenesetrakuready.c
void UtilSceneSetRakuReady_Start(void);

// scenesetsearch.c
void UtilSceneSetSearch_Start(void);

// scenesetselectap.c
void UtilSceneSetSelectAp_Start(void);

// scenesetselectway.c
void UtilSceneSetSelectWay_Start(void);

// scenesettest.c
void UtilSceneSetTest_Start(void);

// scenesettestcomplete.c
void UtilSceneSetTestComplete_Start(void);

// scenesettestconfirm.c
void UtilSceneSetTestConfirm_Start(void);

// scenesetusbcomplete.c
void UtilSceneSetUsbComplete_Start(void);

// scenesetusbready.c
void UtilSceneSetUsbReady_Start(void);

// screen.c
void UtilScreen_Init(const void *map);
void UtilScreen_Destroy(void);
void UtilScreen_SetMapDirty(void);
void UtilScreen_CopyToMap(const u16 *src, int offset, int width, int height);
void UtilScreen_LoadPalette(const void *palette, int src, int dest);
void UtilScreen_LoadAllPalettes(const void *palette);

// scrollbar.c
void UtilScrollbar_Create(int type, int height, u16 x, u16 y, int offset);
void UtilScrollbar_Delete(void);
int UtilScrollbar_GetOffset(void);
int UtilScrollbar_GetEvent(void);
void UtilScrollbar_SetOffset(int offset);
void UtilScrollbar_Enable(void);
void UtilScrollbar_Disable(void);

// search_dwcutil.c
void UtilSearch_Init(void);
void UtilSearch_Destroy(void);
BOOL UtilSearch_Start(void);
BOOL UtilSearch_Stop(void);
int UtilSearch_GetApList(UtilAccessPoint **list);

// setting.c
void UtilSetting_Init(void);
void UtilSetting_Destroy(void);
UtilSetting *UtilSetting_GetCurrent(void);
void UtilSetting_SetAutoIp(BOOL enabled);
void UtilSetting_SetAutoDns(BOOL enabled);
void UtilSetting_SetSsid(const u8 *ssid);
void UtilSetting_SetWepKey(const u8 *key);
void UtilSetting_SetIp(const u8 *text);
void UtilSetting_SetNetmask(const u8 *text);
void UtilSetting_SetRouter(const u8 *text);
void UtilSetting_SetDns1(const u8 *text);
void UtilSetting_SetDns2(const u8 *text);
void UtilSetting_GetSsid(u8 *ssid);
void UtilSetting_GetIp(u8 *text);
void UtilSetting_GetNetmask(u8 *text);
void UtilSetting_GetRouter(u8 *text);
void UtilSetting_GetDns1(u8 *text);
void UtilSetting_GetDns2(u8 *text);
u8 UtilSetting_GetSlotState(int slot);
void UtilSetting_SelectSlot(int slot);
void UtilSetting_SaveCurrent(void);
void UtilSetting_SaveRaku(const UtilRakuConfig *config);
void UtilSetting_SaveAoss(const UtilAossConfig *config);
UtilPage *UtilSetting_GetPages(void);
void UtilSetting_EraseSlot(int slot);
void UtilSetting_EraseAll(void);
void UtilSetting_ParseAddress(const u8 *text, u8 *address);

// sound.c
void UtilSound_Init(void);
void UtilSound_Destroy(void);
void UtilSound_Play(int seq);
void UtilSound_SetVolume(int volume);
void UtilSound_SetTrackPitch(u16 tracks, int pitch);
void UtilSound_Stop(void);

// step.c
void UtilStep_Open(int step);
void UtilStep_Close(void);
void UtilStep_Change(int step);
BOOL UtilStep_IsSliding(void);
BOOL UtilStep_IsNotClosing(void);
void UtilStep_LoadMap(int step);

// str.c
int UtilStr_GetLength(const u8 *str, int max);
int UtilStr_CopyToUtf16(u16 *dest, const u8 *src, int size);

// sub.c
void UtilSub_SaveVramBanks(void);
void UtilSub_RestoreVramBanks(void);
void UtilSub_UpdateLed(void);
void UtilSub_ResetLed(void);

// task.c
void UtilTask_Init(void);
void UtilTask_Destroy(void);
void UtilTask_RunList(int list);
UtilTask *UtilTask_Add(int list, UtilTaskFunc func, void *arg, u8 priority);
UtilTask *UtilTask_AddWithFreeArg(int list, UtilTaskFunc func, void *arg, u8 priority, u8 freeArg);
void UtilTask_SetFunc(UtilTask *task, UtilTaskFunc func);
void UtilTask_RemoveLater(int list, UtilTask *task);
void UtilTask_Remove(int list, UtilTask *task);
void UtilTask_Release(int list, UtilTask *task);
void UtilTask_SetListEnabled(int list, BOOL enabled);

// unk_0218df00.c
void UtilSceneSetRakuButton2_Start(void);

// unk_02191274.c
void UtilSceneSetUsbRegistration_Start(void);

// usbap.c
BOOL UtilUsbAp_Init(void (*callback)(int event));
BOOL UtilUsbAp_Destroy(void);
void UtilUsbAp_SetCallback(void (*callback)(int event));

// window.c
void UtilWindow_Open(int message, int type, u8 dim, int index, int digit);
void UtilWindow_Close(void);
int UtilWindow_GetSelection(void);
BOOL UtilWindow_IsOpen(void);

#ifdef __cplusplus
}
#endif

#endif
