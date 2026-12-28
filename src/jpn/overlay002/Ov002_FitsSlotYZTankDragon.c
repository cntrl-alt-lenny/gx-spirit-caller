/* Ov002_FitsSlotYZTankDragon: is this an inactive card in a monster slot of the other player that the
 * effect may act on? */
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

extern int Ov002_CanTargetSlot(Ov002Effect *effect, int player, int slot);

int Ov002_FitsSlotYZTankDragon(Ov002Effect *self, int player, int slot) {
    if (gOv002_Duel.players[player & 1].slots[slot].card.id == 0) return 0;
    if (player == self->player) return 0;
    if (slot > 4) return 0;
    if (gOv002_Duel.players[player & 1].slots[slot].active != 0) return 0;
    return Ov002_CanTargetSlot(self, player, slot) != 0;
}
