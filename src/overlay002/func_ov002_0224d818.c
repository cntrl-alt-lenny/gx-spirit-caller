#include "game/ov002_duel.h"

extern unsigned int func_0202b890(int id);
extern int func_0202e234(int x);
extern int func_ov002_021b9128(int a, int b);
extern int func_ov002_021ca5bc(int arg0);
extern void func_ov002_02253458(int a, int b, int c);

void func_ov002_0224d818(int a, int b, int c)
{
    int id = data_ov002_022cf16c.players[a & 1].hand[c].id;
    if (func_0202e234(id) == 0) return;
    if (func_ov002_021b9128(id, func_0202b890(b)) == 0) return;
    if (func_ov002_021ca5bc(data_ov002_022cf16c.players[a & 1].hand[c].index * 2 + data_ov002_022cf16c.players[a & 1].hand[c].player) == 0) return;
    func_ov002_02253458(a, 0xb, c);
}
