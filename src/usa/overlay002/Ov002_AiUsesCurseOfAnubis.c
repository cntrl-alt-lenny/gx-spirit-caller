#include "../game/ov002_ai.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_CanAttack(int player, int slot, int mode);

int Ov002_AiUsesCurseOfAnubis(Ov002Effect *effect) {
    int i;
    int accum;
    int result;

    accum = 0;
    result = Ov002_CanStillEnterBattlePhase(effect->player);
    if (result == 0) {
        return accum;
    }
    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        accum += Ov002_CanAttack(effect->player, i, 1);
    }
    return (accum >= 2) ? 1 : 0;
}
