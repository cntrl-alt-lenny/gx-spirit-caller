#include "../game/ov002_effect.h"

typedef unsigned short u16;
extern void Ov002_RequestTributeChoice(int player, unsigned short excludedLocation, int options);
int Ov002_StartTheLittleSwordsmanOfAile(Ov002Effect *self) {
    unsigned char lo = self->player;
    unsigned char hi = self->slot;
    Ov002_RequestTributeChoice(self->player, (u16)(lo | (hi << 8)), 1);
    return 1;
}
