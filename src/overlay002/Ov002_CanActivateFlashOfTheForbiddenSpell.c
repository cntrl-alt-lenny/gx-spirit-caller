/* Ov002_CanActivateFlashOfTheForbiddenSpell: C-39 — if b6_11 == 0x23 return 1; else
 * return Ov002_CountMonsters(1 - bit0) == 5. */
typedef unsigned short u16;
struct S0220dc20 { u16 f0; u16 bit0:1; u16 b1_5:5; u16 b6_11:6; u16 b12_15:4; };
extern int Ov002_CountMonsters(int player);
int Ov002_CanActivateFlashOfTheForbiddenSpell(struct S0220dc20 *self) {
    if (self->b6_11 == 0x23) return 1;
    return Ov002_CountMonsters(1 - self->bit0) == 5;
}
