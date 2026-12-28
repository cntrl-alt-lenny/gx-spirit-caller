#include "../game/ov002_chain.h"

extern int Ov002_IsTrapMonster(int player, int slot);
extern int Ov002_CanSlotGoToGrave(int player, int index);

/* Another Spell or Trap of the player that can go to the grave. In a monster slot it must be a Trap
 * Monster. */
int Ov002_FitsSlotEmergencyProvisions(Ov002Effect *effect, int player, int slot) {
    if (effect->player != player) {
        return 0;
    }
    if (slot < MONSTER_SLOTS) {
        if (Ov002_IsTrapMonster(player, slot) == 0) {
            return 0;
        }
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (COPY(SLOT(player, slot).card) == effect->copy) {
        return 0;
    }
    return Ov002_CanSlotGoToGrave(player, slot) != 0;
}
