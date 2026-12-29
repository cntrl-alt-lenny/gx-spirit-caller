#include "../game/ov002_field.h"
#include "../game/ov002_card_search.h"

extern int Card_HasSameName(int first, int second);

/* The index of the first Extra Deck card with the name of cardId, or -1. */
int Ov002_FindInExtraDeckByName(int player, int cardId) {
    player &= 1;
    unsigned int count = DUEL.players[player].extraCount;
    unsigned int i = 0;
    if (i < count) {
        Ov002CardWord *cards = DUEL.players[player].extra;
        do {
            int id = cards[i].id;
            if (Card_HasSameName(id, cardId) != 0) {
                return i;
            }
            i++;
        } while (i < DUEL.players[player].extraCount);
    }
    return -1;
}
