#pragma once

#include "types.h"
#include <stddef.h>

#define SDK_ARM9
#define SDK_FINALROM
#define NNS_FINALROM

// NitroSDK uses long for its 32-bit integers. Keep the game's int typedefs in C++ signatures.
#define u32 NitroU32
#define s32 NitroS32
#include <nitro/types.h>
#undef u32
#undef s32

#include <nitro.h>
