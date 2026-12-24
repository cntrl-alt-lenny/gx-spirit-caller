#include "game/ov002_duel.h"

extern int func_ov002_021baca8(int a0, int a1, int a2);
extern int func_ov002_021b4054(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_021df62c(int arg0, int arg1, int idx);
extern int func_ov002_021b9ecc(int a0, int a1);
extern void func_ov002_021d59cc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
int func_ov002_022674d0(int a) {
    unsigned int i;
    i = data_ov002_022cf16c.scanIndex;
    while (i <= 4) {
        if (func_ov002_021baca8(a, i, 0x13b2) != 0 &&
            func_ov002_021b4054(a, i, 0x13b2, 2) != 0) {
            Ov002Slot *e = &data_ov002_022cf16c.players[a & 1].slots[i];
            func_ov002_021df62c(a, i, e->card.index * 2 + e->card.player);
            func_ov002_021d59cc(a, i, (unsigned short)func_ov002_021b9ecc(a, i), 3, 1);
            ++data_ov002_022cf16c.scanIndex;
            return 0;
        }
        i = ++data_ov002_022cf16c.scanIndex;
    }
    return 1;
}
