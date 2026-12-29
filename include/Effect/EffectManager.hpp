#pragma once

#include "Graphics/cBase3DObject.hpp"

class EffectManager {
public:
    static EffectManager *GetInstance();
    cBase3DObject *GetEffect(u16 id);
    void UpdateEffect(s32 id, fx32 step);
    void func_0205bd10(s32 arg);
};
