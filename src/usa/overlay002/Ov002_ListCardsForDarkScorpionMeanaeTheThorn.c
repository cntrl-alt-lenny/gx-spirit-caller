#include "../game/ov002_effect_steps.h"

extern int Card_IsDarkScorpion(int id);

/* The Dark Scorpion cards in the Deck when filter is 1, otherwise those in the Grave. */
void Ov002_ListCardsForDarkScorpionMeanaeTheThorn(int player, int unusedCard, int filter) {
    if (filter == 1) {
        unsigned int index = 0;
        if (DUEL.players[player & 1].deckCount > index) {
            Ov002CardWord *card = DUEL.players[player & 1].deck;
            Ov002Player *state = &DUEL.players[player & 1];
            do {
                if (Card_IsDarkScorpion(card->id)) {
                    Ov002_AddToCardList(player, DECK, index);
                }
                index++;
                card++;
            } while (index < state->deckCount);
        }
    } else {
        Ov002CardWord *card;
        char *state;
        unsigned int index = 0;
        if (DUEL.players[player & 1].graveCount > index) {
            card = DUEL.players[player & 1].grave;
            state = (char *)&DUEL.players[player & 1];
            do {
                if (Card_IsDarkScorpion(card->id)) {
                    Ov002_AddToCardList(player, GRAVE, index);
                }
                index++;
                card++;
            } while (index < ((Ov002Player *)state)->graveCount);
        }
    }
}
