#include "../game/runtime_state.h"
#include "../game/script_state.h"

int Rand_Next(void) {
    unsigned int s = gScriptShared.seed;
    s = s * 0x343fd + 0x269ec3;
    gScriptShared.seed = s;
    return (s >> 16) & 0x7fff;
}
