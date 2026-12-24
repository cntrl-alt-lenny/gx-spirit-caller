#include "../game/ov002_duel.h"

extern int func_ov002_021b9dec(int, int);
extern int func_0203124c();
extern void func_ov002_021d46ac(u16 a, u16 b, u16 c, int d);

void func_ov002_021d92f0(int a, int b, int c)
{
    int v;

    func_ov002_021b9dec(a, b);
    if (func_0203124c() == 0) {
        return;
    }
    v = data_ov002_022cf08c.players[a & 1].slots[b].counter;
    if (c > 0) {
        func_ov002_021d46ac((a != 0 ? 0x8000 : 0) | 0x3c, b, (short)c, 1);
    } else if (v > 0) {
        func_ov002_021d46ac((a != 0 ? 0x8000 : 0) | 0x3c, b, (short)c, 1);
    }
}
