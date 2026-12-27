/* Ov002_FitsSlotMagicalHats: gate chain on self/player/idx: verify via
 * func_ov002_021c1ef0(self,player,idx), player must equal self's bit0
 * flag, idx must be < 5, the Ov002Slot id at row(player)+idx*20+0x30
 * must be nonzero, and Card_IsToken(id) must return 0. If all pass,
 * return 1 iff Ov002_SlotHasEffect(player, idx, self->f0) returns 0.
 */
#include "ov002_core.h"

extern char data_ov002_022cf16c[];
extern int func_ov002_021c1ef0(struct Ov002Self *card, int side, int slot);
extern int Card_IsToken(int id);
extern int Ov002_SlotHasEffect(int player, int slot, u16 effectId);

int Ov002_FitsSlotMagicalHats(struct Ov002Self *self, int player, int idx) {
    char *row;
    struct Ov002Slot *s;
    int id;

    row = (char *)data_ov002_022cf16c + (player & 1) * 0x868;
    s = (struct Ov002Slot *)(row + idx * 20 + 0x30);
    id = s->id;

    if (func_ov002_021c1ef0(self, player, idx) == 0) {
        return 0;
    }
    if (player != self->b0) {
        return 0;
    }
    if (idx >= 5) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (Card_IsToken(id) != 0) {
        return 0;
    }
    return Ov002_SlotHasEffect(player, idx, self->f0) == 0 ? 1 : 0;
}
