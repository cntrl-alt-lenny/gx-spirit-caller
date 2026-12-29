#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_costs.h"

/* The cost is sending this card from the hand to the Graveyard. */
int Ov002_StartSendSelfFromHand(Ov002Effect *effect) {
    int handIndex = Ov002_FindInHand(effect->player, effect->copy);

    if (handIndex >= 0) {
        Ov002_SendHandCardAsCost(effect->player, handIndex);
    }
    return 1;
}
