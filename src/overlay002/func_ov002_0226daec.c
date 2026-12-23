/* func_ov002_0226daec: same D016C-style global bit-pack header as the
 * shipped func_ov002_0226df10 sibling, then a nested loop a=0,1 x b=0..4
 * calling func_ov002_02270ca8(a,b,0); return 1 on the first nonzero
 * result, else 0. */
#include "game/ov002_selection.h"

extern int func_ov002_02270ca8(int a, int b, int c);

int func_ov002_0226daec(int player, int arg1) {
    int a, b;

    data_ov002_022cd300.player = player;
    data_ov002_022cd300.card = arg1;
    data_ov002_022cd300.flag1 = 1;
    data_ov002_022cd300.count = 0;

    for (a = 0; a < 2; a++) {
        for (b = 0; b <= 4; b++) {
            if (func_ov002_02270ca8(a, b, 0) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
