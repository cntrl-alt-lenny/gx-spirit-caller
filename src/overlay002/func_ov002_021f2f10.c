#include "game/ov002_duel.h"

extern int func_ov002_021c1e44(void *self, int player, int idx);
extern int func_ov002_021b9e00(int player, int idx);
extern int func_ov002_021b9e48(int player, int idx);
extern int func_ov002_021b9e90();
extern int func_ov002_021b9ea4();
extern int func_ov002_021b9eb8();

int func_ov002_021f2f10(void *self, int player, int idx) {
    if (data_ov002_022cf16c.players[player & 1].slots[idx].card.id == 0)
        return 0;
    if (data_ov002_022cf16c.players[player & 1].slots[idx].active == 0)
        return 0;
    if (func_ov002_021c1e44(self, player, idx) != 0)
        return 0;
    if (func_ov002_021b9e00(player, idx) != 0)
        return 1;
    if (func_ov002_021b9e48(player, idx) != 0)
        return 1;
    if (func_ov002_021b9e90(player, idx) != 0)
        return 1;
    if (func_ov002_021b9ea4(player, idx) != 0)
        return 1;
    if (func_ov002_021b9eb8(player, idx) != 0)
        return 1;
    return 0;
}
