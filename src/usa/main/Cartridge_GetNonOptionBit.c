/* Read bit 0 of the sixth byte. */

#include "../game/cartridge_slot.h"

unsigned int Cartridge_GetNonOptionBit(void) {
    volatile unsigned char *p = (volatile unsigned char *)0x027ffc30;
    return ((unsigned int)p[5] << 31) >> 31;
}
