/* Check for 0x12e5 in the graveyard before calling Ov002_CanActivateWithListableCard. */
#include "ov002_core.h"

extern int Ov002_FindLastInGraveById(int player, int cardId);
struct Ov002Effect;
extern int Ov002_CanActivateWithListableCard(struct Ov002Self *effect, struct Ov002Effect *arg1);

int Ov002_CanActivateRecoverFusionMaterial(struct Ov002Self *self, struct Ov002Effect *arg1) {
    if (Ov002_FindLastInGraveById(self->b0, 0x12E5) < 0)
        return 0;
    return Ov002_CanActivateWithListableCard(self, arg1);
}
