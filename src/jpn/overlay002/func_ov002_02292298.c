/* func_ov002_02292298: helper(1-bit0); bool tail.
 *
 * Variant V2, size 0x28.
 */

struct F022923a8_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F022923a8_Self {
    unsigned short f0;
    struct F022923a8_F2 f2;
};

extern int func_ov002_021c317c(unsigned int v);

int func_ov002_02292298(struct F022923a8_Self *self) {
    return func_ov002_021c317c(1 - self->f2.bit0) >= 2;
}
