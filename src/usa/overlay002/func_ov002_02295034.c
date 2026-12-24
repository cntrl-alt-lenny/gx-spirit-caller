/* func_ov002_02295034: int n = helper1(self); helper2(bit0, f0, n) <CMP> N.
 *
 * Variant Shape_alpha, size 0x34.
 */

struct F02295144_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F02295144_Self {
    unsigned short f0;
    struct F02295144_F2 f2;
};

extern int func_ov002_0223f5dc(struct F02295144_Self *self);
extern int Ov002_CountListableCards(unsigned int bit0, unsigned int f0, int n);

int func_ov002_02295034(struct F02295144_Self *self) {
    int n = func_ov002_0223f5dc(self);
    return Ov002_CountListableCards(self->f2.bit0, self->f0, n) >= 2;
}
