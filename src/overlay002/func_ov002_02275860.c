#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern int func_0202b878(int id);
extern int func_ov002_021b8fcc(int a0, int a1);
extern int func_ov002_021c23ac(int a0, int a1);

int func_ov002_02275860(int a0, int a1, int a2) {
    int idx = a1 + a2;
    int id;
    if (a0 != data_ov002_022cd300.player)
        return 0;
    if (idx > 10)
        return 0;
    id = data_ov002_022cf16c.players[a0 & 1].slots[idx].card.id;
    if (id == 0)
        return 0;
    if (data_ov002_022cf16c.players[a0 & 1].slots[idx].active == 0)
        return 0;
    if (func_0202b878(id) != 0x17)
        return 0;
    if (idx >= 5 || func_ov002_021b8fcc(a0, idx) != 0) {
        if (func_ov002_021c23ac(a0, idx) != 0)
            return 0x800;
    }
    return 0;
}
