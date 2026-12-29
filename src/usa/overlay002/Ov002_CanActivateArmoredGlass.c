#include "../game/ov002_effect.h"

/* Bits 6 to 11 hold the event number. */

int Ov002_CanActivateArmoredGlass(Ov002Effect *p) {
    return (((unsigned int)p->locationFlags << 20) >> 26) == 0x18;
}
