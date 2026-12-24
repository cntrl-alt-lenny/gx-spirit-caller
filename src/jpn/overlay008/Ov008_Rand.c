#include "../game/ov008_core.h"

/* A random number from 0 to 0x7fff. */
int Ov008_Rand(void) {
    u32 random = gOv008_Shop.random;

    random = random * 0x343fd + 0x269ec3;
    gOv008_Shop.random = random;
    return (random >> 16) & 0x7fff;
}
