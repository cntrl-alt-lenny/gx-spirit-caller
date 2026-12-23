#include "../game/ov002_selection.h"

extern int func_ov002_0227539c(int player, int i, int c);

int func_ov002_0226de20(int player, int arg1) {
    int i;

    data_ov002_022cd220.player = player;
    data_ov002_022cd220.card = arg1;
    data_ov002_022cd220.flag1 = 1;
    data_ov002_022cd220.count = 0;

    for (i = 0; i <= 4; i++) {
        if (func_ov002_0227539c(player, i, 0) != 0) {
            return 1;
        }
    }
    return 0;
}
