#include "../game/ov002_effect_steps.h"

extern int Card_IsRitualMonster(int id);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

/* Lists the hand card at handIndex if it is a Ritual Monster whose type and attribute may be
 * summoned. */
void Ov002_ListCardsForRitualForegone(int player, int unusedEffectId, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;

    if (Card_IsRitualMonster(id) == 0) {
        return;
    }
    if (Ov002_IsSummonTypeAndAttributeAllowed(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
