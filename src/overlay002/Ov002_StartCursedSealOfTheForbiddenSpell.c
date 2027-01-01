#include "game/ov002_effect.h"
#include "game/ov002_request.h"

/* The cost: discard one Spell. */
int Ov002_StartCursedSealOfTheForbiddenSpell(Ov002Effect *effect) {
    Ov002_RequestDiscardAsCost(effect->player, 1, 0, 1);
    return 1;
}
