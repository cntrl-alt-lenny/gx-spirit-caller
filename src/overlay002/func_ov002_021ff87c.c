#include "game/ov002_duel.h"

struct Self { u16 f0; u16 player:1; u16 index:5; u16 rest:10; };

extern int func_ov002_021bc8c8(int, int, int);
extern int func_ov002_022577dc(void *self);
int func_ov002_021ff87c(struct Self *self) {
    int player = self->player;
    int index;
    if (player != data_ov002_022cf16c.turnPlayer) return 0;
    if (data_ov002_022cf16c.phase != 1) return 0;
    index = self->index;
    if (data_ov002_022cf16c.players[player & 1].slots[index].active == 0) return 0;
    if (func_ov002_021bc8c8(player, player, index) == 0) return 0;
    if (func_ov002_022577dc(self) >= 2) return 2;
    return 0;
}
