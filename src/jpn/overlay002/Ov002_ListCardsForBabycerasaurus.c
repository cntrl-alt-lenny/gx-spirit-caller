#include "../game/ov002_effect_steps.h"

extern u32 Card_GetType(int id);
extern u32 Card_GetLevel(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);

/* Monsters of type 9 up to level 4 in the deck that can be Special Summoned. */
void Ov002_ListCardsForBabycerasaurus(int player, int unusedCard, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        int id = DUEL.players[player & 1].deck[i].id;

        if (Card_GetType(id) == 9 && (int)Card_GetLevel(id) <= 4 &&
                Ov002_CanSpecialSummonCard(player, id) != 0) {
            Ov002_AddToCardList(player, DECK, i);
        }
    }
}
