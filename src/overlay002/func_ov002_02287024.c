#include "game/ov002_duel.h"

struct Card {
    unsigned short pad0;
    unsigned short player : 1;
    unsigned short rest : 15;
};

extern unsigned int func_0202b890(int id);
int func_ov002_02287024(struct Card *p)
{
    int i;
    int previous = 0;
    int id;
    for (i = 0; i <= 4; i++) {
        id = data_ov002_022cf16c.players[(1 - p->player) & 1].slots[i].card.id;
        if (id && data_ov002_022cf16c.players[(1 - p->player) & 1].slots[i].active && previous != func_0202b890(id) && (int)func_0202b890(id) <= 6) {
            if (previous != 0) return 1;
            previous = func_0202b890(id);
        }
    }
    return 0;
}
