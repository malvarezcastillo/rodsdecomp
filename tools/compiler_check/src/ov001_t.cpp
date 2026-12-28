// FLAGS -thumb
// MATCH func_ov001_0214cda8 ov001:0214cda8
#include "types.h"
struct Vec {
    fx32 x, y, z;
};
struct Cyl {
    Vec pos;
    fx32 r, h;
};
struct Mgr {
    char pad[0x14];
    void *tbl[33];
    void *get(u8 id) {
        if (id != 0xff) {
            return tbl[id];
        }
        return 0;
    }
};
extern "C" {
extern Mgr *data_020ddb08;
extern char data_020d4744[];
void func_02004978(void *);
Cyl func_0204b864(void *);
void func_020498a8(Cyl *, int, int);
void func_ov001_0214cda8() {
    *(volatile u32 *) 0x4000444 = 0;
    func_02004978(data_020d4744);
    for (int i = 0; i < 0x20; i++) {
        void *o = data_020ddb08->get(i);
        if (o) {
            Cyl c                       = func_0204b864(o);
            *(volatile u32 *) 0x4000444 = 0;
            *(volatile u32 *) 0x40004a8 = 0x20000000;
            *(volatile u32 *) 0x40004a4 = 0x20f0081;
            func_020498a8(&c, 0x7def, 1);
            *(volatile u32 *) 0x4000448 = 1;
            *(volatile u32 *) 0x4000444 = 0;
            *(volatile u32 *) 0x40004a4 = 0x2000081;
            func_020498a8(&c, 0x614a, 1);
            *(volatile u32 *) 0x4000448 = 1;
        }
    }
    *(volatile u32 *) 0x4000448 = 1;
}
}
