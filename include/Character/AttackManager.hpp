#pragma once

#include "Graphics/cBase3DObject.hpp"

class cAttack : public cBase3DObject {
public:
    /* 04 */ u8 mUnk_04[0x16];
    /* 1A */ u8 : 2;
    /* 1A */ u8 mUnk_1A_2 : 1;
    /* 1B ... */
};

class AttackManager {
public:
    static AttackManager *GetInstance();
    cAttack *GetAttack(u8 id);
};
