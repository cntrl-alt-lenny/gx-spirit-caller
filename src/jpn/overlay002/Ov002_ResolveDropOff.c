#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_piles.h"

/* Discards the drawn card from the other player's hand. */
int Ov002_ResolveDropOff(Ov002Effect *effect) {
    int handIndex = Ov002_FindInHand(1 - effect->player, effect->eventCopy);

    if (handIndex >= 0) {
        Ov002_DiscardHandCard(1 - effect->player, handIndex, 1);
    }
    return 0;
}
