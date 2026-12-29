#include "../game/ov002_battle.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_field_counts.h"

/* While a battle is worked out, the attacker and the target are in the saved slots. */
int Ov002_CountMonstersIncludingBattle(int player) {
    int count = Ov002_CountMonsters(player);

    if (!(TURN.flags & 1)) {
        return count;
    }
    if (player == BATTLE.player && BATTLE.savedSlots[0].card.id != 0) {
        count++;
    }
    if (player != BATTLE.other) {
        return count;
    }
    if (BATTLE.savedSlots[1].card.id != 0) {
        count++;
    }
    return count;
}
