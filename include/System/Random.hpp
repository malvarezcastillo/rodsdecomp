#pragma once

#include "types.h"

u64 GetRandomSeed();
void SetRandomSeed(u64 seed);
u32 Random30();

extern "C" u32 RandomInclusive(u32 max);
extern "C" u32 RandomRangeInclusive(u32 min, u32 max);
