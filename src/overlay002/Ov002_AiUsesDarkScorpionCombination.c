/* Ov002_AiUsesDarkScorpionCombination: eq-check early + helper(bit0) != 0 tail.
 *
 *     bl helper1(1-bit0); cmp #0; moveq #0; popeq
 *     bl helper2(bit0); cmp #0; movne #1; moveq #0; pop
 */

struct F022964a0_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F022964a0_Self {
    unsigned short pad0;
    struct F022964a0_F2 f2;
};
extern int Ov002_CountMonsters(int v);
extern int Ov002_CanStillEnterBattlePhase(int bit);

int Ov002_AiUsesDarkScorpionCombination(struct F022964a0_Self *self) {
    if (Ov002_CountMonsters(1 - self->f2.bit0) == 0) return 0;
    return Ov002_CanStillEnterBattlePhase(self->f2.bit0) != 0;
}
