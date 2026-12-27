/* Ov002_CanActivateSpatialCollapse: helper(!bit0)>5 early + helper(bit0)<=5 tail.
 *
 *     bl helper(1-bit0); cmp r0, #5; movgt #0; popgt
 *     bl helper(bit0); cmp r0, #5; movle #1; movgt #0; pop
 *
 * if (helper(1-bit0) > 5) return 0; return helper(bit0) <= 5;
 */

struct F022077d0_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F022077d0_Self {
    unsigned short pad0;
    struct F022077d0_F2 f2;
};
extern int Ov002_CountFieldCardsIncludingBattle(unsigned int player);

int Ov002_CanActivateSpatialCollapse(struct F022077d0_Self *self) {
    if (Ov002_CountFieldCardsIncludingBattle(1 - self->f2.bit0) > 5) return 0;
    return Ov002_CountFieldCardsIncludingBattle(self->f2.bit0) <= 5;
}
