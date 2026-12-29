#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_summon_rules.h"

/* Ov002_GetUncappedSlotCounterCount  the slot's counter, if it is uncapped */

/* The card itself must be tributable and have counters, and the Deck must not be empty. */
int Ov002_CanActivateMiracleJurassicEgg(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanTribute(effect->player, effect->player, effect->slot) == 0) {
        return 0;
    }
    if (Ov002_GetUncappedSlotCounterCount(effect->player, effect->slot) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, context);
}
