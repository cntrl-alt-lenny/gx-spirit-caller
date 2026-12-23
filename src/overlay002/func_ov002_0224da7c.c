#include "game/ov002_duel.h"

extern int func_0202df78(int a, int b);
extern int func_ov002_021ca5bc(int arg0);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224da7c(int player, int arg1, int idx) {
    if (func_0202df78(data_ov002_022cf16c.players[player & 1].hand[idx].id, 0x12ec) == 0) return;
    if (func_ov002_021ca5bc(data_ov002_022cf16c.players[player & 1].hand[idx].index * 2 + data_ov002_022cf16c.players[player & 1].hand[idx].player) == 0) return;
    func_ov002_02253458(player, 0xb, idx);
}
