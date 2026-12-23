/* func_ov002_02253000: for both players, post kind 15 for each entry of the
 * removed list whose id maps nonzero and func_ov002_021c988c accepts. */
#include "game/ov002_duel.h"

extern int func_0202e234(int a);
extern int func_ov002_021c988c(int player, int kind, int extra);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_02253000(int player) {
    int p;
    unsigned int j;
    int i;

    for (i = 0; i < 2; i++) {
        p = player ^ i;
        for (j = 0; j < data_ov002_022cf16c.players[p & 1].removedCount; j++) {
            if (func_0202e234(data_ov002_022cf16c.players[p & 1].removed[j].id) != 0 &&
                func_ov002_021c988c(p, 15, j) != 0)
                func_ov002_02253458(p, 15, j);
        }
    }
}
