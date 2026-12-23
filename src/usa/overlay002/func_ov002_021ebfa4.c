/* func_ov002_021ebfa4: is the card in this monster slot active, and may the effect act on it? */
#include "../game/ov002_duel.h"

extern int func_ov002_021c1e10(void *self, int player, int slot);

int func_ov002_021ebfa4(void *self, int player, int slot) {
    if (slot >= 5) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[slot].card.id == 0) return 0;
    if (func_ov002_021c1e10(self, player, slot) == 0) return 0;
    return data_ov002_022cf08c.players[player & 1].slots[slot].active != 0;
}
