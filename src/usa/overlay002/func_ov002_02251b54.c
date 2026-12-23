#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern unsigned int func_0202b824(int id);
extern int func_ov002_021c97ac(int player, int kind, int extra);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_02251b54(int player, int card) {
    unsigned i = 0;
    if (i < data_ov002_022cf08c.players[player & 1].removedCount) {
        do {
            int id = data_ov002_022cf08c.players[player & 1].removed[i].id;
            if (func_0202e1e0(id) != 0 &&
                func_0202b824(id) == func_0202b824(card) &&
                func_ov002_021c97ac(player, 15, i) != 0)
                func_ov002_02253370(player, 15, i);
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].removedCount);
    }
}
