#include "game/ov002_duel.h"

extern void func_ov002_021d479c(u16 a0, u16 a1, u16 a2, u16 a3);
extern int func_ov002_021bd6c8(int arg0);
extern int func_0202df78(int a, int b);
extern int func_ov002_021de480(int arg0, int arg1, int arg2, int arg3);
void func_ov002_021d95fc(int a)
{
    int player, j, i;
    func_ov002_021d479c(0x14, a, 1, 0);
    if (func_ov002_021bd6c8(0x10f4) == 0) return;
    if (func_0202df78(a, 0x10f4) != 0) return;
    for (i = 0; i < 2; i++) {
        player = data_ov002_022cf16c.turnPlayer ^ i;
        for (j = 5; j <= 10; j++) {
            if (data_ov002_022cf16c.players[player & 1].slots[j].card.id == 0x13f7 && data_ov002_022cf16c.players[player & 1].slots[j].active != 0 && !((data_ov002_022cf16c.players[player & 1].slots[j].flags >> 6) & 1)) {
                func_ov002_021de480(player, j, 0, 0);
            }
        }
    }
}
