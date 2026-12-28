#include "../game/ov002_effect.h"

/* Ov002_StartOptionalRemoveSelfFromGrave: guard Ov002_CanRemoveSelfForSummon(self,arg1)==0 -> -1; kind =
 * Ov002_StartOptionalActivation(self,arg1); if kind==1, resolve an index via
 * Ov002_FindInGrave and forward it to Ov002_QueueRemoveFromPlayByGraveCopy (same template as
 * the already-shipped Ov002_StartRemoveSelfFromGrave). Return kind. */
#include "ov002_core.h"

extern int Ov002_CanRemoveSelfForSummon(Ov002Effect *effect);
extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_FindInGrave(int player, int copy);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);

int Ov002_StartOptionalRemoveSelfFromGrave(Ov002Effect *self, Ov002Effect *arg1) {
    int kind;
    if (Ov002_CanRemoveSelfForSummon(self) == 0)
        return -1;
    kind = Ov002_StartOptionalActivation(self, arg1);
    if (kind == 1) {
        int idx = Ov002_FindInGrave(self->player, ((unsigned)(self->copyFlags << 17)) >> 23);
        char *ptr = gOv002_Duel + (self->player & 1) * 0x868 + 0x18 + 0x400 + idx * 4;
        Ov002_QueueRemoveFromPlayByGraveCopy(self->player, ptr, 0);
    }
    return kind;
}
