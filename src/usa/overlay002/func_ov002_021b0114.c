#include "../game/ov002_duel.h"

struct T { int a; int b; };

extern struct T data_ov002_022cd65c;
extern void func_ov002_021d46ac(unsigned short a, unsigned short b, unsigned short c, unsigned short d);

void func_ov002_021b0114(int arg0) {
    int v;
    int cur;
    unsigned short z;
    if (data_ov002_022cf08c.over != 0) {
        return;
    }
    data_ov002_022cf08c.over = 1;
    v = 1;
    z = 0;
    cur = data_ov002_022cd65c.b;
    if (arg0 == cur) {
        v = 2;
    }
    data_ov002_022cf08c.winner = v;
    func_ov002_021d46ac((unsigned short)((arg0 != 0 ? 0x8000 : 0) | 0x23), 0xb, z, z);
}
