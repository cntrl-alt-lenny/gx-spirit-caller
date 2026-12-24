#include "ov002_core.h"

extern int Card_IsMonster(int a);
extern int Ov002_IsCardActiveAt(int player, int idx, int arg1);

void Ov002_AddToActiveCardCounters(int player, int arg1, int arg2) {
    int i, iend;
    if (Card_IsMonster(arg1) != 0) {
        i = 0;
        iend = 4;
    } else {
        i = 5;
        iend = 9;
    }
    if (i <= iend) {
        char *row = (char *)data_ov002_022cf16c + (player & 1) * 0x868 + i * 20;
        do {
            if (Ov002_IsCardActiveAt(player, i, arg1) != 0) {
                *(int *)(row + 0x3c) += arg2;
            }
            i++;
            row += 20;
        } while (i <= iend);
    }
}
