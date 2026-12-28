#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);

/* Needs a free zone. With an empty Deck, and always for card 0x1741, the card list must also offer
 * something. */
int Ov002_CanActivateSummonWithZoneAndDeckOrList(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount == 0 || effect->id == 0x1741) {
        int filter = Ov002_GetCardListArgument(effect);

        if (Ov002_CountListableCards(effect->player, effect->id, filter) == 0) {
            return 0;
        }
    }
    return 1;
}
