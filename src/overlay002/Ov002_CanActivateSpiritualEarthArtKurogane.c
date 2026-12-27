/* Ov002_CanActivateSpiritualEarthArtKurogane: eq-check early + helper(bit0, f0, 0) != 0 tail.
 *
 *     bl helper1(bit0); cmp #0; moveq #0; popeq
 *     ldrh r1, [r4]; mov r2, #0; ldrh r0; lsl/lsr → bit0
 *     bl helper2(bit0, f0, 0); cmp #0; movne #1; moveq #0; pop
 */

struct F022039f4_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F022039f4_Self {
    unsigned short f0;
    struct F022039f4_F2 f2;
};
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountListableCards(unsigned int player, unsigned int card, unsigned int filter);

int Ov002_CanActivateSpiritualEarthArtKurogane(struct F022039f4_Self *self) {
    if (Ov002_CanSpecialSummon(self->f2.bit0) == 0) return 0;
    return Ov002_CountListableCards(self->f2.bit0, self->f0, 0) != 0;
}
