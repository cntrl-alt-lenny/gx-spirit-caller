#include "game/ov002_selection.h"

extern int func_ov002_022705f8(int player, int i, int c);

int func_ov002_0226d6f4(int arg0, int arg1) {
    int player;
    int i;

    data_ov002_022cd300.player = arg0;
    data_ov002_022cd300.card = arg1;
    data_ov002_022cd300.flag1 = 1;
    data_ov002_022cd300.count = 0;

    for (player = 0; player < 2; player++) {
        for (i = 0; i <= 4; i++) {
            if (func_ov002_022705f8(player, i, 0) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
