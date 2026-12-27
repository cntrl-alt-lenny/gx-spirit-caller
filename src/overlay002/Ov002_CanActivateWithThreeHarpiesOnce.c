/* Ov002_CanActivateWithThreeHarpiesOnce: C-39 — guard on helper1(bit0, &Card_IsHarpie) >= 3;
 * else tail helper2(self, arg). Pool word is a function pointer. */
typedef unsigned short u16;
struct S0220cd70 { u16 f0; u16 bit0:1; u16 rest:15; };
extern int Card_IsHarpie(int id);
extern int Ov002_CountFaceUpMonstersWhere(int player, void *fn);
extern int Ov002_CanActivateOncePerTurn(struct S0220cd70 *effect, int arg);
int Ov002_CanActivateWithThreeHarpiesOnce(struct S0220cd70 *self, int arg) {
    if (Ov002_CountFaceUpMonstersWhere(self->bit0, (void *)Card_IsHarpie) < 3) return 0;
    return Ov002_CanActivateOncePerTurn(self, arg);
}
