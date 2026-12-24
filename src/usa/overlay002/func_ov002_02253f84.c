#include "../game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
void func_ov002_02253f84(int a, int b)
{
    int i, player, j;
    Ov002Slot *p;
    for (i = 0; i < 2; i++) {
        player = data_ov002_022cf08c.turnPlayer ^ i;
        p = data_ov002_022cf08c.players[player & 1].slots;
        for (j = 0; j < 5; j++) {
            if ((player != a || j != b) && Ov002_IsCardActiveAt(player, j, 0x104c)) {
                func_ov002_021e2fc4(((player << 31) & 0x80000000) | 0x200000 | (((u32)j << 16) & 0x1f0000) | 0x104c,
                    (unsigned short)(p->card.index * 2 + p->card.player), 0);
            }
            p++;
        }
    }
}
