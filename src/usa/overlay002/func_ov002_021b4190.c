/* func_ov002_021b4190: sum the value field of every "kind<6" node in the
 * singly-linked list in the duel's nodes, starting from the u16 head
 * index players[player & 1].slots[idx].chain. Only
 * nodes whose pair equals `val` contribute. */
#include "../game/ov002_duel.h"

int func_ov002_021b4190(int player, int idx, int val) {
    int sum = 0;
    u16 head = data_ov002_022cf08c.players[player & 1].slots[idx].chain;

    if (head == 0)
        return 0;

    do {
        Ov002Node *e = &data_ov002_022cf08c.nodes[head];
        head = e->next;
        if (e->kind < 6) {
            if (e->pair == val)
                sum += e->value;
        }
    } while (head != 0);

    return sum;
}
