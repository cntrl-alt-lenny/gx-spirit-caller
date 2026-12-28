#include "../game/ov002_battle.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern int Ov002_CanActivateWithDiscardCost(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateDamageCondenser(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event == EVENT_DAMAGE) {
        if (((DamageEvent *)&effect->value)->bits.target != effect->player) {
            return 0;
        }
        if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
            return 0;
        }
        if (Ov002_CanActivateWithDiscardCost(effect, previous) == 0) {
            return 0;
        }
        return DUEL.players[effect->player & 1].deckCount != 0;
    }
    return 0;
}
