#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern unsigned int Card_GetLevel(int id);
extern int Card_IsInSet1A90(int card);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);

/* The Deck monsters of set 1A90 with the level in filter that can be Special Summoned. */
void Ov002_ListCardsForCard6808(int player, int unusedCard, int filter) {
    int side = player & 1;
    unsigned int index = 0;
    unsigned int count = DUEL.players[side].deckCount;
    if (count > index) {
        Ov002CardWord *card = DUEL.players[side].deck;
        Ov002Player *state = &DUEL.players[side];
        do {
            int id = card->id;
            if (Card_IsMonster(id) != 0 && filter == Card_GetLevel(id) &&
                    Card_IsInSet1A90(id) != 0 && Ov002_CanSpecialSummonCard(player, id) != 0) {
                Ov002_AddToCardList(player, DECK, index);
            }
            index++;
            card++;
        } while (index < state->deckCount);
    }
}
