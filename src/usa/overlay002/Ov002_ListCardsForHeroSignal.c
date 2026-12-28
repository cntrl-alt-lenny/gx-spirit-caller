#include "game/ov002_areas.h"
#include "../game/ov002_chain.h"

extern int Card_IsElementalHero(int id);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_GetHandCardLevel(int side, int copy); /* level of a copy, with the effects on it */
extern int Ov002_CanSpecialSummonCard(int player, int cardId); /* whether the player may summon the card */
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

/* Elemental HEROes of level 4 or less that may be summoned, from the hand and then the deck. */
void Ov002_ListCardsForHeroSignal(int player, int unused1, int unused2) {
    unsigned int i;

    for (i = 0; i < DUEL.players[player & 1].handCount; i++) {
        int id = DUEL.players[player & 1].hand[i].id;

        if (Card_IsElementalHero(id) != 0 &&
                Ov002_GetHandCardLevel(player, DUEL.players[player & 1].hand[i].index * 2 +
                        DUEL.players[player & 1].hand[i].player) <= 4 &&
                Ov002_CanSpecialSummonCard(player, id) != 0) {
            Ov002_AddToCardList(player, HAND, i);
        }
    }
    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        int id = DUEL.players[player & 1].deck[i].id;

        if (Card_IsElementalHero(id) != 0 &&
                (int)Card_GetLevel(id) <= 4 &&
                Ov002_CanSpecialSummonCard(player, id) != 0) {
            Ov002_AddToCardList(player, DECK, i);
        }
    }
}
