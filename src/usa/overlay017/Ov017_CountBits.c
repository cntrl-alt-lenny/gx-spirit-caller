#include "../game/ov017_core.h"

/* Counts the bits that are set: pairs of neighbours are added, then groups of 2, 4, 8 and 16. */
u32 Ov017_CountBits(u32 bits) {
    bits = ((bits & 0xaaaaaaaa) >> 1) + (bits & 0x55555555);
    bits = ((bits & 0xcccccccc) >> 2) + (bits & 0x33333333);
    bits = ((bits & 0xf0f0f0f0) >> 4) + (bits & 0x0f0f0f0f);
    bits = ((bits & 0xff00ff00) >> 8) + (bits & 0x00ff00ff);
    bits = ((bits & 0xffff0000) >> 16) + ((bits << 16) >> 16);
    return bits;
}
