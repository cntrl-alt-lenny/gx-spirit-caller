#include "../game/ov002_duel.h"

extern void Ov002_ClearMonsterLinksToSlot(int a, int b);

int Ov002_ClearFairyBoxLinks(void)
{
    int i;
    int j;
    Ov002Slot *p;
    for (i = 0; i < 2; i++) {
        j = 5;
        p = &data_ov002_022cf08c.players[i & 1].slots[5];
        do {
            if (p->card.id == 0x13f9)
                Ov002_ClearMonsterLinksToSlot(i, j);
            j++;
            p++;
        } while (j < 10);
    }
    return 1;
}
