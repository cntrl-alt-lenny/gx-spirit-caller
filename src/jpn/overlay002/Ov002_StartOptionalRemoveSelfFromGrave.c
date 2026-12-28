#include "../game/ov002_effect.h"

#include "../game/ov002_duel.h"

extern int Ov002_CanRemoveSelfForSummon(Ov002Effect *effect);
extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_FindInGrave(int player, int copy);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);

int Ov002_StartOptionalRemoveSelfFromGrave(Ov002Effect *self, Ov002Effect *previous) {
    int result;
    if (Ov002_CanRemoveSelfForSummon(self) == 0) {
        return -1;
    }
    result = Ov002_StartOptionalActivation(self, previous);
    if (result == 1) {
        int graveIndex = Ov002_FindInGrave(self->player, self->copy);
        Ov002CardWord *card = &gOv002_Duel.players[self->player & 1].grave[graveIndex];
        Ov002_QueueRemoveFromPlayByGraveCopy(self->player, card, 0);
    }
    return result;
}
