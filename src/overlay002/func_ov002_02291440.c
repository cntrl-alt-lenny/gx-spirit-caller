/* func_ov002_02291440: helper(1-bit0); bool tail.
 *
 * Variant V2, size 0x28. Bool-from-helper
 * recipe + arg variant. See `docs/research/brief-228-c39-wave3-sub-shapes.md`.
 */

struct F02291440_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F02291440_Self {
    unsigned short f0;
    struct F02291440_F2 f2;
};

extern int func_ov002_022817f4(unsigned int v);

int func_ov002_02291440(struct F02291440_Self *self) {
    return func_ov002_022817f4(1 - self->f2.bit0) > 0;
}
