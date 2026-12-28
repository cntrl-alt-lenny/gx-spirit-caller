#include "../game/ov002_effect_steps.h"

/* The list handler of this card takes a hand index and lists that card if it qualifies. */
int Ov002_CanActivateWithListableHandEntry(Ov002Effect *effect) {
    u32 handIndex;

    for (handIndex = 0; handIndex < DUEL.players[effect->player & 1].handCount; handIndex++) {
        if (Ov002_CountListableCards(effect->player, effect->id, handIndex) != 0) {
            return 1;
        }
    }
    return 0;
}
