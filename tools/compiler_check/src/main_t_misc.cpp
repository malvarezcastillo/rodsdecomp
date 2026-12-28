// FLAGS -thumb
// MATCH func_02057aa8 main:02057aa8
// MATCH func_02060358 main:02060358
// MATCH func_020761b0 main:020761b0
// MATCH func_02060778 main:02060778
// MATCH _ZN17cEnemy_0205e060_AD1Ev main:0205f1b8
// MATCH _ZN17cEnemy_0205e060_AD0Ev main:0205f1c4
// MATCH _ZN10Pad_845680C1Ev main:02084524
// MATCH _ZN10Pad_845680D1Ev main:02084568
// MATCH __sinit_ main:020ae23c
// SYM _ZN9PadA_4520C1Ev 02084510
// SYM _ZN9PadA_4520D1Ev 02084520
// SYM _ZN10Pad_845680C1Ev 02084524
// SYM _ZN10Pad_845680D1Ev 02084568
// SYM _ZN11BaseEnemy_xD2Ev 0205e080
// SYM _ZdlPv 0208475c
// SYM _ZnamPKciii 020847ec
// SYM _ZnwmPKcii 020847bc
// SYM __cxa_vec_ctor 02027c6c
// SYM __cxa_vec_dtor 02027dac
#include "types.h"
typedef unsigned long size_t;
void *operator new(size_t, const char *, int, int);
void *operator new[](size_t, const char *, int, int);
extern "C" {
void func_020406dc(const char *);
void func_02044cfc(void *, const char *);
void func_02057470(void *, const char *, const char *);
int func_020603cc(void *);
void *func_0206f7d0(void *, void *);
void func_020658b0(void *, int (*)(void *), int);
void func_02065a74(void *, int, const char *);
void *func_02060708(void *, void *, u32, u32);
int func_020606fc(void *);
int func_02060700(void *);
int func_02060704(void *);
extern char data_020ddb74[];
const char *func_020761a4(void *, int);
int func_0201ebd4(char *, const char *, ...);
}
struct Ptk {
    Ptk();
    ~Ptk();
    int d[5];
};
struct PtkBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void init();
};
struct PtkMgr {
    int x0;
    PtkBase base;
    char pad[0x24];
    Ptk *arr;
    char tbl[0x10];
    int names[2];
    u32 count;
};
extern "C" void func_02057aa8(PtkMgr *m) {
    func_020406dc("/partikun");
    m->base.init();
    func_02044cfc(m->tbl, "ptk_file_name.bin");
    func_02057470(m->names, "ptk_file_name.bin", "%s.ptk");
    m->arr = new(0, 0, 0) Ptk[m->count];
}
struct LuaObj {
    void *L;
    void reg(const char *name, int (*f)(void *)) {
        func_020658b0(L, f, 0);
        func_02065a74(L, -10002, name);
    }
};
extern "C" void func_02060358(LuaObj *o) {
    func_020603cc(o);
    o->L = func_0206f7d0(func_02060708, 0);
    o->reg("DPRINT", func_020606fc);
    o->reg("TraceOn", func_02060700);
    o->reg("TraceOff", func_02060704);
}
struct Lang {
    char pad[0x20];
    int id;
};
extern "C" char *func_020761b0(Lang *o, const char *name, int kind) {
    switch (kind) {
        case 0:
            func_0201ebd4(data_020ddb74, "/msg%s/%s", func_020761a4(o, o->id), name);
            break;
        case 1:
            func_0201ebd4(data_020ddb74, "/2d%s/Font/%s", func_020761a4(o, o->id), name);
            break;
    }
    return data_020ddb74;
}
struct Single_02060728 {
    Single_02060728();
    char d[0x1040];
};
extern Single_02060728 *data_020ddb1c;
extern "C" Single_02060728 *func_02060778() {
    if (!data_020ddb1c) {
        data_020ddb1c = new(0, 0, 0) Single_02060728;
    }
    return data_020ddb1c;
}
struct BaseEnemy_x {
    virtual ~BaseEnemy_x();
};
struct cEnemy_0205e060_A : BaseEnemy_x {
    virtual ~cEnemy_0205e060_A();
};
cEnemy_0205e060_A::~cEnemy_0205e060_A() {}
struct PadA_4520 {
    PadA_4520();
    ~PadA_4520();
    char d[0x1c];
};
struct PadT {
    int a, b, c;
};
struct Pad_845680 {
    u8 flag;
    PadT t[4];
    PadA_4520 h[4];
    int last;
    Pad_845680();
    ~Pad_845680();
    void term();
};
Pad_845680::Pad_845680() {
    flag = 0;
    for (int i = 0; i < 4; i++) {
        t[i].a = 0;
        t[i].b = 0;
        t[i].c = 0;
    }
    last = 0;
}
Pad_845680::~Pad_845680() {
    term();
}
Pad_845680 data_0214b474;
