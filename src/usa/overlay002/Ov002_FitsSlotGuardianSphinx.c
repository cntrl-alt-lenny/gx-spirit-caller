/* Ov002_FitsSlotGuardianSphinx: opponent + idx guards, reject if func_ov002_021c1d64
 * holds, else report whether the slot's card.id is set. */
#include "../game/ov002_duel.h"

struct self_t { char _pad[2]; unsigned short b0 : 1; unsigned short _r : 15; };

extern int func_ov002_021c1d64(struct self_t *self, int player, int idx);
int Ov002_FitsSlotGuardianSphinx(struct self_t *self, int player, int idx) {
    Ov002Slot *sr;
    if (player == self->b0)
        return 0;
    if (idx >= 5)
        return 0;
    if (func_ov002_021c1d64(self, player, idx) != 0)
        return 0;
    sr = &data_ov002_022cf08c.players[player & 1].slots[idx];
    return sr->card.id != 0;
}
