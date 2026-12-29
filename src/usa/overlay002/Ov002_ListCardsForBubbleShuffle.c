#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon_rules.h"

extern int Card_IsElementalHero(int id);

/* List the hand card at handIndex if it is an Elemental HERO that can be Special Summoned. */
void Ov002_ListCardsForBubbleShuffle(int player, int unusedCard, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;

    if (Card_IsElementalHero(id) == 0) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
