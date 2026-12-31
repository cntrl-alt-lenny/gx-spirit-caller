#include "../game/ov002_effect.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"

/* Require a copy in hand before checking for a free summon zone. */
typedef unsigned short u16;
int Ov002_CanActivateSummonWithSameIdInHand(Ov002Effect *self, Ov002Effect *arg) {
    if (Ov002_CountInHand(self->player, self->id) == 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(self, arg);
}
