#include "../game/ov002_duel.h"
#include "ov002_core.h"
extern int func_0202e1e0(int a);
extern int func_0202b824(int a);
extern int func_ov002_021c3528(int a, int b, int c);
extern int func_ov002_021c97ac(int a, int b, int c);

void func_ov002_02251d0c(int player) {
    unsigned i;
    Ov002CardWord *p;
    i = 0;
    if (i < data_ov002_022cf08c.players[player & 1].removedCount) {
        p = data_ov002_022cf08c.players[player & 1].removed;
        do {
            int id = p->id;
            if (func_0202e1e0(id) != 0 && func_0202b824(id) == 17 &&
                func_ov002_021c3528(player, player, i) != 0 &&
                func_ov002_021c97ac(player, 15, i) != 0)
                func_ov002_02253370(player, 15, i);
            i++;
            p++;
        } while (i < data_ov002_022cf08c.players[player & 1].removedCount);
    }
}
