#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"


extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_CountFittingSlots(Ov002Effect *effect);
int Ov002_CanActivateStandbyTributeForTwoTargets(Ov002Effect *self) {
    int player = self->player;
    int index;
    if (player != gOv002_Duel.turnPlayer) return 0;
    if (gOv002_Duel.phase != 1) return 0;
    index = self->slot;
    if (gOv002_Duel.players[player & 1].slots[index].active == 0) return 0;
    if (Ov002_CanTribute(player, player, index) == 0) return 0;
    if (Ov002_CountFittingSlots(self) >= 2) return 2;
    return 0;
}
