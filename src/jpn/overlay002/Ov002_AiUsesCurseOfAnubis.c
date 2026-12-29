#include "../game/ov002_ai.h"
#include "../game/ov002_attack.h"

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
