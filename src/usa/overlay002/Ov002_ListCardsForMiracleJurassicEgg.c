#include "game/ov002_areas.h"
#include "../game/ov002_field.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId); /* may this card be Special Summoned? */
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

/* Lists the Deck's Dinosaurs (type 9) up to maxLevel that may be summoned. */
void Ov002_ListCardsForMiracleJurassicEgg(int player, int unusedEffectId, int maxLevel) {
    int side = player & 1;
    unsigned int i = 0;
    unsigned int count = DUEL.players[side].deckCount;

    if (count > i) {
        Ov002CardWord *card = DUEL.players[side].deck;
        Ov002Player *duelist = &DUEL.players[side];

        do {
            int id = card->id;

            if (Card_GetType(id) == 9) {
                if (Card_GetLevel(id) <= maxLevel) {
                    if (Ov002_CanSpecialSummonCard(player, id) != 0) {
                        Ov002_AddToCardList(player, DECK, i);
                    }
                }
            }
            i++;
            card++;
        } while (i < duelist->deckCount);
    }
}
