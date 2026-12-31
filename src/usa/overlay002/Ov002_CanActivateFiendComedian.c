#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_card_search.h"

typedef unsigned short u16;
int Ov002_CanActivateFiendComedian(Ov002Effect *self) {
    unsigned int v = gOv002_Duel.players[(1 - self->player) & 1].graveCount;
    if (v == 0) {
        return 0;
    }
    return Ov002_CanRemoveFromGrave(self->player, 1 - self->player) != 0;
}
