// MATCH _ZN15cScene_0215142cC1Ev ov042:021510c0
// MATCH _ZN15cScene_0215142cD1Ev ov042:021510f4
// MATCH _ZN15cScene_0215142cD0Ev ov042:02151124
// SYM _ZN15cSceneBase_e378C2Ev 0205e378
// SYM _ZN15cSceneBase_e378D2Ev 0205e3a8
// SYM _ZdlPv 0208475c
#include "types.h"
struct cSceneBase_e378 {
    int x4, x8, xc, x10;
    cSceneBase_e378();
    virtual ~cSceneBase_e378();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void release();
};
struct cScene_0215142c : cSceneBase_e378 {
    cScene_0215142c();
    virtual ~cScene_0215142c();
    virtual void release();
};
cScene_0215142c::cScene_0215142c() {
    xc  = 0x3a;
    x10 = 0x3a;
    x8  = 0;
}
cScene_0215142c::~cScene_0215142c() {
    cSceneBase_e378 *p = this;
    p->release();
}
