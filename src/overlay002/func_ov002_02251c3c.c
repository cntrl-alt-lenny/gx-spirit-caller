#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern unsigned int func_0202b878(int id);
extern int func_ov002_021c988c(int player, int kind, int extra);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_02251c3c(int player, int card) {
    unsigned i = 0;
    if (i < data_ov002_022cf16c.players[player & 1].removedCount) {
        do {
            int id = data_ov002_022cf16c.players[player & 1].removed[i].id;
            if (func_0202e234(id) != 0 &&
                func_0202b878(id) == func_0202b878(card) &&
                func_ov002_021c988c(player, 15, i) != 0)
                func_ov002_02253458(player, 15, i);
            i++;
        } while (i < data_ov002_022cf16c.players[player & 1].removedCount);
    }
}
