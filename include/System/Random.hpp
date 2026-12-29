#pragma once

#include "types.h"

extern "C" u32 RandomInclusive(u32 max);

u64 GetRandomSeed();
extern "C" u32 RandomRangeInclusive(u32 min, u32 max);
