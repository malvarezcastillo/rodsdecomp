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
    virtual int vfunc_10();
    virtual void vfunc_18() = 0;
    virtual int vfunc_1C();
    virtual void SetVramBanks();
    virtual void SetGraphicsPower();
    virtual void vfunc_40();
    virtual void SetGraphicsMode();
    virtual void vfunc_48();
    virtual void InitGraphics();
    virtual void vfunc_50();
    virtual void vfunc_54();

    void MakeCurrent();
    static cBaseScene *GetCurrent();
};
