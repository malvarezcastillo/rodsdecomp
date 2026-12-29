#include <util_private.h>

static void func_ov062_021846e8(void);

void func_ov062_021846ac(void) {
    func_ov062_02198a40(3, 1, 0x3f, 20);
    func_ov062_02198a40(3, 0, 0x3f, 20);
    func_ov062_02183e88(func_ov062_021846e8);
}

static void func_ov062_021846e8(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0219acf8(0, FALSE);
    func_ov062_0219acf8(1, FALSE);
    func_ov062_02198750(1);
    func_ov062_02198750(0);
    func_ov062_0218036c();
    func_ov062_021800f0();
    func_ov062_02184050(gUtilMessages);
    func_ov062_02183fe4();
    func_ov062_02192624();
    func_ov062_02183f54();
}
