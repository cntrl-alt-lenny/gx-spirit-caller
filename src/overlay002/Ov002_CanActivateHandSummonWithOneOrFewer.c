/* Ov002_CanActivateHandSummonWithOneOrFewer: C-39 — guard on bits 18-19 of the int at +0x14,
 * then helper1(bit0) <= 1, then tail helper2(self, arg). */
typedef unsigned short u16;
struct S0220a434 {
    u16 f0; u16 bit0:1; u16 rest:15;
    char _4[0x14 - 4];
    unsigned int lo18:18; unsigned int b18_19:2; unsigned int hi12:12;
};
extern int Ov002_CountMonsters(int player);
struct Ov002Effect;
extern int Ov002_CanActivateWithHandAndSummonPermission(struct S0220a434 *effect, struct Ov002Effect *arg);
int Ov002_CanActivateHandSummonWithOneOrFewer(struct S0220a434 *self, struct Ov002Effect *arg) {
    if (self->b18_19 != 0) return 0;
    if (Ov002_CountMonsters(self->bit0) > 1) return 0;
    return Ov002_CanActivateWithHandAndSummonPermission(self, arg);
}
