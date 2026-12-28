#include <nitro/os_time.h>

typedef unsigned char u8;
typedef unsigned long long u64;
typedef unsigned int u32;
typedef struct {
    u64 x;
    u64 mul;
    u64 add;
} RandContext;
extern RandContext gDwcRandomState;
extern void OS_GetMacAddress(u8 *macAddress);
u32 Dwc_GetRandomValue(u32 limit) {
    if (gDwcRandomState.x == 0 && gDwcRandomState.mul == 0 && gDwcRandomState.add == 0) {
        u64 seed;
        OS_GetMacAddress((u8 *)&seed);
        seed = ((seed >> 24) & 0xffffff) | (OS_GetTick() << 24);
        gDwcRandomState.x = seed;
        gDwcRandomState.mul = 0x5d588b656c078965ULL;
        gDwcRandomState.add = 0x269ec3;
    }
    gDwcRandomState.x = gDwcRandomState.mul * gDwcRandomState.x + gDwcRandomState.add;
    if (limit == 0) return gDwcRandomState.x >> 32;
    return ((gDwcRandomState.x >> 32) * limit) >> 32;
}
