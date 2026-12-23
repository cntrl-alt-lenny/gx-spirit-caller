#include "../game/ov002_duel.h"

extern int func_ov002_021babc8(int a0, int a1, int a2);
extern int func_ov002_021bbe70(int arg0);
extern void func_ov002_021df53c(int arg0, int arg1, int idx);
extern int func_ov002_021d6780(int a, int b, int c, int d, int e, int f);
extern void func_ov002_021e2ca4(int arg0, int arg1, int arg2, int arg3);

int func_ov002_022669f0(int a) {
    unsigned int i;
    for (i = data_ov002_022cf08c.scanIndex; i <= 4; i = ++data_ov002_022cf08c.scanIndex) {
        if (func_ov002_021babc8(a, i, 0x1338) && func_ov002_021bbe70(a) == 1) {
            Ov002Slot *p = &data_ov002_022cf08c.players[a & 1].slots[i];
            func_ov002_021df53c(a, i, p->card.index * 2 + p->card.player);
            if (data_ov002_022cf08c.players[a & 1].slots[i].value == 0)
                func_ov002_021d6780(a, i, 0, 0, 0x1338, 0);
            func_ov002_021e2ca4(a, i, 0x15, 1);
            data_ov002_022cf08c.scanIndex++;
            return 0;
        }
    }
    return 1;
}
