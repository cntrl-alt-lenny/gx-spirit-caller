#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_LacksPlayerEffect1A1B(int arg);
int Ov002_CanActivateSetTwoCardsDuringEnemyBattle(Ov002Effect *self, Ov002Effect *unused1) {
    if (gOv002_Duel.turnPlayer == self->player) return 0;
    if (gOv002_Duel.phase != 3) return 0;
    if (Ov002_CountFreeMonsterZonesFor(self,self->player) < 2) return 0;
    if (gOv002_Duel.players[self->player & 1].deckCount < 2) return 0;
    if (Ov002_CanSpecialSummon(self->player) == 0) return 0;
    return Ov002_LacksPlayerEffect1A1B(self->player) != 0;
}
