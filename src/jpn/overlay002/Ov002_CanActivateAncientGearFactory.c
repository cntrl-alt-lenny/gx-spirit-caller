#include "../game/ov002_effect_steps.h"

extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);

/* The filter given to the list here is a hand index: one of the hand cards must have something to
 * list. */
int Ov002_CanActivateAncientGearFactory(Ov002Effect *effect) {
    int handIndex;

    if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
        return 0;
    }
    for (handIndex = 0; handIndex < DUEL.players[effect->player & 1].handCount; handIndex++) {
        if (Ov002_CountListableCards(effect->player, effect->id, handIndex) != 0) {
            return 1;
        }
    }
    return 0;
}
