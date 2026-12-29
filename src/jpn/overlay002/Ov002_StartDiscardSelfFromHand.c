#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_costs.h"

/* The cost is discarding this card from the hand. */
int Ov002_StartDiscardSelfFromHand(Ov002Effect *effect) {
    int handIndex = Ov002_FindInHand(effect->player, effect->copy);

    if (handIndex >= 0) {
        Ov002_DiscardHandCardAsCost(effect->player, handIndex);
    }
    return 1;
}
