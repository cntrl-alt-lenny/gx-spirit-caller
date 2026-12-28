#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);

/* The filter is a place in the hand: list that card if it is a monster of type 17 that can be Special
 * Summoned. */
void Ov002_ListCardsForCelestialTransformation(int player, int unusedCard, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Card_GetType(id) != 17) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
