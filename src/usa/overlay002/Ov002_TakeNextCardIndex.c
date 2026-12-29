#include "../game/ov002_field.h"

/* Return the next card number. When the incremented number reaches OV002_COPY_COUNT / 2, restart
 * at lastIndex + 2 without checking whether the number is unused. */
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
