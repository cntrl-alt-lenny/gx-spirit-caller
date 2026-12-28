#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Card_IsDestinyHero(int id);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);

/* With filter 0, the Destiny Heroes in the Grave. Otherwise the Destiny Heroes in the Deck of at
 * most half that level that can be Special Summoned. */
void Ov002_ListCardsForOverDestiny(int player, int unusedCard, int filter) {
    unsigned int limit = filter;

    if (limit == 0) {
        int offset;
        int side = player & 1;
        unsigned int i = 0;
        Ov002CardWord *card;
        Ov002Player *state;
        int id;

        offset = side * (int)sizeof(Ov002Player);
        if (i < DUEL.players[side].graveCount) {
            state = (Ov002Player *)((char *)&DUEL + offset);
            card = state->grave;
            do {
                id = card->id;
                if (Card_IsMonster(id) != 0 && Card_IsDestinyHero(id) != 0) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
                i++;
                card++;
            } while (i < state->graveCount);
        }
    } else {
        int offset;
        int side = player & 1;
        Ov002CardWord *card;
        Ov002Player *state;
        unsigned int i = 0;
        int id;

        offset = side * (int)sizeof(Ov002Player);
        if (i < DUEL.players[side].deckCount) {
            state = (Ov002Player *)((char *)&DUEL + offset);
            card = state->deck;
            do {
                id = card->id;
                if (Card_IsMonster(id) != 0 && Card_GetLevel(id) <= (limit >> 1) &&
                        Card_IsDestinyHero(id) != 0 &&
                        Ov002_CanSpecialSummonCard(player, id) != 0) {
                    Ov002_AddToCardList(player, DECK, i);
                }
                i++;
                card++;
            } while (i < state->deckCount);
        }
    }
}
