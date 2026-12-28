#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

extern struct { char pad[0x5b4]; int state; } gOv002_Chain;

extern int Ov002_GetTargetCopy(Ov002Effect *effect, int index);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_ResolveEffect(Ov002Effect *effect, Ov002Effect *previous);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
int Ov002_ResolveCopyGraveEffectAndRemove(Ov002Effect *self, Ov002Effect *arg1)
{
    int copy = Ov002_GetTargetCopy(self, 0);
    int index;
    int result;
    switch (gOv002_Chain.state) {
    case 0:
        if (self->unk7 != 0) {
            if (Ov002_FindInGrave(self->player, copy) >= 0) {
                (gOv002_Chain.state)++;
                return 1;
            }
        }
        return 0;
    case 1:
        self->id = gOv002_Duel.records[copy].id;
        result = Ov002_ResolveEffect(self, arg1);
        self->id = 0x1935;
        if (result != 0) return result;
        (gOv002_Chain.state)++;
        return 1;
    case 2:
        index = Ov002_FindInGrave(self->player, copy);
        if (index >= 0) {
            Ov002_QueueRemoveFromPlayByGraveCopy(self->player, &gOv002_Duel.players[self->player & 1].grave[index], 0);
        }
        gOv002_Chain.state = 0;
        return 0;
    default:
        return 0;
    }
}
