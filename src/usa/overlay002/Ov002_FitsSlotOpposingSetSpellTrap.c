#include "../game/ov002_chain.h"
#include "../game/ov002_slot_stats.h"

/* An opposing face-down card outside the monster zones, or a face-down Trap Monster in one. */
int Ov002_FitsSlotOpposingSetSpellTrap(Ov002Effect *effect, int player, int slot) {
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (slot < MONSTER_SLOTS) {
        if (Ov002_IsTrapMonster(player, slot) == 0) {
            return 0;
        }
    }
    if (SLOT(player, slot).faceUp != 0) {
        return 0;
    }
    return 1;
}
