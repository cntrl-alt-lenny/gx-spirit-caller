#include "../game/ov002_effect.h"

/* Ov002_CanActivateDuringEnemyBattlePhase: bit0 = self->f2 bit0. if (bit0 == turnPlayer)
 * return 0; return phase == 3. */
#include "../game/ov002_duel.h"

int Ov002_CanActivateDuringEnemyBattlePhase(Ov002Effect *self) {
    if (self->player == gOv002_Duel.turnPlayer) {
        return 0;
    }
    return gOv002_Duel.phase == 3;
}
