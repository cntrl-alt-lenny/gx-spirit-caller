#include "../game/ov002_effect.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_counters.h"

/* Event 0x23 skips the spell counter cost check. */

int Ov002_CanActivateMegaTonMagicalCannon(Ov002Effect *self) {
    int n;
    if (self->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    n = Ov002_CountSpellCountersOf(self->player);
    return n >= Ov002_GetSpellCounterCost(self);
}
