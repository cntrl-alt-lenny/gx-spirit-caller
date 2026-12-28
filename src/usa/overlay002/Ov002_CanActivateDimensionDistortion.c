#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateDimensionDistortion(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (DUEL.players[effect->player & 1].graveCount != 0) {
            return 0;
        }
    }
    return Ov002_CanActivateSpecialSummonFromList(effect, previous);
}
