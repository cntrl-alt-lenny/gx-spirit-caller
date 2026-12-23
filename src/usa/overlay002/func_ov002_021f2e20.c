#include "../game/ov002_duel.h"

extern int func_ov002_021c1d64(void *self, int player, int idx);
extern int func_ov002_021b9d20(int player, int idx);
extern int func_ov002_021b9d68(int player, int idx);
extern int func_ov002_021b9db0();
extern int func_ov002_021b9dc4();
extern int func_ov002_021b9dd8();

int func_ov002_021f2e20(void *self, int player, int idx) {
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0)
        return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0)
        return 0;
    if (func_ov002_021c1d64(self, player, idx) != 0)
        return 0;
    if (func_ov002_021b9d20(player, idx) != 0)
        return 1;
    if (func_ov002_021b9d68(player, idx) != 0)
        return 1;
    if (func_ov002_021b9db0(player, idx) != 0)
        return 1;
    if (func_ov002_021b9dc4(player, idx) != 0)
        return 1;
    if (func_ov002_021b9dd8(player, idx) != 0)
        return 1;
    return 0;
}
