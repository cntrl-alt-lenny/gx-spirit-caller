#include "game/ov002_duel.h"

extern int func_0202b878(int id);
extern int func_ov002_021c1e44(void *self, int player, int idx);
extern int func_ov002_021c2084(void *self, int player, int idx, int z);

int func_ov002_021f2bbc(void *self, int player, int idx) {
    unsigned int id = data_ov002_022cf16c.players[player & 1].slots[idx].card.id;
    if (id == 0)
        return 0;
    if (data_ov002_022cf16c.players[player & 1].slots[idx].active == 0)
        return 0;
    if (idx < 5 || idx > 10)
        return 0;
    if (((data_ov002_022cf16c.players[player & 1].slots[idx].flags >> 9) & 1) == 0) {
        if (func_0202b878(id) == 0x17)
            return 0;
    }
    if (func_ov002_021c2084(self, player, idx, 0) == 0)
        return 0;
    return func_ov002_021c1e44(self, player, idx) == 0;
}
