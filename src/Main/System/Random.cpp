#include "System/Random.hpp"
#include "System/Nitro.hpp"

static u64 sState;

u64 GetRandomSeed() {
    RTCTime time;
    if (RTC_GetTime(&time) != RTC_RESULT_SUCCESS) {
        time.hour   = 16;
        time.minute = 39;
        time.second = 25;
    }
    u64 tick        = OS_GetTick();
    u64 hourTicks   = OS_SecondsToTicks((u64) time.hour * 3600);
    u64 minuteTicks = OS_SecondsToTicks((u64) time.minute * 60);
    u64 secondTicks = OS_SecondsToTicks(time.second);
    tick += secondTicks;
    tick += minuteTicks;
    tick += hourTicks;
    return tick;
}

void SetRandomSeed(u64 seed) {
    sState = seed;
}

static inline u64 NextRandom() {
    sState = sState * 0x5d588b656c078965ULL + 0x269ec3;
    return sState;
}

u32 Random30() {
    return (NextRandom() >> 8) & 0x3fffffff;
}

u32 RandomInclusive(u32 max) {
    NextRandom();
    u64 sample = (sState >> 32);
    return (sample * (max + 1)) >> 32;
}

u32 RandomRangeInclusive(u32 min, u32 max) {
    NextRandom();
    if (min > max) {
        u32 temp = min;
        min      = max;
        max      = temp;
    }
    max        = max - min + 1;
    u64 sample = sState >> 32;
    return min + ((sample * max) >> 32);
}
