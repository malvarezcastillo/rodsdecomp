#include "Graphics/cG2DFile.hpp"

cG2DFileBase::cG2DFileBase() :
    mBuffer(0) {}

cG2DFileBase::~cG2DFileBase() {}

BOOL UnpackG2D(void *file, NNSG2dCellDataBank **data) {
    return NNS_G2dGetUnpackedCellBank(file, data);
}

BOOL UnpackG2D(void *file, NNSG2dAnimBankData **data) {
    switch (*(u32 *) file) {
        case NNS_G2D_BINFILE_SIG_CELLANIM:
            return NNS_G2dGetUnpackedAnimBank(file, data);
        case NNS_G2D_BINFILE_SIG_MULTICELLANIM:
            return NNS_G2dGetUnpackedMCAnimBank(file, data);
    }
    return FALSE;
}

BOOL UnpackG2D(void *file, NNSG2dCharacterData **data) {
    return NNS_G2dGetUnpackedCharacterData(file, data);
}

BOOL UnpackG2D(void *file, NNSG2dPaletteData **data) {
    return NNS_G2dGetUnpackedPaletteData(file, data);
}
