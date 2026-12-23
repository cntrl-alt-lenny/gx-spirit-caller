#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern int func_0202e1e0(int x);
extern int func_ov002_021ca4dc(int arg0);
extern void func_ov002_02253370(int player, int kind, int index);




void func_ov002_0224b0f8(int player, int id, int index) {
    int old = data_ov002_022cf08c.players[player & 1].hand[index].id;
    unsigned int attr;
    if (!func_0202e1e0(old)) return;
    attr = func_0202b824(old);
    if (attr != func_0202b824(id)) return;
    if (!func_ov002_021ca4dc(data_ov002_022cf08c.players[player & 1].hand[index].index * 2 + data_ov002_022cf08c.players[player & 1].hand[index].player)) return;
    func_ov002_02253370(player, 11, index);
}
