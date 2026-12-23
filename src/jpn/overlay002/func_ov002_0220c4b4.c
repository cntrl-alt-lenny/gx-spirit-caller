/* func_ov002_0220c4b4: 021ff2cc-query predicate — bail if 021bce20(bit0) or
 * 021bb82c(bit0, f0) fire, else return the 021ff2cc(self, arg1) query. */

struct Func0220c5a4F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct Func0220c5a4Self {
    unsigned short f0;
    struct Func0220c5a4F2 f2;
};

extern int func_ov002_021bce20(unsigned int bit);
extern int func_ov002_021bb82c(int player, int id);
extern int func_ov002_021ff2cc(struct Func0220c5a4Self *self, int arg1);

int func_ov002_0220c4b4(struct Func0220c5a4Self *self, int arg1) {
    if (func_ov002_021bce20(self->f2.bit0) != 0)
        return 0;
    if (func_ov002_021bb82c(self->f2.bit0, self->f0) != 0)
        return 0;
    return func_ov002_021ff2cc(self, arg1);
}
