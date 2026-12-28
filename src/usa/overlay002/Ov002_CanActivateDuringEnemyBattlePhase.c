/* Ov002_CanActivateDuringEnemyBattlePhase: bit0 = self->f2 bit0. if (bit0 == turnPlayer)
 * return 0; return phase == 3. */
#include "../game/ov002_duel.h"

struct S0220cff8 {
    u16 f0;
    struct { u16 bit0 : 1; u16 _rest : 15; } f2;
};

int Ov002_CanActivateDuringEnemyBattlePhase(struct S0220cff8 *self) {
    if (self->f2.bit0 == gOv002_Duel.turnPlayer)
        return 0;
    return gOv002_Duel.phase == 3;
}
