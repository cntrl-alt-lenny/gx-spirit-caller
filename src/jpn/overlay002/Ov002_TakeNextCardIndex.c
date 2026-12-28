#include "../game/ov002_field.h"

/* Returns the player's next card number and counts on. Before OV002_COPY_COUNT / 2 it goes back
 * to lastIndex + 2, above the starting cards, without checking that the number is unused. */
int Ov002_TakeNextCardIndex(int player) {
    int index = DUEL.players[player & 1].nextIndex;
    unsigned int next = index + 1;

    DUEL.players[player & 1].nextIndex = next;
    if (next < OV002_COPY_COUNT / 2) {
        return index;
    }

    DUEL.players[player & 1].nextIndex = DUEL.players[player & 1].lastIndex + 2;
    return index;
}
