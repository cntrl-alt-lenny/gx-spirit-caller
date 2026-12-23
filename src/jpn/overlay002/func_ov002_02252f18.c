/* func_ov002_02252f18: for both players, post kind 15 for each entry of the
 * removed list whose id maps nonzero and func_ov002_021c97ac accepts. */
#include "../game/ov002_duel.h"

extern int func_0202e1e0(int a);
extern int func_ov002_021c97ac(int player, int kind, int extra);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_02252f18(int player) {
    int p;
    unsigned int j;
    int i;

    for (i = 0; i < 2; i++) {
        p = player ^ i;
        for (j = 0; j < data_ov002_022cf08c.players[p & 1].removedCount; j++) {
            if (func_0202e1e0(data_ov002_022cf08c.players[p & 1].removed[j].id) != 0 &&
                func_ov002_021c97ac(p, 15, j) != 0)
                func_ov002_02253370(p, 15, j);
        }
    }
}
