#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b86c(int id);
extern int func_ov002_021b8eec(int a0, int a1);
int func_ov002_021f0d04(void *self, int player, int idx) {
    unsigned int id = data_ov002_022cf08c.players[player & 1].slots[idx].card.id;
    if (idx < 5) {
        if (func_ov002_021b8eec(player, idx) == 0)
            return 0;
    }
    if (func_0202b824(id) != 0x17)
        return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0)
        return 0;
    if (func_0202b86c(id) != 4)
        return 0;
    return ((data_ov002_022cf08c.players[player & 1].slots[idx].flags >> 9) & 1) == 0;
}
