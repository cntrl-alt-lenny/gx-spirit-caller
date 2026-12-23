#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern unsigned int func_0202b8c0(int id);
extern unsigned int func_0202b878(int id);
extern int func_ov002_021c23ac(int player, int index);

int func_ov002_02275938(int a0, int a1, int a2) {
    int idx = a1 + a2;
    int id;
    if (a0 != data_ov002_022cd300.player) return 0;
    if (idx < 5) return 0;
    if (idx > 10) return 0;
    id = data_ov002_022cf16c.players[a0 & 1].slots[idx].card.id;
    if (id == 0) return 0;
    if (data_ov002_022cf16c.players[a0 & 1].slots[idx].active == 0) return 0;
    if (func_0202b8c0(id) != 4) return 0;
    if (func_0202b878(id) != 0x16) return 0;
    if (func_ov002_021c23ac(a0, idx) != 0) return 0x800;
    return 0;
}
