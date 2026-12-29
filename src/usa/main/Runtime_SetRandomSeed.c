#include "../game/runtime_state.h"
#include "game/types.h"

extern u32 gRandSeed;

void Runtime_SetRandomSeed(u32 seed) {
    gRandSeed = seed;
}
