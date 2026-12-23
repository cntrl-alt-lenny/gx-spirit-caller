#include "../game/ov002_duel.h"

extern unsigned int func_0202b83c(int id);
extern int func_0202e1e0(int x);
extern int func_ov002_021b9048(int a, int b);
extern int func_ov002_021ca4dc(int arg0);
extern void func_ov002_02253370(int a, int b, int c);

void func_ov002_0224d730(int a, int b, int c)
{
    int id = data_ov002_022cf08c.players[a & 1].hand[c].id;
    if (func_0202e1e0(id) == 0) return;
    if (func_ov002_021b9048(id, func_0202b83c(b)) == 0) return;
    if (func_ov002_021ca4dc(data_ov002_022cf08c.players[a & 1].hand[c].index * 2 + data_ov002_022cf08c.players[a & 1].hand[c].player) == 0) return;
    func_ov002_02253370(a, 0xb, c);
}
