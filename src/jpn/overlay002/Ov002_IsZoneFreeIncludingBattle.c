#include "../game/ov002_battle.h"

extern int Ov002_IsZoneUsable(int player, int slot);

/* While a battle is worked out, the zones of the attacker and the target still count as taken: their cards
 * are in the saved slots. */
int Ov002_IsZoneFreeIncludingBattle(int player, int slot) {
    if (SLOT(player, slot).card.id) {
        return 0;
    }
    if (DUEL.flags & 1) {
        if (player == BATTLE.player && slot == BATTLE.slot) {
            if (BATTLE.savedSlots[0].card.id) {
                return 0;
            }
        }
        if (player == BATTLE.other && slot == BATTLE.otherSlot) {
            if (BATTLE.savedSlots[1].card.id) {
                return 0;
            }
        }
    }
    return Ov002_IsZoneUsable(player, slot) != 0;
}
