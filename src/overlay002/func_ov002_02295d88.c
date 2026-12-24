/* func_ov002_02295d88: helper(!bit0, 0, 1) == 0 + helper(self, !bit0) != 0.
 *
 *     bl helper1(!bit0, 0, 1); cmp #0; moveq #0; popeq
 *     bl helper2(self, !bit0); cmp #0; movne #1; moveq #0; pop
 */

struct F02295d88_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F02295d88_Self {
    unsigned short pad0;
    struct F02295d88_F2 f2;
};
extern int Ov002_CountMonstersByFaceAndPosition(unsigned int v, unsigned int z, unsigned int k);
extern int Ov002_CountFittingSlotsOf(struct F02295d88_Self *self, unsigned int v);

int func_ov002_02295d88(struct F02295d88_Self *self) {
    if (Ov002_CountMonstersByFaceAndPosition(1 - self->f2.bit0, 0, 1) == 0) return 0;
    return Ov002_CountFittingSlotsOf(self, 1 - self->f2.bit0) != 0;
}
