#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_leave_field.h"

/* Check where the card goes before calling Ov002_CanActivateWithListableCard. */
typedef unsigned short u16;
int Ov002_CanActivateBurialFromADifferentDimension(Ov002Effect *self, Ov002Effect *arg) {
    if (Ov002_GoesToGraveByOwnerAndKind(self->player, 1) == 0) {
        return 0;
    }
    return Ov002_CanActivateWithListableCard(self, arg);
}
