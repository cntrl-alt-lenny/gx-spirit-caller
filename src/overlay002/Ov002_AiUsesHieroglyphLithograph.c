/* Ov002_AiUsesHieroglyphLithograph: helper(bit0, 11, f0) ne early + helper(self, bit0) > 6.
 *
 *     bl helper1(bit0, 11, f0); cmp #0; movne #0; popne
 *     bl helper2(self, bit0); cmp #6; movgt #1; movle #0; pop
 *
 * Note: no `rsb` before helper1 — uses bit0 directly (not !bit0).
 */

struct F02292270_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F02292270_Self {
    unsigned short f0;
    struct F02292270_F2 f2;
};
extern int Ov002_SlotHasEffect(unsigned int bit, unsigned int k, unsigned int f0);
extern int func_ov002_021ff2c8(struct F02292270_Self *self, unsigned int bit);

int Ov002_AiUsesHieroglyphLithograph(struct F02292270_Self *self) {
    if (Ov002_SlotHasEffect(self->f2.bit0, 11, self->f0) != 0) return 0;
    return func_ov002_021ff2c8(self, self->f2.bit0) > 6;
}
