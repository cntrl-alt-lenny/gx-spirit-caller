#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"

extern int Card_IsDestinyHero(int id);

/* The filter is a place in the hand: list that card if it is a Destiny Hero. */
void Ov002_ListCardsForDestinyDraw(int player, int unusedCard, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Card_IsDestinyHero(id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
