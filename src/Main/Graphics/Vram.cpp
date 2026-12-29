#include "Graphics/cNtrVrm.hpp"
#include "System/Nitro.hpp"

void DisableVramBanks() {
    GX_DisableBankForARM7();
    GX_DisableBankForBG();
    GX_DisableBankForBGExtPltt();
    GX_DisableBankForClearImage();
    GX_DisableBankForLCDC();
    GX_DisableBankForOBJ();
    GX_DisableBankForOBJExtPltt();
    GX_DisableBankForSubBG();
    GX_DisableBankForSubBGExtPltt();
    GX_DisableBankForSubOBJ();
    GX_DisableBankForSubOBJExtPltt();
    GX_DisableBankForTex();
    GX_DisableBankForTexPltt();
}
