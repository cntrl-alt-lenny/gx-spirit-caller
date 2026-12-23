/* func_ov002_02291ed8: helper(1-bit0); bool tail.
 *
 * Variant V2, size 0x28. Bool-from-helper
 * recipe + arg variant. See `docs/research/brief-228-c39-wave3-sub-shapes.md`.
 */

struct F02291ed8_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F02291ed8_Self {
    unsigned short f0;
    struct F02291ed8_F2 f2;
};

extern int func_ov002_021bc618(unsigned int v);

int func_ov002_02291ed8(struct F02291ed8_Self *self) {
    return func_ov002_021bc618(1 - self->f2.bit0) >= 2;
}
