#include "../game/ov002_field_counts.h"
#include "../game/ov002_duel.h"
typedef unsigned short u16;
struct S022061e0 { u16 f0; u16 b0 : 1; u16 rest : 15; };

int Ov002_CanActivateSecretBarrel(struct S022061e0 *self) {
    int r = Ov002_CountFieldCardsIncludingBattle(1 - self->b0);
    int t = (int)gOv002_Duel.players[(1 - self->b0) & 1].handCount;
    return (t + r) > 0;
}
