#include "../game/ov002_field.h"
#include "../game/ov002_field_counts.h"

/* Occupied monster zones of the player. */
int Ov002_CountMonsters(int player) {
    int i;
    int count = 0;

    for (i = 0; i < MONSTER_SLOTS; i++) {
        if (DUEL.players[player & 1].slots[i].card.id != 0) {
            count++;
        }
    }
    return count;
}
