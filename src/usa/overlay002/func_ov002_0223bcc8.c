#include "ov002_core.h"

typedef unsigned short u16;

extern int Ov002_CountActiveCards(int a);
extern int Ov002_CountListableCards(int a, int f0, int c);
extern char data_ov002_022cd65c[];

int func_ov002_0223bcc8(struct Ov002Self *self) {
    u16 s2 = *(u16 *)((char *)self + 2);
    unsigned int bit14 = ((unsigned int)(s2 << 17)) >> 31;
    unsigned int xorval = self->b0 ^ bit14;

    int (*fn)(int) = (int (*)(int))Ov002_CanSpecialSummon;
    if (fn(xorval) == 0)
        return 0;

    if (Ov002_CountActiveCards(0x197a) != 0)
        return 0;

    if ((int)xorval == *(int *)(data_ov002_022cd65c + 4))
        *(int *)(data_ov002_022d008c + 0xd80) = 14;

    if (Ov002_CountListableCards(xorval, self->f0, 0) == 0)
        return 0;
    return 1;
}
