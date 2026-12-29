#include "Scene/cNitroBase.hpp"
#include "System/Nitro.hpp"

void cTaskBase::WaitVBlank(int count) {
    OS_WaitVBlankIntr();
}

cNitroBase::cNitroBase() :
    mUnk_28(true) {}

void cNitroBase::vfunc_28() {
    mUnk_28 = true;
}

void cNitroBase::vfunc_2C() {
    mUnk_28 = false;
}

bool cNitroBase::vfunc_30() const {
    return mUnk_28;
}

void cNitroBase::Sleep() {
    PM_GoSleepMode(PM_TRIGGER_COVER_OPEN | PM_TRIGGER_CARD, 0, 0);
}
