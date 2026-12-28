// MATCH func_0207f014 main:0207f014
// MATCH func_0207f48c main:0207f48c
#include "types.h"
#define ALIGN32 __attribute__((aligned(32)))
typedef struct {
    u16 *info;
    u16 infoLen;
    u16 pad;
    u32 ggid;
    u16 tgid, entry, maxEntry, mb, ks, cs, period;
    u16 rsv[12];
    u16 channel, parentMax, childMax;
} ParentParam;
typedef struct {
    void *buf;
    u16 channel;
    u16 maxTime;
    u8 bssid[6];
} ScanParam;
typedef struct {
    u8 pad[0x12];
    u16 tgid;
    u8 b14;
    u8 channel;
    u16 x16;
    u16 chanMap;
    u8 b1a;
    u8 b1b[3];
    u16 cnt;
    u8 b20;
    u8 b21[0x18];
} Work;
static int data_02149580; /* small statics come first: -ipa file sorts .bss objects by size */
static ScanParam data_021495a0 ALIGN32;
static ParentParam data_021495c0 ALIGN32;
static u16 data_02149600[0x30] ALIGN32;
static u8 data_02149660[0xc0] ALIGN32;
static u8 data_02149720[0x240] ALIGN32;
u16 func_02013660(void);
void func_0207fca8(Work *, int, int);
int func_02013b84(void *, ParentParam *);
void func_0207fc70(Work *, int);
void func_0207fd58(void *);
void func_0207ffa4(void *);
void func_02009858(void *, int, int);
u16 func_020135b0(void);
u16 func_020136f0(void);
int func_02013d5c(void *, ScanParam *);
int *use_first(void) {
    return &data_02149580;
}
void func_0207f014(Work *w) {
    data_021495c0.info      = data_02149600;
    data_021495c0.infoLen   = 0x2a;
    data_021495c0.ggid      = 0x401088;
    data_021495c0.tgid      = w->tgid;
    data_021495c0.entry     = 1;
    data_021495c0.maxEntry  = 2;
    data_021495c0.mb        = 0;
    data_021495c0.ks        = 0;
    data_021495c0.cs        = 0;
    data_021495c0.period    = func_02013660();
    data_021495c0.channel   = w->channel;
    data_021495c0.parentMax = 0x1fc;
    data_021495c0.childMax  = 0xa8;
    func_0207fca8(w, 8, 1);
    switch (func_02013b84(func_0207fd58, &data_021495c0)) {
        case 2:
            return;
        case 3:
            func_0207fc70(w, 0x1d);
            func_0207fca8(w, 8, 0);
            break;
    }
}
void func_0207f48c(Work *w) {
    u8 i;
    u8 ch = 0;
    func_02009858(data_02149720, 0, 0x240);
    func_02009858(w->b1b, 0, 3);
    func_02009858(w->b21, 0, 0x18);
    w->cnt = 0;
    if (w->chanMap == 0 || w->chanMap == 0x8000) {
        w->chanMap = func_020135b0();
    }
    for (i = 0; i < 14; i++) {
        if (w->chanMap & (1 << i)) {
            ch = i + 1;
            w->chanMap &= ~(1 << i);
            break;
        }
    }
    data_021495a0.buf      = data_02149660;
    data_021495a0.channel  = ch;
    data_021495a0.maxTime  = func_020136f0();
    data_021495a0.bssid[0] = 0xff;
    data_021495a0.bssid[1] = 0xff;
    data_021495a0.bssid[2] = 0xff;
    data_021495a0.bssid[3] = 0xff;
    data_021495a0.bssid[4] = 0xff;
    data_021495a0.bssid[5] = 0xff;
    func_0207fca8(w, 0x800, 1);
    switch (func_02013d5c(func_0207ffa4, &data_021495a0)) {
        case 2:
            return;
        case 3:
            func_0207fc70(w, 0x1d);
            break;
        case 6:
            func_0207fc70(w, 0x1d);
            break;
    }
}
