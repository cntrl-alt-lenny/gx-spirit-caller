#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern unsigned int func_0202b8c0(int id);
extern int func_ov002_021b8fcc(int a0, int a1);
int func_ov002_021f0df4(void *self, int player, int idx) {
    unsigned int id = data_ov002_022cf16c.players[player & 1].slots[idx].card.id;
    if (idx < 5) {
        if (func_ov002_021b8fcc(player, idx) == 0)
            return 0;
    }
    if (func_0202b878(id) != 0x17)
        return 0;
    if (data_ov002_022cf16c.players[player & 1].slots[idx].active == 0)
        return 0;
    if (func_0202b8c0(id) != 4)
        return 0;
    return ((data_ov002_022cf16c.players[player & 1].slots[idx].flags >> 9) & 1) == 0;
}
