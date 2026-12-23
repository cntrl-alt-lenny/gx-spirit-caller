#include "../game/ov002_duel.h"

/* The existing C definition omits the id forwarded to func_0202e898(int). */
extern int func_0202ea5c(int id);
extern int func_0202f5cc(int id, int *out);
extern int func_ov002_021ba1b4(int player, int arg1);
extern int func_ov002_021c3a80(int player, int arg1);

int func_ov002_0228dad4(int player, int idx) {
    int out[2];
    int id = data_ov002_022cf08c.players[player & 1].slots[idx].card.id;
    int last;
    if (func_0202ea5c(id) != 0) {
        last = func_0202f5cc(id, out) - 1;
        if (id < out[last]) {
            if (func_ov002_021c3a80(player, out[last]) >= 0 || func_ov002_021ba1b4(player, out[last]) >= 0)
                return out[last];
        }
    }
    return 0;
}
