#include "ov002_core.h"

extern int Ov002_CountActiveCards(int a);
extern int Ov002_SlotHasEffect(int a, int b, int c);
extern int Ov002_CountActiveCardsOf(int a, int b, int c);
extern void func_ov002_0226ae0c(int a, int b);

int func_ov002_02265130(int arg0) {
    if (Ov002_CountActiveCards(0x1401) != 0)
        goto ret1;

    {
    int r4 = 6;
    if (Ov002_SlotHasEffect(arg0, 0xb, 0x159f) != 0)
        r4 = 7;

    if (Ov002_CountActiveCardsOf(1 - arg0, 0x1800, -1) != 0)
        r4 = 5;

    int off = (arg0 & 1) * 0x868;
    unsigned int count = *(unsigned int *)((char *)data_ov002_022cf178 + off);
    if (count <= (unsigned int)r4)
        goto ret1;

    func_ov002_0226ae0c(arg0, count - r4);
    return 0;
    }
ret1:
    return 1;
}
