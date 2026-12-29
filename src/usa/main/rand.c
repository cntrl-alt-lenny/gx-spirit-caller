/* Return bits 16 to 30 of the next seed. */
#include "../game/runtime_state.h"

extern unsigned int gRandSeed;

int rand(void) {
    unsigned int s = gRandSeed;
    s = s * 0x41c64e6d + 12345;
    gRandSeed = s;
    return (s >> 16) & 0x7fff;
}
