#include "../game/ov002_effect_steps.h"

extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);

/* The counter of this slot must be above zero, and neither the cards in the own grave nor the fitting slots
 * may be fewer. Result 2 skips the later search for a target. */
int Ov002_CanActivateRemoveByStoredCount(Ov002Effect *effect) {
    int player = effect->player;
    int slot = effect->slot;
    int count = SLOT(player, slot).counter;

    if (count == 0) {
        return 0;
    }
    if (Ov002_CanRemoveFromGrave(player, player) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].graveCount < count) {
        return 0;
    }
    return Ov002_CountFittingSlots(effect) < count ? 0 : 2;
}
