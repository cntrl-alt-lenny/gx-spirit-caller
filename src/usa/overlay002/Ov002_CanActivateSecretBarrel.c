#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_duel.h"
typedef unsigned short u16;

int Ov002_CanActivateSecretBarrel(Ov002Effect *self) {
    int r = Ov002_CountFieldCardsIncludingBattle(1 - self->player);
    int t = (int)gOv002_Duel.players[(1 - self->player) & 1].handCount;
    return (t + r) > 0;
}
