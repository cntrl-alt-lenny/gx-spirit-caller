#include "../game/ov002_duel.h"

int func_ov002_0228c814(int side, int (*filter)(int, int, unsigned int), int (*score)(int, unsigned int))
{
    unsigned int i;
    int result;
    int max;

    result = -1;
    max = 0;
    i = 0;

    if (i < data_ov002_022cf08c.players[side & 1].handCount) {
        do {
            if (filter(side, 0xb, i)) {
                int value = score(side, i);
                if (value > max) {
                    max = value;
                    result = i;
                }
            }
            i++;
        } while (i < data_ov002_022cf08c.players[side & 1].handCount);
    }
    return result;
}
