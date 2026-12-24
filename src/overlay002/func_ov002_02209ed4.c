/* func_ov002_02209ed4: require Ov002_CanSpecialSummon(bit0) and
 * Ov002_CanTribute(bit0, bit0, field5), then return 2 if Ov002_CountListableCards(bit0, f0, 0)
 * fires. */

struct Func02209ed4F2 {
    unsigned short bit0 : 1;
    unsigned short field5 : 5;
    unsigned short rest : 10;
};

struct Func02209ed4Self {
    unsigned short f0;
    struct Func02209ed4F2 f2;
};

extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CanTribute(unsigned int bit, unsigned int bit2, unsigned int field5);
extern int Ov002_CountListableCards(unsigned int bit, unsigned int f0, int z);

int func_ov002_02209ed4(struct Func02209ed4Self *self) {
    if (Ov002_CanSpecialSummon(self->f2.bit0) == 0)
        return 0;
    if (Ov002_CanTribute(self->f2.bit0, self->f2.bit0, self->f2.field5) == 0)
        return 0;
    if (Ov002_CountListableCards(self->f2.bit0, self->f0, 0) != 0)
        return 2;
    return 0;
}
