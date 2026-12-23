#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern int func_0202e234(int x);
extern int func_ov002_021ca5bc(int arg0);
extern void func_ov002_02253458(int player, int kind, int index);




void func_ov002_0224b1e0(int player, int id, int index) {
    int old = data_ov002_022cf16c.players[player & 1].hand[index].id;
    unsigned int attr;
    if (!func_0202e234(old)) return;
    attr = func_0202b878(old);
    if (attr != func_0202b878(id)) return;
    if (!func_ov002_021ca5bc(data_ov002_022cf16c.players[player & 1].hand[index].index * 2 + data_ov002_022cf16c.players[player & 1].hand[index].player)) return;
    func_ov002_02253458(player, 11, index);
}
