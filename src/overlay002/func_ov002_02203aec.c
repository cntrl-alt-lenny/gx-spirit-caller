/* func_ov002_02203aec: helper(bit0, self->f0, 0); bool tail.
 *
 * Variant V5, size 0x2c. Bool-from-helper
 * recipe + arg variant.
 */

struct F02203aec_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F02203aec_Self {
    unsigned short f0;
    struct F02203aec_F2 f2;
};

extern int Ov002_CountListableCards(unsigned int bit0, unsigned int f0, unsigned int zero);

int func_ov002_02203aec(struct F02203aec_Self *self) {
    return Ov002_CountListableCards(self->f2.bit0, self->f0, 0) >= 2;
}
