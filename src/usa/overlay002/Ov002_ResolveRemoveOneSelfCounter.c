#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern void Ov002_QueueChangeUncappedCounters(int a, int b, int c); /* changes the counters of a slot by c */

/* Asks to take one counter off the source, if it is still the same copy and face up. The helper
 * does nothing if there is no counter or Card_HasUncappedCounters rejects the card. */
int Ov002_ResolveRemoveOneSelfCounter(Ov002Effect *effect) {
    if (effect->copy !=
            DUEL.players[effect->player & 1].slots[effect->slot].card.index * 2 +
                    DUEL.players[effect->player & 1].slots[effect->slot].card.player) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].slots[effect->slot].faceUp == 0) {
        return 0;
    }
    Ov002_QueueChangeUncappedCounters(effect->player, effect->slot, ~0);
    return 0;
}
