/* func_ov002_02202590: 021ff2cc-query predicate — bail if 021b4124(f4, f0)
 * fires, require the query, then report Ov002_FindInGrave(bit0, f4) >= 0. */

struct Func02202680F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct Func02202680F4 {
    unsigned short pad : 6;
    unsigned short field9 : 9;
    unsigned short rest : 1;
};

struct Func02202680Self {
    unsigned short f0;
    struct Func02202680F2 f2;
    struct Func02202680F4 f4;
};

extern int func_ov002_021b4124(unsigned int f4, unsigned int f0);
extern int func_ov002_021ff2cc(struct Func02202680Self *self, int arg1);
extern int Ov002_FindInGrave(unsigned int bit, unsigned int f4);

int func_ov002_02202590(struct Func02202680Self *self, int arg1) {
    if (func_ov002_021b4124(self->f4.field9, self->f0) != 0)
        return 0;
    if (func_ov002_021ff2cc(self, arg1) == 0)
        return 0;
    return Ov002_FindInGrave(self->f2.bit0, self->f4.field9) >= 0;
}
