/* func_ov002_02291114: helper(self, 1-bit0); bool tail.
 *
 * Variant V4, size 0x28. Bool-from-helper
 * recipe + arg variant.
 */

struct F02291114_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F02291114_Self {
    unsigned short f0;
    struct F02291114_F2 f2;
};

extern int Ov002_CountFittingSlotsOf(struct F02291114_Self *self, unsigned int v);

int func_ov002_02291114(struct F02291114_Self *self, int unused1) {
    return Ov002_CountFittingSlotsOf(self, 1 - self->f2.bit0) > 0;
}
