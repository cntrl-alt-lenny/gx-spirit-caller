#include "../game/ov002_effect.h"

/* Check where the card goes before calling Ov002_CanActivateWithListableCard. */
typedef unsigned short u16;
extern int Ov002_GoesToGraveByOwnerAndKind(int bit0, int k);
extern int Ov002_CanActivateWithListableCard(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateBurialFromADifferentDimension(Ov002Effect *self, Ov002Effect *arg) {
    if (Ov002_GoesToGraveByOwnerAndKind(self->player, 1) == 0) return 0;
    return Ov002_CanActivateWithListableCard(self, arg);
}
