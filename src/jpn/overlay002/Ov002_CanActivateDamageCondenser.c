#include "../game/ov002_battle.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateDamageCondenser(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event == EVENT_DAMAGE) {
        if (effect->damage.bits.target != effect->player) {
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
