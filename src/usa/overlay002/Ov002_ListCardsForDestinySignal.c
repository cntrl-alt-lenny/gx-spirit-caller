#include "../game/ov002_effect_choices.h"

enum { MAX_LEVEL = 4 };

extern int Card_IsDestinyHero(int id);
extern u32 Card_GetLevel(int id);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);

/* List the Destiny Heroes up to Level 4 in the hand and deck that can be summoned. */
void Ov002_ListCardsForDestinySignal(int player, int unusedCard, int unusedFilter) {
    u32 side = player & 1;
    u32 i = 0;
    int id;

    if (i < DUEL.players[side].handCount) {
        do {
            id = DUEL.players[side].hand[i].id;
            if (Card_IsDestinyHero(id) != 0 &&
                    Ov002_GetHandCardLevel(player, COPY(DUEL.players[side].hand[i])) <= MAX_LEVEL &&
                    Ov002_CanSpecialSummonCard(player, id) != 0) {
                Ov002_AddToCardList(player, HAND, i);
            }
            i++;
        } while (i < DUEL.players[side].handCount);
    }
    i = 0;
    if (i < DUEL.players[side].deckCount) {
        do {
            id = DUEL.players[side].deck[i].id;
            if (Card_IsDestinyHero(id) != 0 && (int)Card_GetLevel(id) <= MAX_LEVEL &&
                    Ov002_CanSpecialSummonCard(player, id) != 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
            i++;
        } while (i < DUEL.players[side].deckCount);
    }
}
