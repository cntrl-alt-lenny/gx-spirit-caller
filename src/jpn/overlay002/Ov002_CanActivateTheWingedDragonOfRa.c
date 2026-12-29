#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

int Ov002_CanActivateTheWingedDragonOfRa(Ov002Effect *self) {
    int v = gOv002_Duel.players[self->player & 1].lifePoints;
    return v > 1 ? 2 : 1;
}
