#include "../game/ov002_field.h"
#include "../game/ov002_card_search.h"

extern int Card_HasSameName(int first, int second);

/* The index of the first card in the hand with the name of this card, or -1. */
int Ov002_FindInHandByName(int player, int cardId) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].handCount; i++) {
        if (Card_HasSameName(DUEL.players[player & 1].hand[i].id, cardId) != 0) {
            return i;
        }
    }
    return -1;
}
