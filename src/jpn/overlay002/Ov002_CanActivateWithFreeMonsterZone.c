#include "../game/ov002_effect_steps.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateWithFreeMonsterZone(Ov002Effect *effect) {
    return Ov002_CountFreeMonsterZonesFor(effect, effect->player) != 0;
}
