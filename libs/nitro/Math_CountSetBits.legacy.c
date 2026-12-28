#include <nitro/types.h>

/* How many bits of the word are set. Sums them in pairs, then in groups of 4, 8, 16 and 32. */
u8 Math_CountSetBits(u32 bits) {
    bits -= (bits >> 1) & 0x55555555;
    bits = (bits & 0x33333333) + ((bits >> 2) & 0x33333333);
    bits = (bits + (bits >> 4)) & 0x0f0f0f0f;
    bits += bits >> 8;
    bits += bits >> 16;
    return bits;
}
