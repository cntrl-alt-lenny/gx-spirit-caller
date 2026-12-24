/* Ov002_CanActivateMultiplicationOfAnts: 021ff3bc-query predicate — require the query and
 * 021ca3f0(bit0, 0x1422); for f2-field6 == 0x23 gate on Ov002_CountFreeMonsterZonesFor(self, bit0)
 * (2 if >= 2, else 0), otherwise accept. */

struct Func02202b58F2 {
    unsigned short bit0 : 1;
    unsigned short pad1 : 5;
    unsigned short field6 : 6;
    unsigned short rest : 4;
};

struct Func02202b58Self {
    unsigned short pad0;
    struct Func02202b58F2 f2;
};

extern int func_ov002_021ff3bc(struct Func02202b58Self *self, int);
extern int func_ov002_021ca3f0(int bit, int code);
extern int Ov002_CountFreeMonsterZonesFor(struct Func02202b58Self *self, unsigned int bit);

int Ov002_CanActivateMultiplicationOfAnts(struct Func02202b58Self *self, int arg1) {
    if (func_ov002_021ff3bc(self, arg1) == 0)
        return 0;
    if (func_ov002_021ca3f0(self->f2.bit0, 0x1422) == 0)
        return 0;
    if (self->f2.field6 == 0x23) {
        if (Ov002_CountFreeMonsterZonesFor(self, self->f2.bit0) < 2)
            return 0;
        return 2;
    }
    return 1;
}
