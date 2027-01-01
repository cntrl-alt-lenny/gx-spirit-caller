#include "game/ov002_effect.h"
#include "game/ov002_counters.h"

/* Stores the number of Spell Counters on the card in targets[2]; needs at least one. */
int Ov002_CanActivateWithSpellCounters(Ov002Effect *effect) {
    int counters = Ov002_GetSlotSpellCounterCount(effect->player, effect->slot);
    effect->targets[2] = (unsigned short)counters;
    return counters > 0;
}
