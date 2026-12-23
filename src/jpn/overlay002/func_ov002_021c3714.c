#include "../game/ov002_duel.h"

extern void func_ov002_021b90e4(int *dst, const int *src);
extern int func_ov002_021b9118(int *a, int *b);
extern void *func_ov002_0229cc4c(void *dst, int size);
int func_ov002_021c3714(int player, int *value) {
    unsigned int index = 0;
    player &= 1;
    if (index < data_ov002_022cf08c.players[player].handCount) {
        do {
            if (func_ov002_021b9118((int *)&data_ov002_022cf08c.players[player].hand[index], value)) {
                --data_ov002_022cf08c.players[player].handCount;
                if (index < data_ov002_022cf08c.players[player].handCount) {
                    do {
                        func_ov002_021b90e4((int *)&data_ov002_022cf08c.players[player].hand[index], (int *)&data_ov002_022cf08c.players[player].hand[index + 1]);
                        ++index;
                    } while (index < data_ov002_022cf08c.players[player].handCount);
                }
                func_ov002_0229cc4c(&data_ov002_022cf08c.players[player].hand[data_ov002_022cf08c.players[player].handCount], 4);
                return 1;
            }
            ++index;
        } while (index < data_ov002_022cf08c.players[player].handCount);
    }
    return 0;
}
