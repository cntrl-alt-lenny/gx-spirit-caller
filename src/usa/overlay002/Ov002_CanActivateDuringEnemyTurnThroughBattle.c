#include "../game/ov002_effect_steps.h"

int Ov002_CanActivateDuringEnemyTurnThroughBattle(Ov002Effect *effect) {
    if (TURN.turnPlayer != 1 - effect->player) {
        return 0;
    }
    return (unsigned)TURN.phase <= 3;
}
