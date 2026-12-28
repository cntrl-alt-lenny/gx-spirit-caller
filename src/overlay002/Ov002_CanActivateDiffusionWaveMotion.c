#include "ov002_core.h"

struct Ov0262e0Self {
    char _pad0[2];
    unsigned short b0 : 1;
};

extern int Ov002_CountMonsters(int player);
extern int Ov002_CanStillEnterBattlePhase(int player);

int Ov002_CanActivateDiffusionWaveMotion(struct Ov0262e0Self *self) {
    int result;

    result = Ov002_CountMonsters(1 - self->b0);
    if (result == 0)
        return 0;
    if (D016C->f_cf8 != 2)
        return 0;
    result = Ov002_CanStillEnterBattlePhase(self->b0);
    return (result != 0) ? 1 : 0;
}
