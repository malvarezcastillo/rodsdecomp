// FLAGS -thumb
// MATCH func_0204b7f0 main:0204b7f0
// MATCH func_020752b4 main:020752b4
// MATCH func_020763ac main:020763ac
// MATCH func_020960b0 main:020960b0
// MATCH func_0207e630 main:0207e630
// MATCH func_0204b864 main:0204b864
#include "types.h"
struct S28 {
    int a[10];
};
struct Vec {
    union {
        struct {
            fx32 x, y, z;
        };
        fx32 v[3];
    };
};
extern "C" {
int func_0204b7dc(S28);
int func_0204b7f0(char *p) {
    return func_0204b7dc(*(S28 *) (p + 0x180));
}

Vec func_020752b4(char *p, int i) {
    return ((Vec *) (p + 0x1718))[i];
}

u16 func_020763ac(char *p) {
    int r = 0x2b;
    switch (*(s8 *) (p + 0x1d04)) {
        case 0:
            r = 0x24;
            break;
        case 1:
            r = 0x27;
        case 2:
            break;
        case 3:
            r = 0x54;
            break;
        case 4:
            r = 0x33;
            break;
    }
    return r;
}

struct O960 {
    int a, b, mode;
};
void func_02096100(O960 *);
void func_020962e0(O960 *);
void func_020964d0(O960 *);
void func_02096690(O960 *);
void func_020967cc(O960 *);
void func_02096904(O960 *);
void func_02096a50(O960 *);
void func_020960b0(O960 *o) {
    switch (o->mode) {
        case 0:
            break;
        case 1:
            func_02096100(o);
            break;
        case 2:
            func_020962e0(o);
            break;
        case 3:
            func_020964d0(o);
            break;
        case 4:
            func_02096690(o);
            break;
        case 5:
            func_020967cc(o);
            break;
        case 6:
            func_02096904(o);
            break;
        case 7:
            func_02096a50(o);
            break;
    }
}

struct T7e {
    u8 flag;
    u8 pad[7];
    u16 *tbl;
    u8 pad2[0x230];
    u32 id;
};
u16 *func_0207cec0(T7e *, u16);
int func_0207ed18(T7e *, u16);
int func_0207e630(T7e *o, int i) {
    int r  = 0;
    u16 *t = o->tbl;
    if (o->flag) {
        t = func_0207cec0(o, o->id);
    }
    switch (func_0207ed18(o, t[i])) {
        case 0x23:
            r = (t + i)[3];
            break;
        case 0x24:
            r = (t + i)[3];
            break;
        case 0x25:
            r = (t + i)[3];
            break;
        case 0x26:
            r = (t + i)[3];
            break;
        case 0x27:
            r = (t + i)[3];
            break;
        case 0x28:
            r = (t + i)[3];
            break;
        case 0x29:
            r = (t + i)[3];
            break;
    }
    return r;
}
}
struct Cyl {
    Vec pos;
    fx32 r, h;
};
struct V864 {
    virtual void v0();
    virtual void v1();
    virtual char *v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual fx32 v13();
    virtual void v14();
    virtual void v15();
    virtual fx32 v16();
    char pad[0x3b4];
    fx32 ofs;
};
extern "C" Cyl func_0204b864(V864 *o) {
    fx32 h = o->ofs;
    h      = o->v16() + h;
    Cyl c  = {0, 0, 0, 0, 0};
    c.pos  = *(Vec *) (o->v2() + 4);
    c.r    = o->v13();
    c.h    = h;
    return c;
}
