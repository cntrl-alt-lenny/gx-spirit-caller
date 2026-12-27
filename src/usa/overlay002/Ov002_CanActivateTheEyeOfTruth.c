/* Ov002_CanActivateTheEyeOfTruth: helper(1-bit0); bool tail.
 *
 * Variant V2, size 0x28.
 */

struct F022022f0_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F022022f0_Self {
    unsigned short f0;
    struct F022022f0_F2 f2;
};

extern int func_ov002_021c390c(unsigned int player);

int Ov002_CanActivateTheEyeOfTruth(struct F022022f0_Self *self) {
    return func_ov002_021c390c(1 - self->f2.bit0) >= 0;
}
