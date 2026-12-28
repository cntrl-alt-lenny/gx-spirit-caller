#include "../game/ov002_turn.h"
#include "../game/ov002_effect_steps.h"

/* In an End Phase the effect needs a card in its player's hand. Other events always pass. */
int Ov002_CanActivateEndPhaseWithHand(Ov002Effect *effect) {
    if (effect->event == EVENT_END_PHASE) {
        return DUEL.players[effect->player & 1].handCount != 0;
    }
    return 1;
}
