// MATCH func_02057370 main:02057370
// MATCH func_020573b8 main:020573b8
// MATCH func_0207fe84 main:0207fe84
// MATCH func_020a59f8 main:020a59f8
// MATCH func_020a5980 main:020a5980
// MATCH func_02043bf8 main:02043bf8
// MATCH func_020329ec main:020329ec
#include "types.h"
extern "C" {
struct C573 {
    char pad[0x39c];
    int state;
    char pad2[0x6c];
    u32 f0 : 11;
    u32 flag : 1;
};
int func_02057370(C573 *o) {
    switch (o->state) {
        case 0:
        case 3:
            return 1;
        case 1:
        case 2:
            if (o->flag) {
                return 2;
            }
            return 1;
    }
    return 0xff;
}
int func_020573b8(C573 *o) {
    switch (o->state) {
        case 0:
        case 2:
        case 3:
            return 0;
        case 1:
            return 0;
    }
    return 0xff;
}
struct Ev {
    u16 a, b, c;
};
void *func_0207ee3c();
void func_020a48ac(void *, int);
void func_020a49f8(void *, int);
void func_0207fe84(Ev *e) {
    if (e->b != 0) {
        return;
    }
    switch (e->c) {
        case 10:
            func_020a48ac(func_0207ee3c(), 9);
            func_020a49f8(func_0207ee3c(), 0x20);
            break;
        case 11:
            break;
        case 12:
            break;
        case 13:
            break;
    }
}
BOOL func_020a59f8(void *, int id) {
    BOOL r = 0;
    if (id / 100 * 100 == 51200) {
        r = 1;
    }
    return r;
}
BOOL func_020a5980(void *, int id) {
    BOOL r = 0;
    int k  = id / 1000 * 1000;
    if (id == 0x4e85) {
        return 1;
    }
    if (k == 0x59d8) {
        r = 1;
    }
    return r;
}
extern const fx16 data_020ae27c[];
struct Cam {
    char pad[0x150];
    fx32 val;
    char pad2[4];
    u16 fovy;
};
static inline fx16 FX_SinIdx(int idx) {
    return data_020ae27c[(idx >> 4) * 2];
}
static inline fx16 FX_CosIdx(int idx) {
    return data_020ae27c[(idx >> 4) * 2 + 1];
}
void func_02043bf8(Cam *o, u32 a) {
    if (o->fovy == a) {
        return;
    }
    o->fovy = a;
    o->val  = (s64) FX_CosIdx(a >> 1) * 0x600 / FX_SinIdx(a >> 1);
}
void func_020049e8();
void func_0202f4e4();
void func_020329ec() {
    func_020049e8();
    func_0202f4e4();
    *(volatile u32 *) 0x4000600 = *(volatile u32 *) 0x4000600 & ~0xc0000000 | 0x80000000;
}
}
