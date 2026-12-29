#include "System/Nitro.hpp"

void (*gSetBgOffset[])(int, int) = {G2_SetBG0Offset,  G2_SetBG1Offset,  G2_SetBG2Offset,  G2_SetBG3Offset,
                                    G2S_SetBG0Offset, G2S_SetBG1Offset, G2S_SetBG2Offset, G2S_SetBG3Offset};
