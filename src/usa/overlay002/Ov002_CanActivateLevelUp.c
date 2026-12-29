#include "../game/ov002_effect.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateLevelUp(Ov002Effect *self) {
    return Ov002_CanSpecialSummon(self->player) != 0;
}
