/* Ov002_AiUsesAnte: helper(bit0, 5); bool tail.
 *
 * Variant V3, size 0x28. Bool-from-helper
 * recipe + arg variant.
 */

struct F02294ebc_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F02294ebc_Self {
    unsigned short f0;
    struct F02294ebc_F2 f2;
};

extern int Ov002_CountInHandAtOrAboveLevel(unsigned int bit0, unsigned int k);

int Ov002_AiUsesAnte(struct F02294ebc_Self *self) {
    return Ov002_CountInHandAtOrAboveLevel(self->f2.bit0, 5) > 0;
}
