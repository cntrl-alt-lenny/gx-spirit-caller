#include "../game/ov002_duel.h"

struct Self {
    char pad[0x14];
    unsigned int low : 9;
    unsigned int player : 1;
    unsigned int slot : 4;
    unsigned int rest : 18;
};

extern int func_ov002_021c8390(int a, int b);

int func_ov002_02202504(struct Self *self) {
    int player = self->player;
    int slot = self->slot;
    if (data_ov002_022cf08c.players[player & 1].slots[slot].card.id == 0)
        return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[slot].active == 0)
        return 0;
    return func_ov002_021c8390(player, slot) <= 0x578;
}
