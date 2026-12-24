#include "../game/ov002_duel.h"

extern int Ov002_DestroySlotByCardId(int lo, int hi, int c, int d);

void Ov002_DestroyLinkedSlotsByKind(int player, int arg1, int c) {
    unsigned short value = data_ov002_022cf08c.players[player & 1].slots[arg1].chain;

    if (value == 0) {
        return;
    }
    do {
        Ov002Node *node = &data_ov002_022cf08c.nodes[value];
        value = node->next;
        if (c == node->kind) {
            int lo = node->pair & 0xff;
            int hi = (node->pair >> 8) & 0xff;
            Ov002_DestroySlotByCardId(lo, hi, 0, 0);
        }
    } while (value != 0);
}
