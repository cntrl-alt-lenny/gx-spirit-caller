#include "../game/ov002_ai.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int func_ov002_021be2a4(int bit, int, int one);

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
        accum += func_ov002_021be2a4(effect->player, i, 1);
    }
    return (accum >= 2) ? 1 : 0;
}
