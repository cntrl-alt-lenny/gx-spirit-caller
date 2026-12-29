#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_summon_rules.h"

extern u32 Card_GetType(int id);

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
