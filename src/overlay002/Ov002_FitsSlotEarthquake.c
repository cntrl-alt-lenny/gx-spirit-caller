/* Ov002_FitsSlotEarthquake: is this an active card in a monster slot whose value is not set and which
 * func_ov002_021c1e44 does not rule out? */
#include "game/ov002_duel.h"

extern int func_ov002_021c1e44(void *self, int player, int slot);

int Ov002_FitsSlotEarthquake(void *self, int player, int slot) {
    if (slot >= 5) return 0;
    if (data_ov002_022cf16c.players[player & 1].slots[slot].card.id == 0) return 0;
    if (data_ov002_022cf16c.players[player & 1].slots[slot].active == 0) return 0;
    if (data_ov002_022cf16c.players[player & 1].slots[slot].value != 0) return 0;
    return func_ov002_021c1e44(self, player, slot) == 0;
}
