/* Ov002_CanActivateHumanWaveTactics: 021ff3bc-query predicate — require Ov002_SlotHasEffect(bit0,
 * 11,
 * f0) and the cf17c per-player count slot, then return the 021ff3bc(self,
 * arg1) query. */

struct Func022087f8F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct Func022087f8Self {
    unsigned short f0;
    struct Func022087f8F2 f2;
};

extern int Ov002_SlotHasEffect(unsigned int bit, int kind, unsigned int f0);
extern char data_ov002_022cf17c[];
extern int func_ov002_021ff3bc(struct Func022087f8Self *self, int arg1);

int Ov002_CanActivateHumanWaveTactics(struct Func022087f8Self *self, int arg1) {
    if (Ov002_SlotHasEffect(self->f2.bit0, 11, self->f0) == 0)
        return 0;
    if (*(int *)(data_ov002_022cf17c + (self->f2.bit0 & 1) * 0x868) == 0)
        return 0;
    return func_ov002_021ff3bc(self, arg1);
}
