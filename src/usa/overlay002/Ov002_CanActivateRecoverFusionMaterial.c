#include "../game/ov002_effect.h"

/* Check for 0x12e5 in the graveyard before calling Ov002_CanActivateWithListableCard. */
#include "ov002_core.h"

extern int Ov002_FindLastInGraveById(int player, int cardId);
extern int Ov002_CanActivateWithListableCard(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateRecoverFusionMaterial(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_FindLastInGraveById(self->player, 0x12E5) < 0)
        return 0;
    return Ov002_CanActivateWithListableCard(self, arg1);
}
