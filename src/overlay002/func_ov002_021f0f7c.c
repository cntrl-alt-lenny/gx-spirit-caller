#include "game/ov002_duel.h"

extern int func_0202b878(int id);
extern int func_0202b8c0(int id);
extern int func_ov002_021b8fcc(int player, int idx);

int func_ov002_021f0f7c(void *self, int player, int idx) {
    unsigned int id = data_ov002_022cf16c.players[player & 1].slots[idx].card.id;
    if (idx < 5) {
        if (func_ov002_021b8fcc(player, idx) == 0)
            return 0;
    }
    if (func_0202b878(id) != 0x16)
        return 0;
    if (data_ov002_022cf16c.players[player & 1].slots[idx].active == 0)
        return 0;
    if (func_0202b8c0(id) != 4)
        return 0;
    return ((data_ov002_022cf16c.players[player & 1].slots[idx].flags >> 9) & 1) == 0;
}
