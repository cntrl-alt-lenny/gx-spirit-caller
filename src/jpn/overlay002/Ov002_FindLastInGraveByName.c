#include "../game/ov002_field.h"
#include "../game/ov002_card_search.h"

extern int Card_HasSameName(int first, int second);

/* Returns the highest index in the player's grave of a card with the same name, or -1. */
int Ov002_FindLastInGraveByName(int player, int cardId) {
    int i;

    for (i = DUEL.players[player & 1].graveCount - 1; i >= 0; i--) {
        if (Card_HasSameName(DUEL.players[player & 1].grave[i].id, cardId) != 0) {
            return i;
        }
    }
    return -1;
}
