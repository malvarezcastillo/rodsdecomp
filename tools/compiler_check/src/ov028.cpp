// MATCH func_ov028_021527e8 ov028:021527e8
#include "types.h"
struct Stat {
    int zeny;
    char pad[0xe1a];
    u8 a, b, c;
};
extern "C" {
Stat *func_02091c20();
int func_0201ebd4(char *, const char *, ...);
void func_0205e400(void *, void *, int, int, const char *, int, int, int, int);
void func_ov028_021527e8(char *o) {
    char buf[12];
    Stat *s = func_02091c20();
    func_0201ebd4(buf, "%3d/100", 100 - (s->a + s->b + s->c));
    func_0205e400(o, o + 0x4a0, 0x20, 0, buf, 0xd2, 3, 0, 0);
    func_0201ebd4(buf, "%10dz", func_02091c20()->zeny);
    func_0205e400(o, o + 0x4a0, 0x20, 1, buf, 0x5f, 0x1f, 0, 8);
}
}
