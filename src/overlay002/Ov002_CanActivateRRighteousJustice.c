/* Ov002_CanActivateRRighteousJustice: C-39 — r = helper1(bit0, &Card_IsElementalHero); if r
 * and pre(self) >= r, return 2; else 0. Pool word is a function ptr. */
typedef unsigned short u16;
struct S0220c9fc { u16 f0; u16 bit0:1; u16 rest:15; };
extern int Card_IsElementalHero(int id);
extern int Ov002_CountFaceUpMonstersWhere(int player, void *fn);
extern int Ov002_CountFittingSlots(struct S0220c9fc *effect);
int Ov002_CanActivateRRighteousJustice(struct S0220c9fc *self) {
    int r = Ov002_CountFaceUpMonstersWhere(self->bit0, (void *)Card_IsElementalHero);
    if (r != 0) {
        if (Ov002_CountFittingSlots(self) >= r) return 2;
    }
    return 0;
}
