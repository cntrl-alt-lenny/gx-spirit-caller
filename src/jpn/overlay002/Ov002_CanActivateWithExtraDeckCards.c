#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

typedef unsigned short u16;
int Ov002_CanActivateWithExtraDeckCards(Ov002Effect *self) {
    int v = (int)gOv002_Duel.players[self->player & 1].extraCount;
    return v != 0;
}
