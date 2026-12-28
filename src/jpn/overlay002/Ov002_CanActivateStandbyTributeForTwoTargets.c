#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 player:1; u16 index:5; u16 rest:10; };

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_CountFittingSlots(void *effect);
int Ov002_CanActivateStandbyTributeForTwoTargets(struct Self *self) {
    int player = self->player;
    int index;
    if (player != gOv002_Duel.turnPlayer) return 0;
    if (gOv002_Duel.phase != 1) return 0;
    index = self->index;
    if (gOv002_Duel.players[player & 1].slots[index].active == 0) return 0;
    if (Ov002_CanTribute(player, player, index) == 0) return 0;
    if (Ov002_CountFittingSlots(self) >= 2) return 2;
    return 0;
}
