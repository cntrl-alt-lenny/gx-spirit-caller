/* Roll three dice and deal the opponent 100 times the sum. */
#include "ov002_core.h"

extern char data_ov002_022d0d8c[];
extern int Ov002_DealEffectDamage(int card, int side, int amount);
extern void Ov002_RequestMultipleDiceRolls(int player, int slot, int count);

int Ov002_ResolveFireDarts(struct Ov002Self *self) {
    if (CE288->f_5a8 == 0x7f) {
        goto is_7f;
    }
    if (CE288->f_5a8 != 0x80) {
        goto fail;
    }
    {
        unsigned short raw = *(unsigned short *)((char *)self + 2);
        unsigned int field = (unsigned int)(raw << 26) >> 27;
        Ov002_RequestMultipleDiceRolls(self->b0, field, 3);
        return 0x7f;
    }
is_7f:
    {
        unsigned short h0 = *(unsigned short *)(data_ov002_022d0d8c + 0xb0);
        unsigned short h1 = *(unsigned short *)(data_ov002_022d0d8c + 0xb2);
        unsigned short h2 = *(unsigned short *)(data_ov002_022d0d8c + 0xb4);
        int sum = h0 + h1 + h2;
        Ov002_DealEffectDamage((int)self, 1 - self->b0, sum * 100);
    }
fail:
    return 0;
}
