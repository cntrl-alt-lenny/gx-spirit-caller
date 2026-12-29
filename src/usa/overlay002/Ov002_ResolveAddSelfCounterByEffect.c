#include "../game/ov002_effect_steps.h"
#include "../game/ov002_queue.h"

/* Adds one counter of effect 0x1a90 to the effect's card if it is still face up in place. */
int Ov002_ResolveAddSelfCounterByEffect(Ov002Effect *effect) {
    int player = effect->player;
    int slot = effect->slot;

    if (effect->copy != COPY(DUEL.players[player & 1].slots[slot].card)) {
        return 0;
    }
    if (DUEL.players[player & 1].slots[slot].faceUp == 0) {
        return 0;
    }
    Ov002_QueueChangeCountersByEffect(player, slot, 1, 0x1a90);
    return 0;
}
