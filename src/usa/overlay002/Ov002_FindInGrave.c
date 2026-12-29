#include "../game/ov002_field.h"
#include "../game/ov002_card_search.h"

/* The position of a copy in the player's grave, or -1. */
int Ov002_FindInGrave(int player, int copy) {
    int side = player & 1;
    u32 graveIndex;
    Ov002CardWord *card;

    graveIndex = 0;
    if (graveIndex < DUEL.players[side].graveCount) {
        card = DUEL.players[side].grave;
        do {
            if (copy == COPY_AT(card)) {
                return graveIndex;
            }
            graveIndex++;
            card++;
        } while (graveIndex < DUEL.players[side].graveCount);
    }
    return -1;
}
