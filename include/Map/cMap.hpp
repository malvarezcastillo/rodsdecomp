#pragma once

#include "Graphics/cBase3DObject.hpp"

class cMap : public cBase3DObject {
public:
    static cMap *GetInstance();
    void ShowModel(u16 index, bool visible);
    static void CreateMultiDungeon();
    void func_0204aa0c(bool arg);
};
