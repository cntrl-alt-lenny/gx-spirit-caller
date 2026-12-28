#include "../game/ov002_effect.h"

/* Ov002_CanActivateOnEnemyAttackAcrossSides: 0 if the active player (cd314+0) owns arg0's flag; else 1
 * iff that player differs from cd314+4. */
#include "ov002_core.h"
int Ov002_CanActivateOnEnemyAttackAcrossSides(Ov002Effect *arg0) {
    int v = *(int *)gOv002_Battle;
    if (v == arg0->player) return 0;
    return v != *(int *)(gOv002_Battle + 4);
}
