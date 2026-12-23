#include "../game/ov002_duel.h"

void func_ov002_021b2c6c(int a, int b, int index, int kind, int value)
{
    Ov002Node *n = &data_ov002_022cf08c.nodes[index];
    if (kind == 0) {
        n->unk2 = 0;
        n->pair = 0;
        kind = 1;
    } else if (n->kind >= 6 && kind < 6) {
        int owner = (unsigned char)n->pair;
        int card = (n->pair >> 8) & 0xff;
        n->pair = data_ov002_022cf08c.players[owner & 1].slots[card].card.id;
    }
    n->kind = (u16)kind;
    n->value = value;
}
