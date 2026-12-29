#include "../game/ov002_battle.h"
#include "../game/ov002_field_counts.h"

/* Face-down cards in the player's five Spell and Trap zones. */
int Ov002_CountSetSpellTraps(int player) {
    int slot;
    int count;

    count = 0;
    for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
        if (DUEL.players[player & 1].slots[slot].card.id != 0 &&
                DUEL.players[player & 1].slots[slot].faceUp == 0) {
            count++;
        }
    }
    return count;
}
