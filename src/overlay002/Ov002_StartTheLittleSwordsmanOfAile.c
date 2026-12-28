#include "game/ov002_effect.h"

/* Ov002_StartTheLittleSwordsmanOfAile: byte-pack (gotcha 16 carry-over from brief 257).
 * u8 casts force `and #0xff` on bit0 and b1_5 before the pack. */
typedef unsigned short u16;
extern void Ov002_RequestTributeChoice(int player, unsigned short excludedLocation, int options);
int Ov002_StartTheLittleSwordsmanOfAile(Ov002Effect *self) {
    unsigned char lo = self->player;
    unsigned char hi = self->slot;
    Ov002_RequestTributeChoice(self->player, (u16)(lo | (hi << 8)), 1);
    return 1;
}
