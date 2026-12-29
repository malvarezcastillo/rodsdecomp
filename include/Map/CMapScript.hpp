#pragma once

class CMapScript {
public:
    virtual ~CMapScript();
    static CMapScript *GetInstance();
    void func_02064d74();
    static void DestroyInstance();
};
