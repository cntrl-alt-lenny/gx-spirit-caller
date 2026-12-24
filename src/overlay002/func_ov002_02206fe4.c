/* func_ov002_02206fe4: helper(bit0, self->f0, 0); bool tail.
 *
 * Variant V5, size 0x2c. Bool-from-helper
 * recipe + arg variant.
 */

struct F02206fe4_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F02206fe4_Self {
    unsigned short f0;
    struct F02206fe4_F2 f2;
};

extern int Ov002_CountListableCards(unsigned int bit0, unsigned int f0, unsigned int zero);

int func_ov002_02206fe4(struct F02206fe4_Self *self) {
    return Ov002_CountListableCards(self->f2.bit0, self->f0, 0) >= 2;
}
