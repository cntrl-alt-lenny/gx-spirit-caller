#include "../game/system_start.h"

void OSi_AllocateCartridgeBus(void) {
    volatile unsigned short *p = (volatile unsigned short *)0x04000204;
    *p &= ~0x80u;
}
