// MATCH func_ov041_021530ac ov041:021530ac
#include "types.h"
struct M;
extern "C" {
extern void *data_020ddb30;
char *func_02074dd0(void *);
void *func_02080448();
void *func_020a4f14(void *);
BOOL func_020a6550(void *, char *, u64);
void func_02080af0(void *, char *, char *, u64);
BOOL func_02074df4(void *, char *, int, int);
void func_ov041_02155978(void *, u8);
struct O41 {
    char pad[0x644a];
    u8 digit[12];
    char pad2[0x6480 - 0x6456 - 4];
    u64 cur;
};
void func_ov041_021530ac(O41 *o) {
    u64 v = 0;
    u8 i;
    int st;
    char buf[12];
    for (i = 0; i < 11; i++) {
        v = (v + (u64) o->digit[i]) * 10;
    }
    v += o->digit[i];
    char *name = func_02074dd0(data_020ddb30);
    if (func_020a6550(func_020a4f14(func_02080448()), name, v) && o->cur != v) {
        void *mgr = data_020ddb30;
        void *net = func_02080448();
        func_02080af0(net, func_02074dd0(mgr), buf, v);
        if (func_02074df4(data_020ddb30, buf, 1, 0)) {
            st = 6;
        } else {
            st = 9;
        }
    } else {
        st = 7;
    }
    func_ov041_02155978(o, st);
}
}
