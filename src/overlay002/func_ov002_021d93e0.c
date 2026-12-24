#include "game/ov002_duel.h"

extern int func_ov002_021b9ecc(int, int);
extern int func_020312a0();
extern void func_ov002_021d479c(u16 a, u16 b, u16 c, int d);

void func_ov002_021d93e0(int a, int b, int c)
{
    int v;

    func_ov002_021b9ecc(a, b);
    if (func_020312a0() == 0) {
        return;
    }
    v = data_ov002_022cf16c.players[a & 1].slots[b].counter;
    if (c > 0) {
        func_ov002_021d479c((a != 0 ? 0x8000 : 0) | 0x3c, b, (short)c, 1);
    } else if (v > 0) {
        func_ov002_021d479c((a != 0 ? 0x8000 : 0) | 0x3c, b, (short)c, 1);
    }
}
