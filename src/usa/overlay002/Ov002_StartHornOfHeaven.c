#include "../game/ov002_effect.h"

/* Pack the two fields at offset 0x14 into separate bytes for Ov002_RequestTributeChoice. */
typedef unsigned short u16;
typedef unsigned char  u8;

extern void Ov002_RequestTributeChoice(int player, unsigned short excludedLocation, int options);

int Ov002_StartHornOfHeaven(Ov002Effect *self) {
    Ov002_RequestTributeChoice(self->player, (u16)((u8)self->eventPlayer | ((u8)self->eventSlot << 8)), 1);
    return 1;
}
