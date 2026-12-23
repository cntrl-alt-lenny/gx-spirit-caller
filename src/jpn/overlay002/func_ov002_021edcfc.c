#include "../game/ov002_duel.h"

struct Self { char pad[8]; u16 value; };

extern int func_ov002_021c8400(int player, int slot);

int func_ov002_021edcfc(struct Self *self, int player, int idx) {
    int n;
    if (idx >= 5)
        return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0)
        return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0)
        return 0;
    if (self->value != 0) {
        n = func_ov002_021c8400(player, idx);
        if (n > 6)
            n = 6;
        return self->value == n;
    }
    return 1;
}
