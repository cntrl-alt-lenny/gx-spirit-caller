#include "game/ov002_selection.h"

extern int func_ov002_0227548c(int player, int i, int c);

int func_ov002_0226df10(int player, int arg1) {
    int i;

    data_ov002_022cd300.player = player;
    data_ov002_022cd300.card = arg1;
    data_ov002_022cd300.flag1 = 1;
    data_ov002_022cd300.count = 0;

    for (i = 0; i <= 4; i++) {
        if (func_ov002_0227548c(player, i, 0) != 0) {
            return 1;
        }
    }
    return 0;
}
