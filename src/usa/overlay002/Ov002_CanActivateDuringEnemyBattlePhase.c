/* Ov002_CanActivateDuringEnemyBattlePhase: bit0 = self->f2 bit0. if (bit0 == turnPlayer)
 * return 0; return phase == 3. */
#include "../game/ov002_duel.h"

struct S0220cff8 {
    u16 f0;
    struct { u16 bit0 : 1; u16 _rest : 15; } f2;
};

int Ov002_CanActivateDuringEnemyBattlePhase(struct S0220cff8 *self) {
    if (self->f2.bit0 == data_ov002_022cf08c.turnPlayer)
        return 0;
    return data_ov002_022cf08c.phase == 3;
}
