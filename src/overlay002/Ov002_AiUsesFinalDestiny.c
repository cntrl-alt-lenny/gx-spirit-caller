/* Ov002_AiUsesFinalDestiny: single-arg helper, signed bool.
 *
 * Variant V0, size 0x24. Bool-from-helper
 * recipe + arg variant.
 */

struct F02292b88_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F02292b88_Self {
    unsigned short f0;
    struct F02292b88_F2 f2;
};

extern int func_ov002_02280980(unsigned int bit0);

int Ov002_AiUsesFinalDestiny(struct F02292b88_Self *self) {
    return func_ov002_02280980(self->f2.bit0) < 0;
}
