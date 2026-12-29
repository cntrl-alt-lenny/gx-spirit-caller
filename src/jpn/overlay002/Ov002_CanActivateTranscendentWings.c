#include "../game/ov002_chain.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_costs.h"

/* The hand must pay the send cost without this card. Ov002_CanActivateSummonWithDeckOrList then checks that the
 * player can Special Summon and has a card in the Deck or one to list. */
int Ov002_CanActivateTranscendentWings(Ov002Effect *effect, Ov002Effect *context) {
    int count = Ov002_GetHandSendCostCount(effect);
    if (Ov002_HasSendableHandCost(effect->player, count, effect->copy, 0, 0) == 0) {
        return 0;
    }
    return Ov002_CanActivateSummonWithDeckOrList(effect, context);
}
