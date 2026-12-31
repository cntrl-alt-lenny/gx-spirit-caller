#include "../game/ov002_effect.h"
#include "../game/ov002_start_effect.h"

/* Ov002_StartOptionalExtraAttackOnBattleDamage: tag6 bitfield + helper-tail. */

int Ov002_StartOptionalExtraAttackOnBattleDamage(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event != 0xf) {
        return 1;
    }
    return Ov002_StartOptionalExtraAttack(self, arg);
}
