#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"

/* Ov002_CanActivateAttackedFaceDownDefender: helper(bit0, 11, 0x1846) != 0.
 */

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);

int Ov002_CanActivateAttackedFaceDownDefender(Ov002Effect *self) {
    return Ov002_SlotHasEffect(self->player, PLAYER_EFFECTS, 0x1846) != 0;
}
