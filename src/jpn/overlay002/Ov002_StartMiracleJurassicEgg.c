#include "../game/ov002_chain.h"

extern void Ov002_TributeOwnSlot(int player, int slot);
extern int Ov002_GetUncappedSlotCounterCount(int player, int slot);

/* Tributes the card itself and keeps its number of counters in targets[0]. */
int Ov002_StartMiracleJurassicEgg(Ov002Effect *effect) {
    Ov002_TributeOwnSlot(effect->player, effect->slot);
    effect->targets[0] = Ov002_GetUncappedSlotCounterCount(effect->player, effect->slot);
    return 1;
}
