#include "game/ov002_duel.h"

extern void func_ov002_021d5fb4(int a, int b);

int func_ov002_02262738(void)
{
    int i;
    int j;
    Ov002Slot *p;
    for (i = 0; i < 2; i++) {
        j = 5;
        p = &data_ov002_022cf16c.players[i & 1].slots[5];
        do {
            if (p->card.id == 0x13f9)
                func_ov002_021d5fb4(i, j);
            j++;
            p++;
        } while (j < 10);
    }
    return 1;
}
