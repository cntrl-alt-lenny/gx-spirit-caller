#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

int Ov002_CanActivateMinorGoblinOfficial(Ov002Effect *self) {
    int v = gOv002_Duel.players[(1 - self->player) & 1].lifePoints;
    return v <= 0xbb8;
}
