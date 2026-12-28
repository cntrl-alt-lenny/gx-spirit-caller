#include "../game/ov002_battle.h"

int Ov002_CanActivateOnEnemyAttackAcrossSides(Ov002Effect *effect) {
    int attacker = BATTLE.player;

    if (attacker == effect->player) {
        return 0;
    }
    return attacker != BATTLE.other;
}
