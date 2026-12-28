/* Ov002_CanActivateThePuppetMagicOfDarkRuler: C-39b helper1(bit0) + helper2(self,arg1) returning
 * 2 if non-zero else 0.
 *
 *   helper1(bit0); if == 0 → return 0
 *   helper2(self, arg1); return (ret != 0) ? 2 : 0
 */

struct F02204040_F2 { unsigned short bit0 : 1; unsigned short rest : 15; };
struct F02204040_Self { unsigned short f0; struct F02204040_F2 f2; };

extern int Ov002_CanSpecialSummon(int a);
struct Ov002Effect;
extern int Ov002_CanActivateWithListableCard(struct F02204040_Self *effect, struct Ov002Effect *arg1);

int Ov002_CanActivateThePuppetMagicOfDarkRuler(struct F02204040_Self *self, struct Ov002Effect *arg1) {
    if (Ov002_CanSpecialSummon(self->f2.bit0) == 0) return 0;
    return Ov002_CanActivateWithListableCard(self, arg1) != 0 ? 2 : 0;
}
