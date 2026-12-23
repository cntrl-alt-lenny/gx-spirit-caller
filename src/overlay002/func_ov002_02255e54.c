#include "game/ov002_duel.h"

extern int func_ov002_021b4054(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021b9aa8(int a, int b);
extern int func_ov002_021d5c50(int arg0, int arg1, int unused2, int unused3);
extern void func_ov002_021df6d4(int arg0, int arg1);
extern void func_ov002_021e2550(int self, int a, int b, int c);
int func_ov002_02255e54(void)
{
    int result = 0;
    int player;
    u32 node;
    Ov002Node *p;
    int index;
    int i;
    for (i = 0; i < 2; i++) {
        player = data_ov002_022cf16c.turnPlayer ^ i;
        if (func_ov002_021b4054(player, 11, 0x123b, 2)) {
            node = data_ov002_022cf16c.players[player & 1].slots[11].chain;
            while (node != 0) {
                p = &data_ov002_022cf16c.nodes[node];
                node = p->next;
                if (p->kind == 2 && p->pair == 0x123b) {
                    index = func_ov002_021b9aa8(player, p->value);
                    if (index >= 0) {
                        if (result == 0) {
                            func_ov002_021df6d4(1 - player, 0x123b);
                        }
                        func_ov002_021e2550(player, index, (int)&data_ov002_022cf16c.players[player & 1].hand[index], 1);
                        result = 1;
                    }
                    func_ov002_021d5c50(player, 11, 0x123b, p->value);
                }
            }
        }
    }
    return result;
}
