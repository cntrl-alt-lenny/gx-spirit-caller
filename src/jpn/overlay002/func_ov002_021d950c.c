#include "../game/ov002_duel.h"

extern void func_ov002_021d46ac(u16 a0, u16 a1, u16 a2, u16 a3);
extern int func_ov002_021bd5e8(int arg0);
extern int func_0202df24(int a, int b);
extern int func_ov002_021de390(int arg0, int arg1, int arg2, int arg3);
void func_ov002_021d950c(int a)
{
    int player, j, i;
    func_ov002_021d46ac(0x14, a, 1, 0);
    if (func_ov002_021bd5e8(0x10f4) == 0) return;
    if (func_0202df24(a, 0x10f4) != 0) return;
    for (i = 0; i < 2; i++) {
        player = data_ov002_022cf08c.turnPlayer ^ i;
        for (j = 5; j <= 10; j++) {
            if (data_ov002_022cf08c.players[player & 1].slots[j].card.id == 0x13f7 && data_ov002_022cf08c.players[player & 1].slots[j].active != 0 && !((data_ov002_022cf08c.players[player & 1].slots[j].flags >> 6) & 1)) {
                func_ov002_021de390(player, j, 0, 0);
            }
        }
    }
}
