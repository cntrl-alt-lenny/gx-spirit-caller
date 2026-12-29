#include "../game/system_start.h"

void OSi_FreeCartridgeBus(void) {
    volatile unsigned short *p = (volatile unsigned short *)0x04000204;
    *p |= 0x80;
}
