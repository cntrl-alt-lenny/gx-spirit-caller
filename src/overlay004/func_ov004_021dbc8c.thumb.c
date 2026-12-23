#pragma thumb on
#include "ov004_aoss.h"
/* A random 16-bit number; the clock seeds the generator the first time. The
 * two inline functions are the SDK's MATH_InitRand16 and MATH_Rand16. */
typedef struct {
    u32 x, mul, add;
} RandContext16;
typedef struct {
    u32 hour, minute, second;
} RtcTime;
extern int data_ov004_0229160c;     /* seeded */
extern RandContext16 data_ov004_02291624;
extern int func_0209bb60(RtcTime *time);

static inline void InitRand16(RandContext16 *context, u32 seed) {
    context->x = seed;
    context->mul = 1566083941;
    context->add = 2531011;
}

static inline u16 Rand16(RandContext16 *context, u16 max) {
    context->x = context->mul * context->x + context->add;
    if (max == 0) return context->x >> 16;
    return ((context->x >> 16) * max) >> 16;
}

u16 func_ov004_021dbc8c(void) {
    RtcTime time;
    if (data_ov004_0229160c == 0) {
        u32 seed = 0;
        func_ov004_021dbe5c(&time, 0, sizeof(time));
        if (func_0209bb60(&time) == 0)
            {
            seed += time.hour << 10;
            seed += time.minute << 3;
            seed += time.second;
        }
        InitRand16(&data_ov004_02291624, seed);
        data_ov004_0229160c = 1;
    }
    return Rand16(&data_ov004_02291624, 0x7fff);
}
