#include "game/ov002_duel.h"

extern int func_0202f3e8(int a0);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern int func_ov002_0223bb28(int arg0, int arg1);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_02251ec0(int player) {
    unsigned i;
    Ov002CardWord *p;
    i = 0;
    if (i < data_ov002_022cf16c.players[player & 1].extraCount) {
        p = data_ov002_022cf16c.players[player & 1].extra;
        do {
            int id = p->id;
            if (func_0202f3e8(id) != 0 &&
                func_ov002_021ca3f0(player, id) != 0 &&
                func_ov002_0223bb28(player, id) != 0)
                func_ov002_02253458(player, 12, i);
            i++;
            p++;
        } while (i < data_ov002_022cf16c.players[player & 1].extraCount);
    }
}
