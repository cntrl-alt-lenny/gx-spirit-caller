#include "../game/ov002_effect.h"
#include "../game/ov002_counters.h"

/* Count spell counters on both sides. */

int Ov002_CanActivateExhaustingSpell(Ov002Effect *self) {
    int n = Ov002_CountSpellCountersOf(self->player);
    return n + Ov002_CountSpellCountersOf(1 - self->player) > 0;
}
