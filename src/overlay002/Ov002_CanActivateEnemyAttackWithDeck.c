/* Ov002_CanActivateEnemyAttackWithDeck: C-39f bit-0-indexed table lookup (gotcha 14).
 * 3-arg/2-arg helper keeps self+arg1 live -> index to ip/r2/r3;
 * explicit (bit0 & 1) reproduces the redundant `and #1`.
 */
typedef unsigned short u16;
struct S0220e108 { u16 f0; u16 bit0:1; u16 rest:15; };
extern char gOv002_Duel_DeckCount[];
struct Ov002Effect;
extern int Ov002_CanActivateOnOpposingAttack(struct S0220e108 *effect, struct Ov002Effect *arg1);
int Ov002_CanActivateEnemyAttackWithDeck(struct S0220e108 *self, struct Ov002Effect *arg1) {
    unsigned int v = *(unsigned int *)(gOv002_Duel_DeckCount + (self->bit0 & 1) * 0x868);
    if (v == 0) return 0;
    return Ov002_CanActivateOnOpposingAttack(self, arg1);
}
