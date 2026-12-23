#include "game/ov002_duel.h"

extern void func_ov002_021b1d84(int id);
void func_ov002_021b2ab4(void)
{
    int player, i;

    for (player = 0; player < 2; player++) {
        Ov002Player *p = &data_ov002_022cf16c.players[player & 1];
        for (i = 0; i <= 11; i++) {
            int id, next;
            if (i != 11 && p->slots[i].card.id == 0)
                continue;
            id = p->slots[i].chain;
            if (id == 0)
                continue;
            do {
                Ov002Node *n = &data_ov002_022cf16c.nodes[id];
                next = n->next;
                if (n->kind == 4) {
                    func_ov002_021b1d84(id);
                } else if (n->kind >= 6) {
                    int owner = (unsigned char)n->pair;
                    int index = (n->pair >> 8) & 0xff;
                    int card = data_ov002_022cf16c.players[owner & 1].slots[index].card.id;
                    switch (card) { case 0x1852: case 0x1561: func_ov002_021b1d84(id); break; }
                }
                id = next;
            } while (next != 0);
        }
    }
}
