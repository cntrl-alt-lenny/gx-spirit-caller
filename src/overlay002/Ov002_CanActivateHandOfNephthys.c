/* Ov002_CanActivateHandOfNephthys: require Ov002_CanSpecialSummon(bit0),
 * then report Ov002_CanTribute(bit0, bit0, field5) nonzero (field5 = bits 5..9). */

struct Func02209e00F2 {
    unsigned short bit0 : 1;
    unsigned short field5 : 5;
    unsigned short rest : 10;
};

struct Func02209e00Self {
    unsigned short pad0;
    struct Func02209e00F2 f2;
};

extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CanTribute(unsigned int self, unsigned int player, unsigned int slot);

int Ov002_CanActivateHandOfNephthys(struct Func02209e00Self *self) {
    if (Ov002_CanSpecialSummon(self->f2.bit0) == 0)
        return 0;
    return Ov002_CanTribute(self->f2.bit0, self->f2.bit0, self->f2.field5) != 0;
}
