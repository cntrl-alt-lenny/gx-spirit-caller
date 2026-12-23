/* Orig shape (68 B, 17 ARM insns) identical to func_ov002_021f4be4 apart from helper2 (021d7b50 here
 * vs 021d792c there).
 */

struct Func021f84ecF2 {
    unsigned short bit0  : 1;
    unsigned short pad6  : 5;
    unsigned short tag6  : 6;
    unsigned short rest  : 4;
};

struct Func021f84ecF4 {
    unsigned short pad6   : 6;
    unsigned short field9 : 9;
    unsigned short top    : 1;
};

struct Func021f84ecSelf {
    unsigned short pad0;
    struct Func021f84ecF2 f2;
    struct Func021f84ecF4 f4;
};

extern int func_ov002_021b99c8(unsigned int bit, unsigned int field9);
extern void func_ov002_021d7b50(unsigned int bit, int n);

int func_ov002_021f83fc(struct Func021f84ecSelf *self) {
    int n = func_ov002_021b99c8(self->f2.bit0, self->f4.field9);
    if (n >= 0) {
        func_ov002_021d7b50(self->f2.bit0, n);
    }
    return 1;
}
