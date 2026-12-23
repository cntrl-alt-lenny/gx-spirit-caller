#include "game/ov002_duel.h"

extern void func_ov002_021b91c4(int *dst, const int *src);
extern int func_ov002_021b91f8(int *a, int *b);
extern void *func_ov002_0229cd5c(void *dst, int size);
int func_ov002_021c37f4(int player, int *value) {
    unsigned int index = 0;
    player &= 1;
    if (index < data_ov002_022cf16c.players[player].handCount) {
        do {
            if (func_ov002_021b91f8((int *)&data_ov002_022cf16c.players[player].hand[index], value)) {
                --data_ov002_022cf16c.players[player].handCount;
                if (index < data_ov002_022cf16c.players[player].handCount) {
                    do {
                        func_ov002_021b91c4((int *)&data_ov002_022cf16c.players[player].hand[index], (int *)&data_ov002_022cf16c.players[player].hand[index + 1]);
                        ++index;
                    } while (index < data_ov002_022cf16c.players[player].handCount);
                }
                func_ov002_0229cd5c(&data_ov002_022cf16c.players[player].hand[data_ov002_022cf16c.players[player].handCount], 4);
                return 1;
            }
            ++index;
        } while (index < data_ov002_022cf16c.players[player].handCount);
    }
    return 0;
}
