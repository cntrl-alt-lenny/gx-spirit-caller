#include "../game/ov002_duel.h"

extern void func_ov002_021b90e4(int *dst, const int *src);
extern int func_ov002_021b9118(int *a, int *b);
int func_ov002_021ba444(int player, int *value) {
    unsigned int index = 0;
    player &= 1;
    if (index < data_ov002_022cf08c.players[player].extraCount) {
        do {
            if (func_ov002_021b9118((int *)&data_ov002_022cf08c.players[player].extra[index], value)) {
                --data_ov002_022cf08c.players[player].extraCount;
                if (index < data_ov002_022cf08c.players[player].extraCount) {
                    do {
                        func_ov002_021b90e4((int *)&data_ov002_022cf08c.players[player].extra[index], (int *)&data_ov002_022cf08c.players[player].extra[index + 1]);
                        ++index;
                    } while (index < data_ov002_022cf08c.players[player].extraCount);
                }
                return 1;
            }
            ++index;
        } while (index < data_ov002_022cf08c.players[player].extraCount);
    }
    return 0;
}
