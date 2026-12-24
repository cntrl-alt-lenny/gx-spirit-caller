#include "../game/ov002_duel.h"

struct Self { char pad[8]; u16 value; };

extern int Ov002_GetSlotLevel(int player, int slot);

int Ov002_FitsSlotBlindDestruction(struct Self *self, int player, int idx) {
    int n;
    if (idx >= 5)
        return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0)
        return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0)
        return 0;
    if (self->value != 0) {
        n = Ov002_GetSlotLevel(player, idx);
        if (n > 6)
            n = 6;
        return self->value == n;
    }
    return 1;
}
