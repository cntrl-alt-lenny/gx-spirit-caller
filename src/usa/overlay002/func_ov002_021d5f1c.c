#include "../game/ov002_duel.h"

extern int func_ov002_021b9dec(int a, int b);
extern unsigned int func_0202b83c(int id);
extern int func_ov002_021c92ec(int a, int b, int bit);
extern void func_ov002_021d5c18(int arg0, int arg1, int arg2, int arg3, u16 arg4);
void func_ov002_021d5f1c(int arg0, int arg1) {
    int current = data_ov002_022cf08c.players[arg0 & 1].slots[arg1].chain;
    Ov002Node *node;
    int next;
    int lo, hi;
    int owner;
    if (current == 0) return;
    do {
        node = &data_ov002_022cf08c.nodes[current];
        hi = (node->pair >> 8) & 255;
        next = node->next;
        lo = node->pair & 255;
        if (node->kind == 6 || node->kind == 7 || node->kind == 10) {
            if (data_ov002_022cf08c.players[lo & 1].slots[hi].card.id != 0 && data_ov002_022cf08c.players[lo & 1].slots[hi].active != 0 && !((data_ov002_022cf08c.players[lo & 1].slots[hi].flags >> 6) & 1)) {
                owner = -1;
                switch (func_ov002_021b9dec(lo, hi)) {
                case 0x1322: case 0x1466: case 0x169a: case 0x1877: case 0x1a9c:
                    owner = lo;
                    break;
                case 0x13ea:
                    owner = data_ov002_022cf08c.players[lo & 1].slots[hi].counter;
                    break;
                case 0x18bf: case 0x18c0: case 0x18c1: case 0x18c2:
                    if (func_ov002_021c92ec(arg0, arg1, func_0202b83c(func_ov002_021b9dec(lo, hi))) != 0)
                        owner = node->value & 1;
                    break;
                }
                if (owner >= 0) func_ov002_021d5c18(arg0, arg1, current, 5, (u16)owner);
            }
        }
        current = next;
    } while (next != 0);
}
