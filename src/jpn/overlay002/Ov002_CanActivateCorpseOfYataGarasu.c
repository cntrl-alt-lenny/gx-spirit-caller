#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

typedef unsigned short u16;
int Ov002_CanActivateCorpseOfYataGarasu(Ov002Effect *self) {
    int v = (int)gOv002_Duel.players[self->player & 1].deckCount;
    return v != 0 ? 2 : 0;
}
