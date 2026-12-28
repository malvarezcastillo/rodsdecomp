// MATCH func_ov046_021529fc ov046:021529fc
// MATCH func_ov026_02154200 ov026:02154200
#include "types.h"
struct Scr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual BOOL v5(void *);
};
extern "C" {
u32 func_0201ef5c(const char *);
BOOL func_ov046_021529fc(char *dst, const char *from, const char *to) {
    u8 n = func_0201ef5c(from) / 3;
    for (u8 i = 0; i < n; i++) {
        const char *p = &from[i * 3];
        if (dst[0] == p[0] && dst[1] == p[1] && dst[2] == p[2]) {
            dst[0] = to[i * 3];
            dst[1] = to[i * 3 + 1];
            dst[2] = to[i * 3 + 2];
            return 1;
        }
    }
    return 0;
}
struct G {
    char pad[0xecc];
    s16 mode;
};
G *func_02060778();
struct K {
    char pad[0x16];
    s16 cnt;
};
K *func_020a3360();
struct Slot {
    u8 b[0x84];
};
char *func_020a2fb8();
void func_020a3000(char *, u32, int);
struct Sys {
    char pad[0x30];
    Scr *scr;
};
extern Sys *data_020ddb30;
struct O26 {
    char pad[0x26];
    u8 done;
    char pad2[0x11];
    u8 num;
};
void func_ov026_02154200(O26 *o) {
    int c = 0;
    if (func_02060778()->mode == 1) {
        c = func_020a3360()->cnt;
    } else {
        for (u32 i = 0; i < o->num; i++) {
            u32 k = (u32) i % 6;
            if (k == 0) {
                int m = func_02060778()->mode;
                func_020a3000(func_020a2fb8(), (u32) i / 6, m);
            }
            void *q = *(void **) (func_020a2fb8() + k * 0x84 + 0x38);
            if (q && data_020ddb30->scr->v5(q)) {
                c++;
            }
        }
    }
    if (c >= o->num) {
        o->done = 1;
    }
}
}
