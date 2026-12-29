#include "../game/runtime_math.h"

typedef unsigned long long u64;

void FX_InvAsync(unsigned int x) {
    *(unsigned short *)0x04000280 = 1;
    *(u64 *)0x04000290 = 0x100000000000ULL;
    *(u64 *)0x04000298 = x;
}
