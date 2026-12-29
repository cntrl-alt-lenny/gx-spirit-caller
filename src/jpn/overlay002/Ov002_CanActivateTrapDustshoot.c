#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

typedef unsigned short u16;
int Ov002_CanActivateTrapDustshoot(Ov002Effect *self) {
    unsigned int v = gOv002_Duel.players[(1 - self->player) & 1].handCount;
    return v >= 4;
}
