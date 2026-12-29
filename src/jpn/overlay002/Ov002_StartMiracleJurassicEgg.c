#include "../game/ov002_chain.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_leave_field.h"

/* Tributes the card itself and keeps its number of counters in targets[0]. */
int Ov002_StartMiracleJurassicEgg(Ov002Effect *effect) {
    Ov002_TributeOwnSlot(effect->player, effect->slot);
    effect->targets[0] = Ov002_GetUncappedSlotCounterCount(effect->player, effect->slot);
    return 1;
}
