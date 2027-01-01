#include "game/ov002_effect.h"
#include "game/ov002_field_counts.h"

/* The other player needs a free monster zone. */
int Ov002_CanActivateShiensSpy(Ov002Effect *effect) {
    return Ov002_CountFreeMonsterZonesFor(effect, 1 - effect->player) != 0;
}
