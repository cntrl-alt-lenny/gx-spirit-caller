/* func_ov002_021b2b08: undo the effects that act on one slot, take every effect that came from this
 * slot out of all other slots, then clear the slot's counter and two of its flags. */
#include "../game/ov002_duel.h"

extern void func_ov002_021b1ca4(int index);
extern void func_ov002_021b1fec(int index, u16 pair, int flag);

void func_ov002_021b2b08(int player, int slot) {
    int i, j, next;
    Ov002Slot *s = &data_ov002_022cf08c.players[player & 1].slots[slot];

    if (s->card.id == 0) return;

    i = data_ov002_022cf08c.players[player & 1].slots[slot].chain;
    if (i != 0) {
        do {
            Ov002Node *node = &data_ov002_022cf08c.nodes[i];
            next = node->next;
            switch (node->kind) {
            case 2:
            case 3:
            case 7:
            case 9:
                func_ov002_021b1ca4(i);
                break;
            }
            i = next;
        } while (next != 0);
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; j <= 11; j++) {
            func_ov002_021b1fec(data_ov002_022cf08c.players[i & 1].slots[j].chain,
                                (u8)player | ((u8)slot << 8), 1);
        }
    }

    s->counter = 0;
    data_ov002_022cf08c.players[player & 1].slots[slot].flags &= ~0x20;
    data_ov002_022cf08c.players[player & 1].slots[slot].flags &= ~0x8;
}
