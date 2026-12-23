#include "../game/ov002_duel.h"

void func_ov002_021b2d24(int from, u16 to)
{
    int owner = from & 0xff;
    int card = (from >> 8) & 0xff;
    unsigned idx;
    int i, j;
    for (i = 0; i < 2; i++) {
        Ov002Player *p = &data_ov002_022cf08c.players[i & 1];
        for (j = 0; j <= 10; j++) {

            if (p->slots[j].card.id != 0 && (idx = p->slots[j].chain) != 0) {
                do {
                    Ov002Node *n = &data_ov002_022cf08c.nodes[idx];
                    idx = n->next;
                    if (n->kind >= 6) {
                        int a = n->pair & 0xff;
                        int b = (n->pair >> 8) & 0xff;
                        if (a == owner && b == card)
                            n->pair = to;
                    }
                } while (idx != 0);
            }
        }
    }
}
