#include "../game/ov002_selection.h"

extern char data_ov002_022cf1a8[];
extern int Ov002_CountActiveCards(int a);
extern int func_ov002_02271518(int a, int b, int c);

int func_ov002_0226df48(int player)
{
    int i;
    int other;
    int zero;
    Ov002Selection *d;

    if ((*(unsigned int *)(data_ov002_022cf1a8 + (player & 1) * 0x868) >> 17) & 1) {
        return 0;
    }
    if (Ov002_CountActiveCards(0x13f2) > 0) {
        return 0;
    }
    d = &data_ov002_022cd220;
    d->player = player;
    other = 1 - player;
    i = 0;
    zero = i;
    d->flag1 = 1;
    d->count = 0;
    for (; i <= 4; i++) {
        if (func_ov002_02271518(other, i, zero) != 0) {
            return 1;
        }
    }
    return 0;
}
