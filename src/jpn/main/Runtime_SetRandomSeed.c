#include "../game/runtime_data.h"
#include "../game/runtime_state.h"
#include "game/types.h"

void Runtime_SetRandomSeed(u32 seed) {
    gRandSeed = seed;
}
