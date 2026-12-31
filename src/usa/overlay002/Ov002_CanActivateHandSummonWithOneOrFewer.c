#include "../game/ov002_effect.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_field_counts.h"

typedef unsigned short u16;
int Ov002_CanActivateHandSummonWithOneOrFewer(Ov002Effect *self, Ov002Effect *arg) {
    if (self->valueBits18_19 != 0) {
        return 0;
    }
    if (Ov002_CountMonsters(self->player) > 1) {
        return 0;
    }
    return Ov002_CanActivateWithHandAndSummonPermission(self, arg);
}
