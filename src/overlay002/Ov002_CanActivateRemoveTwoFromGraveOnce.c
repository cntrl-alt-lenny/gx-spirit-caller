/* Ov002_CanActivateRemoveTwoFromGraveOnce: 2 null-checks + bool tail (E5 chain).
 *
 * Orig (0x60):
 *   bl helper1(self); cmp #0; moveq #0; popeq
 *   ldrh; bit0; mov r1, r0; bl helper2(bit0, bit0); cmp #0; moveq #0; popeq
 *   ldrh; ldrh f0; mov r2, #0; bit0; bl helper3(bit0, f0, 0)
 *   cmp #2; movge #1; movlt #0; pop
 */

struct F022070e4_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F022070e4_Self {
    unsigned short f0;
    struct F022070e4_F2 f2;
};

struct Ov002Effect;
extern int Ov002_CanActivateOncePerTurn(struct F022070e4_Self *effect, struct Ov002Effect *previous);
extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanActivateRemoveTwoFromGraveOnce(struct F022070e4_Self *self, struct Ov002Effect *arg1) {
    if (Ov002_CanActivateOncePerTurn(self, arg1) == 0) return 0;
    if (Ov002_CanRemoveFromGrave(self->f2.bit0, self->f2.bit0) == 0) return 0;
    return Ov002_CountListableCards(self->f2.bit0, self->f0, 0) >= 2;
}
