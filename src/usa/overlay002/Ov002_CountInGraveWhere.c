#include "../game/ov002_field.h"
#include "../game/ov002_card_search.h"

/* Count the cards in the player's grave whose ID passes the test. */
int Ov002_CountInGraveWhere(int player, int (*test)(int id)) {
    int i = 0;
    int count = i;

    for (; i <DUEL.players[player & 1].graveCount; i++) {
        if (test(DUEL.players[player & 1].grave[i].id) != 0) {
            count++;
        }
    }
    return count;
}
