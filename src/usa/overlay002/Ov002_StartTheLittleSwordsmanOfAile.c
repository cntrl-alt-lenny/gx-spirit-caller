#include "../game/ov002_effect.h"
#include "../game/ov002_request.h"

/* Pack the player in the low byte and the slot in the high byte. */
typedef unsigned short u16;
int Ov002_StartTheLittleSwordsmanOfAile(Ov002Effect *self) {
    unsigned char lo = self->player;
    unsigned char hi = self->slot;
    Ov002_RequestTributeChoice(self->player, (u16)(lo | (hi << 8)), 1);
    return 1;
}
