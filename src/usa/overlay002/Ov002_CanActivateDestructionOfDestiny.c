#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

typedef unsigned short u16;
int Ov002_CanActivateDestructionOfDestiny(Ov002Effect *self) {
    unsigned int v = gOv002_Duel.players[self->player & 1].deckCount;
    return v >= 3;
}
