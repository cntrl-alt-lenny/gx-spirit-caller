#include "../game/ov002_duel.h"

struct Self { unsigned short f0; unsigned short side : 1; };

extern int Ov002_CountFreeMonsterZonesFor(int unused_a, int b);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_LacksPlayerEffect1A1B(int arg);
int Ov002_CanActivateSetTwoCardsDuringEnemyBattle(struct Self *self, int unused1) {
    if (data_ov002_022cf08c.turnPlayer == self->side) return 0;
    if (data_ov002_022cf08c.phase != 3) return 0;
    if (Ov002_CountFreeMonsterZonesFor((int)self, self->side) < 2) return 0;
    if (data_ov002_022cf08c.players[self->side & 1].deckCount < 2) return 0;
    if (Ov002_CanSpecialSummon(self->side) == 0) return 0;
    return Ov002_LacksPlayerEffect1A1B(self->side) != 0;
}
