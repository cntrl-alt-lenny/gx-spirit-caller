#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"

/* The four monsters can be on either side of the field. */

int Ov002_CanActivateNeedleCeiling(Ov002Effect *self) {
    int a = Ov002_CountMonsters(1 - self->player);
    int b = Ov002_CountMonsters(self->player);
    return (a + b) >= 4;
}
