#include "../game/system_start.h"

void OSi_AllocateCardBus(void) {
    volatile unsigned short *p = (volatile unsigned short *)0x04000204;
    *p &= ~0x800u;
}
