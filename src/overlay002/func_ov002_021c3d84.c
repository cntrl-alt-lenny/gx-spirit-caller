#include "game/ov002_duel.h"

extern int func_ov002_021c3cc8(int a0);
extern unsigned int func_ov002_021b00d0(unsigned int x);
extern void func_ov002_021b91c4(int *dst, const int *src);

int func_ov002_021c3d84(int player)
{
    int temp;
    int i;
    Ov002CardWord *last;
    Ov002CardWord *pick;
    int off;
    int index;
    if (func_ov002_021c3cc8(player) != 0)
        return 0;
    i = data_ov002_022cf16c.players[player & 1].handCount;
    if (i == 0)
        return 0;
    i--;
    if (i > 0) {
        last = &data_ov002_022cf16c.players[player & 1].hand[i];
        do {
            pick = &data_ov002_022cf16c.players[player & 1].hand[func_ov002_021b00d0(i + 1)];
            func_ov002_021b91c4(&temp, (int *)pick);
            func_ov002_021b91c4((int *)pick, (int *)last);
            func_ov002_021b91c4((int *)last, &temp);
            i--;
            last--;
        } while (i > 0);
    }
    return 1;
}
