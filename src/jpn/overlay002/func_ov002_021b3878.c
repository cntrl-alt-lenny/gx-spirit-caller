/* func_ov002_021b3878: walk the linked list rooted at the per-player/slot
 * head slots[].chain, looking for an entry in nodes (stride 8) whose
 * kind (low nibble at +2) equals 13; return its pair (+0) field, or
 * 0xffff if the head is empty / no such entry is found. */
#include "../game/ov002_duel.h"

u16 func_ov002_021b3878(int arg0, int arg1) {
    int player = arg0 & 1;
    u16 v = data_ov002_022cf08c.players[player].slots[arg1].chain;
    if (v == 0) {
        goto not_found;
    }
    do {
        Ov002Node *e = &data_ov002_022cf08c.nodes[v];
        u16 kind = e->kind;
        u16 next = e->next;
        if (kind == 13) {
            return e->pair;
        }
        v = next;
    } while (v != 0);
not_found:
    return 0xffff;
}
