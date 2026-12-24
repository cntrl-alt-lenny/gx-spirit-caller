/* Ov002_AiUsesFeatherShot: eq-check early + helper(bit0, 1) >= 2 tail.
 *
 *     bl helper1(bit0); cmp #0; moveq #0; popeq
 *     bl helper2(bit0, 1); cmp #2; movge #1; movlt #0; pop
 */

struct F02296a78_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F02296a78_Self {
    unsigned short pad0;
    struct F02296a78_F2 f2;
};
extern int Ov002_CanStillEnterBattlePhase(int bit);
extern int Ov002_CountMonstersByPosition(unsigned int bit, unsigned int k);

int Ov002_AiUsesFeatherShot(struct F02296a78_Self *self) {
    if (Ov002_CanStillEnterBattlePhase(self->f2.bit0) == 0) return 0;
    return Ov002_CountMonstersByPosition(self->f2.bit0, 1) >= 2;
}
