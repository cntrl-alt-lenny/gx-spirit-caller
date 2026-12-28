/* Ov002_StartOptionalRemoveSelfFromGrave: guard Ov002_CanRemoveSelfForSummon(self,arg1)==0 -> -1; kind =
 * Ov002_StartOptionalActivation(self,arg1); if kind==1, resolve an index via
 * Ov002_FindInGrave and forward it to Ov002_QueueRemoveFromPlayByGraveCopy (same template as
 * the already-shipped Ov002_StartRemoveSelfFromGrave). Return kind. */
#include "ov002_core.h"

struct Ov002F93a0Self {
    char _pad0[2];
    unsigned short f2_b0 : 1;
    unsigned short : 15;
    unsigned short f_4;
};

extern int Ov002_CanRemoveSelfForSummon(struct Ov002F93a0Self *self);
struct Ov002Effect;
extern int Ov002_StartOptionalActivation(struct Ov002F93a0Self *effect, struct Ov002Effect *previous);
extern int Ov002_FindInGrave(int player, int copy);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);

int Ov002_StartOptionalRemoveSelfFromGrave(struct Ov002F93a0Self *self, struct Ov002Effect *arg1) {
    int kind;
    if (Ov002_CanRemoveSelfForSummon(self) == 0)
        return -1;
    kind = Ov002_StartOptionalActivation(self, arg1);
    if (kind == 1) {
        int idx = Ov002_FindInGrave(self->f2_b0, ((unsigned)(self->f_4 << 17)) >> 23);
        char *ptr = gOv002_Duel + (self->f2_b0 & 1) * 0x868 + 0x18 + 0x400 + idx * 4;
        Ov002_QueueRemoveFromPlayByGraveCopy(self->f2_b0, ptr, 0);
    }
    return kind;
}
