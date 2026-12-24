#include "../game/ov002_duel.h"

int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3) {
    int player = arg0 & 1;
    u16 v = data_ov002_022cf08c.players[player].slots[arg1].chain;
    if (v == 0) {
        goto not_found;
    }
    do {
        Ov002Node *e = &data_ov002_022cf08c.nodes[v];
        u16 tag = e->kind;
        u16 next = e->next;
        if (tag < 6) {
            if (e->pair == arg2 && e->value == arg3) {
                return 1;
            }
        }
        v = next;
    } while (v != 0);
not_found:
    return 0;
}
