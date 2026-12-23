#include "game/ov002_duel.h"

extern int func_ov002_0223b864(int a, int b, int c);
void *func_ov002_0223ba60(int a)
{
    u32 i;
    i = 0;
    if (i < data_ov002_022cf16c.players[a & 1].handCount) {
        do {
            if (func_ov002_0223b864(a, 11, i))
                return &data_ov002_022cf16c.players[a & 1].hand[i];
            i++;
        } while (i < data_ov002_022cf16c.players[a & 1].handCount);
    }
    for (i = 0; (int)i <= 4; i++) {
        if (func_ov002_0223b864(a, i, 0))
            return &data_ov002_022cf16c.players[a & 1].slots[i];
    }
    return 0;
}
