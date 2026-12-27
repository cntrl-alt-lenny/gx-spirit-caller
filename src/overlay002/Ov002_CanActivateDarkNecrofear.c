typedef unsigned short u16;

struct S022037dc {
    u16 f0;
    u16 bit0 : 1;
    u16 b1_5 : 5;
    u16 b6_11 : 6;
    u16 b12_13 : 2;
    u16 b14_15 : 2;
    u16 f4lo6 : 6;
    u16 f4b6_14 : 9;
    u16 f4b15 : 1;
};

extern int Ov002_FindFreeSpellZone(unsigned int self);
extern int Ov002_FindInGrave(unsigned int player, unsigned int copy);

int Ov002_CanActivateDarkNecrofear(struct S022037dc *self) {
    if (self->b12_13 != 2) return 0;
    if (Ov002_FindFreeSpellZone(self->bit0) < 0) return 0;
    return Ov002_FindInGrave(self->bit0, self->f4b6_14) >= 0;
}
