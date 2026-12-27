/* Ov002_FitsSlotTwoProngedAttack: idx + card.id guards, require func_ov002_021c1fa4(...,1),
 * then report whether func_ov002_021c1e10 holds. */
#include "../game/ov002_duel.h"

extern int func_ov002_021c1fa4(void *card, int side, int slot, int check);
extern int func_ov002_021c1e10(void *card, int side, int slot);
int Ov002_FitsSlotTwoProngedAttack(void *self, int player, int idx) {
    Ov002Slot *sr;
    if (idx >= 5)
        return 0;
    sr = &data_ov002_022cf08c.players[player & 1].slots[idx];
    if (sr->card.id == 0)
        return 0;
    if (func_ov002_021c1fa4(self, player, idx, 1) == 0)
        return 0;
    return func_ov002_021c1e10(self, player, idx) != 0;
}
