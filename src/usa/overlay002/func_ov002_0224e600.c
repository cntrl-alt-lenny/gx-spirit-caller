#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern int func_0202de48(int unused0);
extern int func_ov002_021c37e4(int a, int b);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224e600(int player, int unused, int idx) {
    int id = data_ov002_022cf08c.players[player & 1].hand[idx].id;
    if (func_0202e1e0(id) == 0) return;
    if (func_0202de48(id) != 0) return;
    if (func_ov002_021c37e4(player, data_ov002_022cf08c.players[player & 1].hand[idx].index * 2 + data_ov002_022cf08c.players[player & 1].hand[idx].player) != 4) return;
    if (func_ov002_021ca360(player, id) == 0) return;
    func_ov002_02253370(player, 11, idx);
}
