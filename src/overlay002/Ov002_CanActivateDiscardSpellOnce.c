/* Ov002_CanActivateDiscardSpellOnce: C-39 — 5-arg helper (stack arg 1) gated, then
 * tail helper2(self, arg). */
typedef unsigned short u16;
struct S010 { u16 f0; u16 bit0:1; u16 rest:15; u16 f4lo6:6; u16 b6_14:9; u16 f4b15:1; };
extern int Ov002_HasDiscardCostCards(int player, int count, int excludedCopy, int monstersOnly,
        int spellsOnly);
struct Ov002Effect;
extern int Ov002_CanActivateOncePerTurn(struct S010 *effect, struct Ov002Effect *arg);
int Ov002_CanActivateDiscardSpellOnce(struct S010 *self, struct Ov002Effect *arg) {
    if (Ov002_HasDiscardCostCards(self->bit0, 1, self->b6_14, 0, 1) == 0) return 0;
    return Ov002_CanActivateOncePerTurn(self, arg);
}
