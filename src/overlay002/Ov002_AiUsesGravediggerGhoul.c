/* Ov002_AiUsesGravediggerGhoul: helper(1-bit0); bool tail.
 *
 * Variant V2, size 0x28. Bool-from-helper
 * recipe + arg variant.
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

extern int Ov002_CountMonstersInGrave(unsigned int v);

int Ov002_AiUsesGravediggerGhoul(struct F022923a8_Self *self) {
    return Ov002_CountMonstersInGrave(1 - self->f2.bit0) >= 2;
}
