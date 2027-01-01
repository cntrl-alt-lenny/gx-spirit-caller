#include "game/ov002_effect.h"
#include "game/ov002_field_counts.h"

/* Neither side may have more than five cards on the field. */
int Ov002_CanActivateSpatialCollapse(Ov002Effect *effect) {
    if (Ov002_CountFieldCardsIncludingBattle(1 - effect->player) > 5) {
        return 0;
    }
    return Ov002_CountFieldCardsIncludingBattle(effect->player) <= 5;
}
