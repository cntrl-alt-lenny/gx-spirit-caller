#include "../game/ov002_duel.h"

struct Card {
    unsigned short pad0;
    unsigned short player : 1;
    unsigned short rest : 15;
};

extern unsigned int Card_GetAttribute(int id);
int Ov002_AiRepliesWithEarthshaker(struct Card *p)
{
    int i;
    int previous = 0;
    int id;
    for (i = 0; i <= 4; i++) {
        id = data_ov002_022cf08c.players[(1 - p->player) & 1].slots[i].card.id;
        if (id && data_ov002_022cf08c.players[(1 - p->player) & 1].slots[i].active && previous != Card_GetAttribute(id) && (int)Card_GetAttribute(id) <= 6) {
            if (previous != 0) return 1;
            previous = Card_GetAttribute(id);
        }
    }
    return 0;
}
