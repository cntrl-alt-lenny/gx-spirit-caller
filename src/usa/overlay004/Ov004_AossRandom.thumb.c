#include <nitro/rtc.h>

#pragma thumb on
#include "ov004_aoss.h"

/* Seed once from the clock, or use zero if the clock read fails. */
typedef struct {
    u32 value, multiplier, increment;
} AossGenerator;

typedef struct {
    u32 hour, minute, second;
} ClockReading;

extern int gOv004_AossRandomSeeded;     /* seeded */
extern AossGenerator gOv004_AossRandomContext;

static inline void SeedGenerator(AossGenerator *context, u32 seed) {
    context->value = seed;
    context->multiplier = 1566083941;
    context->increment = 2531011;
}

static inline u16 NextValue(AossGenerator *context, u16 max) {
    context->value = context->multiplier * context->value + context->increment;
    if (max == 0) {
        return context->value >> 16;
    }
    return ((context->value >> 16) * max) >> 16;
}

u16 Ov004_AossRandom(void) {
    ClockReading time;

    if (gOv004_AossRandomSeeded == 0) {
        u32 seed = 0;
        Ov004_AossMemset(&time, 0, sizeof(time));
        if (RTC_GetTime(&time) == 0) {
            seed += time.hour << 10;
            seed += time.minute << 3;
            seed += time.second;
        }
        SeedGenerator(&gOv004_AossRandomContext, seed);
        gOv004_AossRandomSeeded = 1;
    }
    return NextValue(&gOv004_AossRandomContext, 0x7fff);
}
