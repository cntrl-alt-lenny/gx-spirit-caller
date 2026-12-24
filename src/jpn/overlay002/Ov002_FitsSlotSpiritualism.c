/* Ov002_FitsSlotSpiritualism: slot wrapper — opponent guard; for in-range idx also
 * require Ov002_IsTrapMonster; then card.id guard and func_ov002_021c1e10. */
#include "../game/ov002_duel.h"

struct self_t { char _pad[2]; unsigned short b0 : 1; unsigned short _r : 15; };

extern int Ov002_IsTrapMonster(int player, int idx);
extern int func_ov002_021c1e10(struct self_t *self, int player, int idx);
int Ov002_FitsSlotSpiritualism(struct self_t *self, int player, int idx) {
    Ov002Slot *sr;
    if (player == self->b0)
        return 0;
    if (idx < 5) {
        if (Ov002_IsTrapMonster(player, idx) == 0)
            return 0;
    }
    sr = &data_ov002_022cf08c.players[player & 1].slots[idx];
    if (sr->card.id == 0)
        return 0;
    return func_ov002_021c1e10(self, player, idx) != 0;
}
