#include "game/ov002_duel.h"

extern int func_ov002_021b3ecc(int arg0, int arg1, int arg2);
extern void func_ov002_021d479c(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);

int func_ov002_02264f00(int player, int code, int value) {
    unsigned int index;
    if (func_ov002_021b3ecc(player, 11, code) != 0) {
        index = data_ov002_022cf16c.players[player & 1].slots[11].chain;
        while (index != 0) {
            Ov002Node *entry = &data_ov002_022cf16c.nodes[index];
            index = entry->next;
            if (entry->kind == 1 && entry->pair == code) {
                func_ov002_021d479c((player ? 0x8000 : 0) | 0x3b, code, 1, value - entry->unk2High);
            }
        }
    }
    return 1;
}
