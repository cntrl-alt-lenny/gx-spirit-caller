#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

typedef unsigned short u16;
int Ov002_CanActivateCemetaryBomb(Ov002Effect *self) {
    int v = (int)gOv002_Duel.players[(1 - self->player) & 1].graveCount;
    return v != 0;
}
