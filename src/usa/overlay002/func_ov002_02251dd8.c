#include "../game/ov002_duel.h"

extern int func_0202f394(int a0);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int func_ov002_0223ba38(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_02251dd8(int player) {
    unsigned i;
    Ov002CardWord *p;
    i = 0;
    if (i < data_ov002_022cf08c.players[player & 1].extraCount) {
        p = data_ov002_022cf08c.players[player & 1].extra;
        do {
            int id = p->id;
            if (func_0202f394(id) != 0 &&
                func_ov002_021ca310(player, id) != 0 &&
                func_ov002_0223ba38(player, id) != 0)
                func_ov002_02253370(player, 12, i);
            i++;
            p++;
        } while (i < data_ov002_022cf08c.players[player & 1].extraCount);
    }
}
