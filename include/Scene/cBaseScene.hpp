#pragma once

#include "Graphics/cNtrVrm.hpp"
#include "Scene/cNitroBase.hpp"
#include "System/Nitro.hpp"

class cBaseScene : public cNitroBase {
public:
    /* 02C */ MATHRandContext32 mRandom;
    /* 044 */ cNtrBgVrmMngrA mMainBg;
    /* 08C */ cNtrBgVrmMngrB mSubBg;
    /* 0C8 */ cNtrPltRamMngr mMainBgPalette;
    /* 0F4 */ cNtrPltRamMngr mSubBgPalette;
    /* 120 */ cNtrObjChrVrmMngrA mMainObj;
    /* 14C */ cNtrObjChrVrmMngrB mSubObj;
    /* 178 */ cNtrPltRamMngr mMainObjPalette;
    /* 1A4 */ cNtrPltRamMngr mSubObjPalette;
    /* 1D0 */

    cBaseScene();
    virtual ~cBaseScene();

    virtual void UpdateTasks();
    virtual int Init();
    virtual void Draw() = 0;
    virtual int Exit();
    virtual void SetVramBanks();
    virtual void SetGraphicsPower();
    virtual void SelectDisplay();
    virtual void SetGraphicsMode();
    virtual void vfunc_48();
    virtual void InitGraphics();
    virtual void InitScene();
    virtual void LoadData();

    void MakeCurrent();
    static cBaseScene *GetCurrent();
};
