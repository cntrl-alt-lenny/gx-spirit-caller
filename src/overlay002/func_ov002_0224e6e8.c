#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_0202de9c(int unused0);
extern int func_ov002_021c38c4(int a, int b);
extern int func_ov002_021ca440(int arg0, int arg1);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224e6e8(int player, int unused, int idx) {
    int id = data_ov002_022cf16c.players[player & 1].hand[idx].id;
    if (func_0202e234(id) == 0) return;
    if (func_0202de9c(id) != 0) return;
    if (func_ov002_021c38c4(player, data_ov002_022cf16c.players[player & 1].hand[idx].index * 2 + data_ov002_022cf16c.players[player & 1].hand[idx].player) != 4) return;
    if (func_ov002_021ca440(player, id) == 0) return;
    func_ov002_02253458(player, 11, idx);
}
