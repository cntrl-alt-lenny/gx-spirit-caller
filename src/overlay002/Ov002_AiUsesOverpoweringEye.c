#include "ov002_core.h"

extern int Ov002_CanStillEnterBattlePhase(int b0);
extern int Ov002_CountMonsters(int notb0);
extern int func_ov002_02280b74(int b0, int b0again, int negone, int one, int zero);

int Ov002_AiUsesOverpoweringEye(struct Ov002Self *self) {
    if (Ov002_CanStillEnterBattlePhase(self->b0) == 0) return 0;
    if (Ov002_CountMonsters(1 - self->b0) == 0) return 0;
    return func_ov002_02280b74(self->b0, self->b0, -1, 1, 0) >= 0x3e8;
}
