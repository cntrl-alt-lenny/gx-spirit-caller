#include "../game/ov002_duel.h"

extern int func_0202df24(int a, int b);
extern void func_ov002_021df5e4(int arg0, int arg1);
extern int func_ov002_021df848(int side, int amount, int check, int card);
extern int func_ov002_021d5b60(int arg0, int arg1, int unused2, int unused3);
void func_ov002_02256e50(int card)
{
    int i, side;
    unsigned int index;
    Ov002Node *entry;
    for (i = 0; i < 2; i++) {
        side = data_ov002_022cf08c.turnPlayer ^ i;
        index = data_ov002_022cf08c.players[side & 1].slots[11].chain;
        while (index != 0) {
            entry = &data_ov002_022cf08c.nodes[index];
            index = entry->next;
            if (entry->kind == 1 && entry->pair == 0x1a9d && func_0202df24(entry->value, card) != 0) {
                func_ov002_021df5e4(side, 0x1a9d);
                func_ov002_021df848(side, 1000, 0, 0x1a9d);
                func_ov002_021d5b60(side, 11, 0x1a9d, entry->value);
            }
        }
    }
}
