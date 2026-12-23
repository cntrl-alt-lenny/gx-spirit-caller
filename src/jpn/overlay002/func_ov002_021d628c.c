#include "../game/ov002_duel.h"

extern void func_ov002_021de390(int lo, int hi, int c, int d);

void func_ov002_021d628c(int player, int arg1, int c) {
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
            func_ov002_021de390(lo, hi, 0, 0);
        }
    } while (value != 0);
}
