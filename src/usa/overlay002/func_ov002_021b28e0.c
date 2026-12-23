#include "../game/ov002_duel.h"

extern void func_ov002_021b1ca4(int id);
void func_ov002_021b28e0(void)
{
    int i;
    Ov002Node *n = &data_ov002_022cf08c.nodes[1];
    for (i = 1; i < 256; i++, n++) {
        if (n->kind == 8) {
            int owner = (unsigned char)n->pair;
            int index = (n->pair >> 8) & 0xff;
            unsigned int card = data_ov002_022cf08c.players[owner & 1].slots[index].card.id;
            switch (card) {
            case 0x1505:
            case 0x1644:
            case 0x1843:
            case 0x1958:
            case 0x1a4e:
            case 0x1a79:
                func_ov002_021b1ca4(i);
                break;
            }
        }
    }
}
