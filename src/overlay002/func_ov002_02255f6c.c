#include "game/ov002_duel.h"

extern int func_ov002_021b4054(int arg0, int arg1, int arg2, int arg3);
/* Defined with u32 parameters; declared int here, as in func_ov002_021d2140.c,
 * because this caller only matches without the int to u32 conversion. */
extern int func_ov002_021b9aa8(int a, int b);
extern int func_ov002_021d5c50(int arg0, int arg1, int unused2, int unused3);
extern void func_ov002_021df6d4(int arg0, int arg1);
/* This caller passes a player number and a card pointer through the thunk. */
extern void func_ov002_021e2550(int self, int a, Ov002CardWord *b, int c);

int func_ov002_02255f6c(void)
{
    int result, i, side;
    int index;
    Ov002Node *node;
    int slot;

    result = 0;
    for (i = 0; i < 2; i++) {
        side = data_ov002_022cf16c.turnPlayer ^ i;
        if (!func_ov002_021b4054(side, 11, 0x188c, 2))
            continue;
        index = data_ov002_022cf16c.players[side & 1].slots[11].chain;
        while (index) {
            node = &data_ov002_022cf16c.nodes[index];
            index = node->next;
            if (node->kind != 2 || node->pair != 0x188c)
                continue;
            slot = func_ov002_021b9aa8(side, node->value);
            if (slot >= 0) {
                if (!result)
                    func_ov002_021df6d4(1 - side, 0x188c);
                func_ov002_021e2550(side, slot, &data_ov002_022cf16c.players[side & 1].hand[slot], 1);
                result = 1;
            }
            func_ov002_021d5c50(side, 11, 0x188c, node->value);
        }
    }
    return result;
}
