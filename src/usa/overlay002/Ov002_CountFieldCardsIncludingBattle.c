#include "../game/ov002_battle.h"
#include "../game/ov002_field_counts.h"

/* Cards in the player's monster, back-row and Field Spell zones. While a battle is worked out,
 * the battle's saved monster of that player counts too. */
int Ov002_CountFieldCardsIncludingBattle(int player) {
    int count = 0;
    int i;

    for (i = 0; i <= FIELD_SLOT; i++) {
        if (SLOT(player, i).card.id != 0) {
            count++;
        }
    }
    if (DUEL.flags & 1) {
        if (player == BATTLE.player && BATTLE.savedSlots[0].card.id != 0) {
            count += 1;
        }
        if (player == BATTLE.other && BATTLE.savedSlots[1].card.id != 0) {
            count += 1;
        }
    }
    return count;
}
