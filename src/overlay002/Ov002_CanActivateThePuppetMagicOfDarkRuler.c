#include "game/ov002_effect.h"

/* Ov002_CanActivateThePuppetMagicOfDarkRuler: C-39b helper1(bit0) + helper2(self,arg1) returning
 * 2 if non-zero else 0.
 *
 *   helper1(bit0); if == 0 → return 0
 *   helper2(self, arg1); return (ret != 0) ? 2 : 0
 */

extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CanActivateWithListableCard(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateThePuppetMagicOfDarkRuler(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_CanSpecialSummon(self->player) == 0) return 0;
    return Ov002_CanActivateWithListableCard(self, arg1) != 0 ? 2 : 0;
}
