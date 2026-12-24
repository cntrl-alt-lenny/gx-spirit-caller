#include "../game/ov002_duel.h"

struct Ov002Self {
    u16 f0;
    u16 b0:1;
    char pad[16];
    u32 field:9;
    u32 player:1;
    u32 idx:4;
    u32 rest:18;
};

extern int Ov002_TryChangePosition(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
int Ov002_ResolveStumbling(struct Ov002Self *self) {
    int player = self->player;
    int idx = self->idx;
    Ov002CardWord *slot = &data_ov002_022cf08c.players[player & 1].slots[idx].card;
    if (slot->index * 2 + slot->player == self->field &&
        data_ov002_022cf08c.players[player & 1].slots[idx].active != 0 &&
        data_ov002_022cf08c.players[player & 1].slots[idx].value == 0) {
        Ov002_TryChangePosition(self, player, idx, 0, 0);
    }
    return 0;
}
