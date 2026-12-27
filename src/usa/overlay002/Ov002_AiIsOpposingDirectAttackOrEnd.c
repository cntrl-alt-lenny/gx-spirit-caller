#include "../game/ov002_ai.h"
#include "../game/ov002_battle.h"

int Ov002_AiIsOpposingDirectAttackOrEnd(Ov002Effect *effect) {
    if (DUEL.turnPlayer == effect->player) {
        return 0;
    }
    if ((unsigned short)(effect->event + 0xffee) <= 1) {
        return BATTLE.direct;
    }
    return DUEL.phase == 5;
}
