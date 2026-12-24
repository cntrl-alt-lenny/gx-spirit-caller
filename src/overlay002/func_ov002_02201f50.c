/* func_ov002_02201f50: lt-5 early-return + helper(bit0, f0, 0) != 0 tail.
 *
 *     bl helper1(bit0); cmp #5; movlt #0; poplt
 *     ldrh r1, [r4]; mov r2, #0; ldrh r0; lsl/lsr → bit0
 *     bl helper2(bit0, f0, 0); cmp #0; movne #1; moveq #0; pop
 */

struct F02201f50_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F02201f50_Self {
    unsigned short f0;
    struct F02201f50_F2 f2;
};
extern int Ov002_CountMonstersInGrave(unsigned int bit);
extern int Ov002_CountListableCards(unsigned int bit, unsigned int f0, unsigned int z);

int func_ov002_02201f50(struct F02201f50_Self *self) {
    if (Ov002_CountMonstersInGrave(self->f2.bit0) < 5) return 0;
    return Ov002_CountListableCards(self->f2.bit0, self->f0, 0) != 0;
}
