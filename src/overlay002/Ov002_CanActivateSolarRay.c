#include "game/ov002_battle.h"
#include "game/ov002_effect.h"
#include "game/ov002_field_counts.h"

/* Needs a face-up LIGHT monster of the player. */
int Ov002_CanActivateSolarRay(Ov002Effect *effect) {
    return Ov002_CountFaceUpMonstersOfAttribute(effect->player, ATTR_LIGHT) > 0;
}
