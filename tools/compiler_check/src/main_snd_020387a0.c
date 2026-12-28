// MATCH func_020387a0 main:020387a0
// MATCH func_02038800 main:02038800
// MATCH func_02038628 main:02038628
// Static state object used through a pointer: matches builds 114-137 only. Probably NitroSystem sound code (library), so not
// evidence for the game compiler.
#include "types.h"
typedef struct {
    int active, playing, x8;
    void *bufL, *bufR;
    u32 size;
    int x18, x1c, x20;
    u32 chMask, capMask;
    int alarm;
    int x30, x34, x38;
    int fade[4];
    int hasFade, vol;
} Stream;
void func_0200a7b4(u32, u32, u32, u32);
void func_0200a78c(u32, u32, u32, u32);
u32 func_0200afd4(void);
int func_0200adac(u32);
void func_0200af68(u32);
void func_0200969c(u32, void *, u32);
void func_02007b48(void *, u32);
void func_0200a898(u32, int, int);
void func_0203b950(void *);
int func_0203b968(void *);
int func_0203b91c(void *);
void func_020386b0(void);
static int sPre[0x12];
static Stream sStrm;
int *use_pre(void) {
    return sPre;
}
#define ALARM_MASK(n) ((n) >= 0 ? 1 << (n) : 0)
void func_020387a0(void) {
    Stream *s = &sStrm;
    u32 tag;
    if (!s->active) {
        return;
    }
    func_0200a7b4(s->chMask, s->capMask, ALARM_MASK(s->alarm), 0);
    tag = func_0200afd4();
    func_0200adac(1);
    func_0200af68(tag);
}
void func_02038800(void) {
    Stream *s = &sStrm;
    if (!s->active) {
        return;
    }
    s->x1c = 0;
    func_0200969c(0, s->bufL, s->size);
    func_0200969c(0, s->bufR, s->size);
    func_02007b48(s->bufL, s->size);
    func_02007b48(s->bufR, s->size);
    func_0200a78c(s->chMask, s->capMask, ALARM_MASK(s->alarm), 0);
}
void func_02038628(void) {
    Stream *s = &sStrm;
    int v;
    if (!s->active) {
        return;
    }
    if (s->playing) {
        return;
    }
    func_0203b950(s->fade);
    if (s->hasFade && func_0203b968(s->fade)) {
        func_020386b0();
        return;
    }
    v = func_0203b91c(s->fade) >> 8;
    if (v == s->vol) {
        return;
    }
    func_0200a898(s->chMask, v, 0);
    s->vol = v;
}
